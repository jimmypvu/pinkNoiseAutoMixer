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
                       )
#endif
{
    // Add parameters
    addParameter (intensityParam = new juce::AudioParameterFloat ("intensity", "Intensity", 0.0f, 1.0f, 0.5f));
    addParameter (mixVolumeParam = new juce::AudioParameterFloat ("mixvolume", "Mix Volume Peak", -60.0f, 0.0f, -12.0f));
    addParameter (referenceLevelParam = new juce::AudioParameterChoice ("reflevel", "Reference Level", 
                                                                        juce::StringArray {"-18 dB", "-12 dB", "-6 dB"}, 1));
    addParameter (bypassParam = new juce::AudioParameterBool ("bypass", "Bypass", false));
    addParameter (attackTimeParam = new juce::AudioParameterFloat ("attack", "Attack Time", 1.0f, 1000.0f, 10.0f));
    addParameter (releaseTimeParam = new juce::AudioParameterFloat ("release", "Release Time", 10.0f, 5000.0f, 100.0f));
    addParameter (frequencyRangeParam = new juce::AudioParameterChoice ("freqrange", "Frequency Range", 
                                                                        juce::StringArray {"Full Range (20Hz-20kHz)", 
                                                                                          "Music Range (50Hz-15kHz)", 
                                                                                          "Vocal Range (300Hz-3kHz)", 
                                                                                          "Mid Range (100Hz-10kHz)"}, 0));
}

PinkNoiseAutoMixerAudioProcessor::~PinkNoiseAutoMixerAudioProcessor()
{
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
    frequencyFilter.prepare(sampleRate, samplesPerBlock);
    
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

    // Check bypass parameter - if bypassed, pass audio through unchanged
    bool isBypassed = bypassParam->get();
    if (isBypassed)
        return;

    // Get parameter values
    float intensity = intensityParam->get();
    float targetMixVolume = juce::Decibels::decibelsToGain(mixVolumeParam->get());
    float attackTime = attackTimeParam->get();
    float releaseTime = releaseTimeParam->get();
    
    // Update attack/release times in level analyzer
    levelAnalyzer.setAttackReleaseTimes(attackTime, releaseTime);
    
    // Update frequency filter based on selected range
    int freqRangeIndex = frequencyRangeParam->getIndex();
    float lowFreq, highFreq;
    switch (freqRangeIndex)
    {
        case 0: lowFreq = 20.0f; highFreq = 20000.0f; break;    // Full Range
        case 1: lowFreq = 50.0f; highFreq = 15000.0f; break;    // Music Range
        case 2: lowFreq = 300.0f; highFreq = 3000.0f; break;    // Vocal Range
        case 3: lowFreq = 100.0f; highFreq = 10000.0f; break;   // Mid Range
        default: lowFreq = 20.0f; highFreq = 20000.0f; break;
    }
    frequencyFilter.setFrequencyRange(lowFreq, highFreq);
    
    // Get reference level from parameter (-18dB, -12dB, or -6dB)
    float referenceLevelDB = -18.0f + (referenceLevelParam->getIndex() * 6.0f); // -18, -12, or -6
    float referenceLevelGain = juce::Decibels::decibelsToGain(referenceLevelDB);

    // Generate pink noise reference and filter it
    auto pinkNoiseBuffer = pinkNoiseGenerator.generateBlock(buffer.getNumSamples());
    auto filteredPinkNoise = frequencyFilter.filterBuffer(pinkNoiseBuffer);
    float rawPinkNoiseLevel = levelAnalyzer.getRMSLevel(filteredPinkNoise);
    
    // Scale pink noise to the selected reference level
    pinkNoiseReferenceLevel = rawPinkNoiseLevel * referenceLevelGain;

    // Analyze levels for each channel
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);
        
        // Create filtered version of channel for analysis
        std::vector<float> channelVector(channelData, channelData + buffer.getNumSamples());
        auto filteredChannel = frequencyFilter.filterBuffer(channelVector);
        
        // Store original level using smoothed analysis on filtered audio
        originalLevels[channel] = levelAnalyzer.getSmoothedRMSLevel(filteredChannel.data(), (int)filteredChannel.size());
        
        // Calculate target level (slightly above pink noise)
        float targetLevel = pinkNoiseReferenceLevel * 1.1f; // 10% above pink noise
        
        // Apply intensity interpolation
        float finalGain = 1.0f;
        if (originalLevels[channel] > 0.0f)
        {
            float pinkNoiseGain = targetLevel / originalLevels[channel];
            finalGain = (1.0f - intensity) * 1.0f + intensity * pinkNoiseGain;
        }
        
        // Apply gain to channel
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            channelData[sample] *= finalGain;
        }
    }
    
    // Apply master volume to match target mix volume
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
    auto state = juce::ValueTree ("PinkNoiseAutoMixerState");
    state.setProperty ("intensity", intensityParam->get(), nullptr);
    state.setProperty ("mixvolume", mixVolumeParam->get(), nullptr);
    state.setProperty ("reflevel", referenceLevelParam->getIndex(), nullptr);
    state.setProperty ("bypass", bypassParam->get(), nullptr);
    state.setProperty ("attack", attackTimeParam->get(), nullptr);
    state.setProperty ("release", releaseTimeParam->get(), nullptr);
    state.setProperty ("freqrange", frequencyRangeParam->getIndex(), nullptr);
    
    auto xml = state.createXml();
    copyXmlToBinary (*xml, destData);
}

void PinkNoiseAutoMixerAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    auto xmlState = getXmlFromBinary (data, sizeInBytes);
    
    if (xmlState != nullptr)
    {
        auto state = juce::ValueTree::fromXml (*xmlState);
        
        if (state.isValid())
        {
            *intensityParam = state.getProperty ("intensity", 0.5f);
            *mixVolumeParam = state.getProperty ("mixvolume", -12.0f);
            *referenceLevelParam = state.getProperty ("reflevel", 1);
            *bypassParam = state.getProperty ("bypass", false);
            *attackTimeParam = state.getProperty ("attack", 10.0f);
            *releaseTimeParam = state.getProperty ("release", 100.0f);
            *frequencyRangeParam = state.getProperty ("freqrange", 0);
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PinkNoiseAutoMixerAudioProcessor();
}
