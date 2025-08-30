#include "FrequencyFilter.h"

FrequencyFilter::FrequencyFilter()
{
}

FrequencyFilter::~FrequencyFilter()
{
}

void FrequencyFilter::prepare(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = 2; // Stereo
    
    filterChain.prepare(spec);
    updateFilters();
}

void FrequencyFilter::setFrequencyRange(float lowFreq, float highFreq)
{
    currentLowFreq = juce::jlimit(20.0f, 20000.0f, lowFreq);
    currentHighFreq = juce::jlimit(20.0f, 20000.0f, highFreq);
    
    // Ensure high freq is above low freq
    if (currentHighFreq <= currentLowFreq)
        currentHighFreq = currentLowFreq + 100.0f;
    
    updateFilters();
}

void FrequencyFilter::updateFilters()
{
    // High-pass filter (removes frequencies below lowFreq)
    auto& highPassFilter = filterChain.get<0>();
    highPassFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighPass(
        currentSampleRate, currentLowFreq, 0.707f);
    
    // Low-pass filter (removes frequencies above highFreq)
    auto& lowPassFilter = filterChain.get<1>();
    lowPassFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(
        currentSampleRate, currentHighFreq, 0.707f);
}

void FrequencyFilter::processBlock(juce::AudioBuffer<float>& buffer)
{
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    filterChain.process(context);
}

std::vector<float> FrequencyFilter::filterBuffer(const std::vector<float>& input)
{
    if (input.empty()) return input;
    
    // Create a temporary audio buffer
    juce::AudioBuffer<float> tempBuffer(1, (int)input.size());
    tempBuffer.copyFrom(0, 0, input.data(), (int)input.size());
    
    // Process the buffer
    juce::dsp::AudioBlock<float> block(tempBuffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    filterChain.process(context);
    
    // Convert back to vector
    std::vector<float> output(input.size());
    for (size_t i = 0; i < input.size(); ++i)
    {
        output[i] = tempBuffer.getSample(0, (int)i);
    }
    
    return output;
}
