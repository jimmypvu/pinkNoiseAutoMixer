#include "PinkNoiseGenerator.h"

PinkNoiseGenerator::PinkNoiseGenerator()
    : b0(0), b1(0), b2(0), b3(0), b4(0), b5(0), b6(0)
    , randomGenerator(std::random_device{}())
    , distribution(-1.0f, 1.0f)
{
}

PinkNoiseGenerator::~PinkNoiseGenerator()
{
}

void PinkNoiseGenerator::prepare(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;
    
    // Reset filter states
    b0 = b1 = b2 = b3 = b4 = b5 = b6 = 0.0f;
}

std::vector<float> PinkNoiseGenerator::generateBlock(int numSamples)
{
    std::vector<float> output(numSamples);
    
    for (int i = 0; i < numSamples; ++i)
    {
        output[i] = generateSample();
    }
    
    return output;
}

float PinkNoiseGenerator::generateSample()
{
    // Paul Kellet's pink noise algorithm
    float white = distribution(randomGenerator);
    
    b0 = 0.99886f * b0 + white * 0.0555179f;
    b1 = 0.99332f * b1 + white * 0.0750759f;
    b2 = 0.96900f * b2 + white * 0.1538520f;
    b3 = 0.86650f * b3 + white * 0.3104856f;
    b4 = 0.55000f * b4 + white * 0.5329522f;
    b5 = -0.7616f * b5 - white * 0.0168980f;
    
    float pink = b0 + b1 + b2 + b3 + b4 + b5 + b6 + white * 0.5362f;
    b6 = white * 0.115926f;
    
    // Scale to reasonable level
    return pink * 0.11f;
}
