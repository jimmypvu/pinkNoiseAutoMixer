#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

class FrequencyFilter
{
public:
    FrequencyFilter();
    ~FrequencyFilter();
    
    void prepare(double sampleRate, int samplesPerBlock);
    void setFrequencyRange(float lowFreq, float highFreq);
    void processBlock(juce::AudioBuffer<float>& buffer);
    
    // Filter a single buffer and return filtered copy
    std::vector<float> filterBuffer(const std::vector<float>& input);
    
private:
    juce::dsp::ProcessorChain<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Filter<float>> filterChain;
    juce::dsp::ProcessSpec spec;
    
    float currentLowFreq = 20.0f;
    float currentHighFreq = 20000.0f;
    double currentSampleRate = 44100.0;
    
    void updateFilters();
};
