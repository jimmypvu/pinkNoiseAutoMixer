#pragma once

#include <JuceHeader.h>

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
