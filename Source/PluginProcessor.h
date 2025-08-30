#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "PinkNoiseGenerator.h"
#include "LevelAnalyzer.h"
#include "FrequencyFilter.h"

class PinkNoiseAutoMixerAudioProcessor : public juce::AudioProcessor
{
public:
    PinkNoiseAutoMixerAudioProcessor();
    ~PinkNoiseAutoMixerAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Simplified Parameters
    juce::AudioParameterFloat* intensityParam;
    juce::AudioParameterFloat* mixVolumeParam;
    juce::AudioParameterFloat* attackTimeParam;
    juce::AudioParameterFloat* releaseTimeParam;
    juce::AudioParameterChoice* referenceLevelParam;
    juce::AudioParameterBool* modeToggleParam; // false = buss, true = individual
    
    // Track exclusion for individual mode
    static constexpr int maxChannels = 8;
    juce::AudioParameterBool* trackExcludeParams[maxChannels];
    
    // Parameter tree state for persistence
    juce::AudioProcessorValueTreeState parameters;

    // Get parameter layout for ValueTreeState
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    PinkNoiseGenerator pinkNoiseGenerator;
    LevelAnalyzer levelAnalyzer;
    
    // Store original levels for interpolation
    std::vector<float> originalLevels;
    std::vector<float> targetLevels;
    
    // Pink noise reference level (RMS)
    float pinkNoiseReferenceLevel = 0.0f;
    
    // Mode tracking
    bool isBussMode() const { return !modeToggleParam->get(); }
    bool isIndividualMode() const { return modeToggleParam->get(); }
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PinkNoiseAutoMixerAudioProcessor)
};
