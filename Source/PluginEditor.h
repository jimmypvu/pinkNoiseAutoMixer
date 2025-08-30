#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

class PinkNoiseAutoMixerAudioProcessorEditor : public juce::AudioProcessorEditor,
                                               public juce::Timer
{
public:
    PinkNoiseAutoMixerAudioProcessorEditor (PinkNoiseAutoMixerAudioProcessor&);
    ~PinkNoiseAutoMixerAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    PinkNoiseAutoMixerAudioProcessor& audioProcessor;

    // Simplified UI Components
    juce::Slider intensitySlider;
    juce::Label intensityLabel;
    
    juce::Slider mixVolumeSlider;
    juce::Label mixVolumeLabel;
    
    juce::Slider attackTimeSlider;
    juce::Label attackTimeLabel;
    
    juce::Slider releaseTimeSlider;
    juce::Label releaseTimeLabel;
    
    juce::ComboBox referenceLevelCombo;
    juce::Label referenceLevelLabel;
    
    juce::ToggleButton modeToggleButton;
    juce::Label modeLabel;
    
    // Track exclusion controls (for individual mode)
    std::vector<std::unique_ptr<juce::ToggleButton>> trackExcludeButtons;
    juce::Label trackExcludeLabel;
    int currentChannelCount = 0;
    
    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> intensityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixVolumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> referenceLevelAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> modeToggleAttachment;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> trackExcludeAttachments;
    
    void updateTrackExcludeControls();
    void modeToggleChanged();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PinkNoiseAutoMixerAudioProcessorEditor)
};
