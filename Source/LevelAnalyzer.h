#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <vector>

class LevelAnalyzer
{
public:
    LevelAnalyzer();
    ~LevelAnalyzer();
    
    void prepare(double sampleRate, int samplesPerBlock);
    void setAttackReleaseTimes(float attackMs, float releaseMs);
    
    // Analyze RMS level of a buffer
    float getRMSLevel(const std::vector<float>& buffer);
    float getRMSLevel(const float* buffer, int numSamples);
    float getRMSLevel(const juce::AudioBuffer<float>& buffer);
    
    // Smoothed RMS level with attack/release
    float getSmoothedRMSLevel(const float* buffer, int numSamples);
    
    // Analyze peak level
    float getPeakLevel(const float* buffer, int numSamples);
    
private:
    double currentSampleRate;
    int currentBlockSize;
    
    // Smoothing filter for level detection
    float smoothedLevel;
    float attackCoeff;
    float releaseCoeff;
};
