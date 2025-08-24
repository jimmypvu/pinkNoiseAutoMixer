#pragma once

#include <JuceHeader.h>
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

    // Parameters
    juce::AudioParameterFloat* intensityParam;
    juce::AudioParameterFloat* mixVolumeParam;
    juce::AudioParameterChoice* referenceLevelParam;
    juce::AudioParameterBool* bypassParam;
    juce::AudioParameterFloat* attackTimeParam;
    juce::AudioParameterFloat* releaseTimeParam;
    juce::AudioParameterChoice* frequencyRangeParam;

private:
    PinkNoiseGenerator pinkNoiseGenerator;
    LevelAnalyzer levelAnalyzer;
    FrequencyFilter frequencyFilter;
    
    // Store original levels for interpolation
    std::vector<float> originalLevels;
    std::vector<float> targetLevels;
    
    // Pink noise reference level (RMS)
    float pinkNoiseReferenceLevel = 0.0f;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PinkNoiseAutoMixerAudioProcessor)
};
