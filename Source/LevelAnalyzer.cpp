#include "LevelAnalyzer.h"
#include <cmath>

LevelAnalyzer::LevelAnalyzer()
    : smoothedLevel(0.0f)
    , attackCoeff(0.99f)
    , releaseCoeff(0.99f)
{
}

LevelAnalyzer::~LevelAnalyzer()
{
}

void LevelAnalyzer::prepare(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;
    
    // Set default attack/release times (10ms attack, 100ms release)
    setAttackReleaseTimes(10.0f, 100.0f);
    
    smoothedLevel = 0.0f;
}

void LevelAnalyzer::setAttackReleaseTimes(float attackMs, float releaseMs)
{
    // Convert milliseconds to smoothing coefficients
    float attackTimeConstant = attackMs * 0.001f; // Convert to seconds
    float releaseTimeConstant = releaseMs * 0.001f; // Convert to seconds
    
    attackCoeff = std::exp(-1.0f / (attackTimeConstant * (float)currentSampleRate));
    releaseCoeff = std::exp(-1.0f / (releaseTimeConstant * (float)currentSampleRate));
}

float LevelAnalyzer::getRMSLevel(const std::vector<float>& buffer)
{
    if (buffer.empty()) return 0.0f;
    
    float sum = 0.0f;
    for (float sample : buffer)
    {
        sum += sample * sample;
    }
    
    return std::sqrt(sum / buffer.size());
}

float LevelAnalyzer::getRMSLevel(const float* buffer, int numSamples)
{
    if (numSamples <= 0 || buffer == nullptr) return 0.0f;
    
    float sum = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        sum += buffer[i] * buffer[i];
    }
    
    return std::sqrt(sum / numSamples);
}

float LevelAnalyzer::getRMSLevel(const juce::AudioBuffer<float>& buffer)
{
    if (buffer.getNumSamples() <= 0) return 0.0f;
    
    float sum = 0.0f;
    int totalSamples = 0;
    
    // Calculate RMS across all channels
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        const float* channelData = buffer.getReadPointer(channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            sum += channelData[sample] * channelData[sample];
            totalSamples++;
        }
    }
    
    if (totalSamples > 0)
        return std::sqrt(sum / totalSamples);
    
    return 0.0f;
}

float LevelAnalyzer::getPeakLevel(const float* buffer, int numSamples)
{
    if (numSamples <= 0 || buffer == nullptr) return 0.0f;
    
    float peak = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        float abs_sample = std::abs(buffer[i]);
        if (abs_sample > peak)
            peak = abs_sample;
    }
    
    return peak;
}

float LevelAnalyzer::getSmoothedRMSLevel(const float* buffer, int numSamples)
{
    if (numSamples <= 0 || buffer == nullptr) return smoothedLevel;
    
    // Calculate current RMS level
    float currentLevel = getRMSLevel(buffer, numSamples);
    
    // Apply attack/release smoothing
    float coeff = (currentLevel > smoothedLevel) ? attackCoeff : releaseCoeff;
    smoothedLevel = coeff * smoothedLevel + (1.0f - coeff) * currentLevel;
    
    return smoothedLevel;
}
