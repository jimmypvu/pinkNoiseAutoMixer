#include "PluginProcessor.h"
#include "PluginEditor.h"

PinkNoiseAutoMixerAudioProcessor::PinkNoiseAutoMixerAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ), parameters (*this, nullptr, "Parameters", createParameterLayout())
#endif
{
    // Get parameter references from ValueTreeState
    intensityParam = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("intensity"));
    mixVolumeParam = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("mixvolume"));
    attackTimeParam = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("attack"));
    releaseTimeParam = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("release"));
    referenceLevelParam = dynamic_cast<juce::AudioParameterChoice*>(parameters.getParameter("reflevel"));
    modeToggleParam = dynamic_cast<juce::AudioParameterBool*>(parameters.getParameter("mode"));
    
    // Get track exclusion parameter references
    for (int i = 0; i < maxChannels; ++i)
    {
        juce::String paramID = "exclude" + juce::String(i + 1);
        trackExcludeParams[i] = dynamic_cast<juce::AudioParameterBool*>(parameters.getParameter(paramID));
    }
}

PinkNoiseAutoMixerAudioProcessor::~PinkNoiseAutoMixerAudioProcessor()
{
    // Ensure clean shutdown to prevent crashes
}

juce::AudioProcessorValueTreeState::ParameterLayout PinkNoiseAutoMixerAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Core simplified parameters
    params.push_back(std::make_unique<juce::AudioParameterFloat>("intensity", "Intensity", 0.0f, 1.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("mixvolume", "Mix Volume Peak", -60.0f, 0.0f, -12.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack Time", 1.0f, 1000.0f, 10.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release Time", 10.0f, 5000.0f, 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("reflevel", "Reference dB", 
                                                                 juce::StringArray {"-18 dB", "-12 dB", "-6 dB"}, 1));
    params.push_back(std::make_unique<juce::AudioParameterBool>("mode", "Mode (Buss/Individual)", false));
    
    // Track exclusion parameters for individual mode
    for (int i = 0; i < maxChannels; ++i)
    {
        juce::String paramID = "exclude" + juce::String(i + 1);
        juce::String paramName = "Exclude Track " + juce::String(i + 1);
        params.push_back(std::make_unique<juce::AudioParameterBool>(paramID, paramName, false));
    }
    
    return { params.begin(), params.end() };
}

const juce::String PinkNoiseAutoMixerAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PinkNoiseAutoMixerAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PinkNoiseAutoMixerAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PinkNoiseAutoMixerAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PinkNoiseAutoMixerAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PinkNoiseAutoMixerAudioProcessor::getNumPrograms()
{
    return 1;
}

int PinkNoiseAutoMixerAudioProcessor::getCurrentProgram()
{
    return 0;
}

void PinkNoiseAutoMixerAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String PinkNoiseAutoMixerAudioProcessor::getProgramName (int index)
{
    return {};
}

void PinkNoiseAutoMixerAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

void PinkNoiseAutoMixerAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    pinkNoiseGenerator.prepare(sampleRate, samplesPerBlock);
    levelAnalyzer.prepare(sampleRate, samplesPerBlock);
    
    // Initialize level arrays
    int numChannels = getTotalNumInputChannels();
    originalLevels.resize(numChannels, 0.0f);
    targetLevels.resize(numChannels, 0.0f);
}

void PinkNoiseAutoMixerAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PinkNoiseAutoMixerAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void PinkNoiseAutoMixerAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear unused output channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Get parameter values
    float intensity = intensityParam->get();
    float targetMixVolume = juce::Decibels::decibelsToGain(mixVolumeParam->get());
    float attackTime = attackTimeParam->get();
    float releaseTime = releaseTimeParam->get();
    
    // Update attack/release times in level analyzer
    levelAnalyzer.setAttackReleaseTimes(attackTime, releaseTime);
    
    // Get reference level from parameter (-18dB, -12dB, or -6dB)
    float referenceLevelDB = -18.0f + (referenceLevelParam->getIndex() * 6.0f); // -18, -12, or -6
    float referenceLevelGain = juce::Decibels::decibelsToGain(referenceLevelDB);

    // Generate pink noise reference
    auto pinkNoiseBuffer = pinkNoiseGenerator.generateBlock(buffer.getNumSamples());
    float rawPinkNoiseLevel = levelAnalyzer.getRMSLevel(pinkNoiseBuffer);
    
    // Scale pink noise to the selected reference level
    pinkNoiseReferenceLevel = rawPinkNoiseLevel * referenceLevelGain;

    bool isBussMode = !modeToggleParam->get();
    
    if (isBussMode)
    {
        // Buss mode: analyze and adjust entire mix as one unit
        float currentMixLevel = levelAnalyzer.getSmoothedRMSLevel(buffer.getReadPointer(0), buffer.getNumSamples());
        
        if (currentMixLevel > 0.0f)
        {
            float targetLevel = pinkNoiseReferenceLevel;
            float pinkNoiseGain = targetLevel / currentMixLevel;
            float finalGain = (1.0f - intensity) * 1.0f + intensity * pinkNoiseGain;
            
            buffer.applyGain(finalGain);
        }
    }
    else
    {
        // Individual mode: analyze and adjust each channel separately
        for (int channel = 0; channel < totalNumInputChannels; ++channel)
        {
            // Check if this track should be excluded
            bool isExcluded = false;
            if (channel < maxChannels && trackExcludeParams[channel] != nullptr)
            {
                isExcluded = trackExcludeParams[channel]->get();
            }
            
            if (isExcluded)
                continue;
                
            auto* channelData = buffer.getWritePointer(channel);
            
            // Analyze channel level
            float channelLevel = levelAnalyzer.getSmoothedRMSLevel(channelData, buffer.getNumSamples());
            
            if (channelLevel > 0.0f)
            {
                float targetLevel = pinkNoiseReferenceLevel;
                float pinkNoiseGain = targetLevel / channelLevel;
                float finalGain = (1.0f - intensity) * 1.0f + intensity * pinkNoiseGain;
                
                // Apply gain to this channel
                for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
                {
                    channelData[sample] *= finalGain;
                }
            }
        }
    }
    
    // Apply final mix volume adjustment
    float currentMixLevel = levelAnalyzer.getRMSLevel(buffer);
    if (currentMixLevel > 0.0f)
    {
        float masterGain = targetMixVolume / currentMixLevel;
        buffer.applyGain(masterGain);
    }
}

bool PinkNoiseAutoMixerAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PinkNoiseAutoMixerAudioProcessor::createEditor()
{
    return new PinkNoiseAutoMixerAudioProcessorEditor (*this);
}

void PinkNoiseAutoMixerAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Use the ValueTreeState's built-in state management for proper persistence
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void PinkNoiseAutoMixerAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Use the ValueTreeState's built-in state management for proper persistence
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
    {
        if (xmlState->hasTagName (parameters.state.getType()))
        {
            parameters.replaceState (juce::ValueTree::fromXml (*xmlState));
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PinkNoiseAutoMixerAudioProcessor();
}
