#pragma once

#include <juce_core/juce_core.h>
#include <juce_dsp/juce_dsp.h>
#include <random>

class PinkNoiseGenerator
{
public:
    PinkNoiseGenerator();
    ~PinkNoiseGenerator();
    
    void prepare(double sampleRate, int samplesPerBlock);
    std::vector<float> generateBlock(int numSamples);
    float generateSample();
    
private:
    // Pink noise generation using Paul Kellet's algorithm
    float b0, b1, b2, b3, b4, b5, b6;
    std::mt19937 randomGenerator;
    std::uniform_real_distribution<float> distribution;
    
    double currentSampleRate;
    int currentBlockSize;
};
