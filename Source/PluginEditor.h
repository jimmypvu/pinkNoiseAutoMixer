#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PinkNoiseAutoMixerAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    PinkNoiseAutoMixerAudioProcessorEditor (PinkNoiseAutoMixerAudioProcessor&);
    ~PinkNoiseAutoMixerAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    PinkNoiseAutoMixerAudioProcessor& audioProcessor;

    // UI Components
    juce::Slider intensitySlider;
    juce::Label intensityLabel;
    
    juce::Slider mixVolumeSlider;
    juce::Label mixVolumeLabel;
    
    juce::ComboBox referenceLevelCombo;
    juce::Label referenceLevelLabel;
    
    juce::ComboBox frequencyRangeCombo;
    juce::Label frequencyRangeLabel;
    
    juce::ToggleButton bypassButton;
    
    juce::Slider attackTimeSlider;
    juce::Label attackTimeLabel;
    
    juce::Slider releaseTimeSlider;
    juce::Label releaseTimeLabel;
    
    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> intensityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixVolumeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PinkNoiseAutoMixerAudioProcessorEditor)
};
