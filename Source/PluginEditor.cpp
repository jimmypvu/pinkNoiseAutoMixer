#include "PluginProcessor.h"
#include "PluginEditor.h"

PinkNoiseAutoMixerAudioProcessorEditor::PinkNoiseAutoMixerAudioProcessorEditor (PinkNoiseAutoMixerAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (600, 500);

    // Intensity Slider
    intensitySlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    intensitySlider.setRange (0.0, 1.0, 0.01);
    intensitySlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    intensitySlider.setValue (0.5);
    addAndMakeVisible (&intensitySlider);

    intensityLabel.setText ("Intensity", juce::dontSendNotification);
    intensityLabel.attachToComponent (&intensitySlider, false);
    intensityLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&intensityLabel);

    // Mix Volume Slider
    mixVolumeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    mixVolumeSlider.setRange (-60.0, 0.0, 0.1);
    mixVolumeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    mixVolumeSlider.setValue (-12.0);
    mixVolumeSlider.setTextValueSuffix (" dB");
    addAndMakeVisible (&mixVolumeSlider);

    mixVolumeLabel.setText ("Mix Volume Peak", juce::dontSendNotification);
    mixVolumeLabel.attachToComponent (&mixVolumeSlider, false);
    mixVolumeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&mixVolumeLabel);

    // Reference Level ComboBox
    referenceLevelCombo.addItem ("-18 dB", 1);
    referenceLevelCombo.addItem ("-12 dB", 2);
    referenceLevelCombo.addItem ("-6 dB", 3);
    referenceLevelCombo.setSelectedId (2); // Default to -12 dB
    addAndMakeVisible (&referenceLevelCombo);

    referenceLevelLabel.setText ("Reference Level", juce::dontSendNotification);
    referenceLevelLabel.attachToComponent (&referenceLevelCombo, false);
    referenceLevelLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&referenceLevelLabel);

    // Frequency Range ComboBox
    frequencyRangeCombo.addItem ("Full Range (20Hz-20kHz)", 1);
    frequencyRangeCombo.addItem ("Music Range (50Hz-15kHz)", 2);
    frequencyRangeCombo.addItem ("Vocal Range (300Hz-3kHz)", 3);
    frequencyRangeCombo.addItem ("Mid Range (100Hz-10kHz)", 4);
    frequencyRangeCombo.setSelectedId (1); // Default to Full Range
    addAndMakeVisible (&frequencyRangeCombo);

    frequencyRangeLabel.setText ("Frequency Range", juce::dontSendNotification);
    frequencyRangeLabel.attachToComponent (&frequencyRangeCombo, false);
    frequencyRangeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&frequencyRangeLabel);

    // Bypass Button
    bypassButton.setButtonText ("Bypass");
    bypassButton.setToggleState (false, juce::dontSendNotification);
    addAndMakeVisible (&bypassButton);

    // Attack Time Slider
    attackTimeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    attackTimeSlider.setRange (1.0, 1000.0, 1.0);
    attackTimeSlider.setSkewFactorFromMidPoint (50.0); // Logarithmic scaling
    attackTimeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    attackTimeSlider.setValue (10.0);
    attackTimeSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&attackTimeSlider);

    attackTimeLabel.setText ("Attack", juce::dontSendNotification);
    attackTimeLabel.attachToComponent (&attackTimeSlider, false);
    attackTimeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&attackTimeLabel);

    // Release Time Slider
    releaseTimeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    releaseTimeSlider.setRange (10.0, 5000.0, 1.0);
    releaseTimeSlider.setSkewFactorFromMidPoint (200.0); // Logarithmic scaling
    releaseTimeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    releaseTimeSlider.setValue (100.0);
    releaseTimeSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&releaseTimeSlider);

    releaseTimeLabel.setText ("Release", juce::dontSendNotification);
    releaseTimeLabel.attachToComponent (&releaseTimeSlider, false);
    releaseTimeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&releaseTimeLabel);

    // Connect controls to parameters
    intensitySlider.onValueChange = [this] { *audioProcessor.intensityParam = (float) intensitySlider.getValue(); };
    mixVolumeSlider.onValueChange = [this] { *audioProcessor.mixVolumeParam = (float) mixVolumeSlider.getValue(); };
    referenceLevelCombo.onChange = [this] { *audioProcessor.referenceLevelParam = referenceLevelCombo.getSelectedId() - 1; };
    frequencyRangeCombo.onChange = [this] { *audioProcessor.frequencyRangeParam = frequencyRangeCombo.getSelectedId() - 1; };
    bypassButton.onClick = [this] { *audioProcessor.bypassParam = bypassButton.getToggleState(); };
    attackTimeSlider.onValueChange = [this] { *audioProcessor.attackTimeParam = (float) attackTimeSlider.getValue(); };
    releaseTimeSlider.onValueChange = [this] { *audioProcessor.releaseTimeParam = (float) releaseTimeSlider.getValue(); };
}

PinkNoiseAutoMixerAudioProcessorEditor::~PinkNoiseAutoMixerAudioProcessorEditor()
{
}

void PinkNoiseAutoMixerAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("Pink Noise Auto Mixer", getLocalBounds().removeFromTop(40), juce::Justification::centred, 1);
    
    // Draw explanation text
    g.setFont (10.0f);
    g.setColour (juce::Colours::lightgrey);
    juce::String helpText = "Intensity: 0% = original levels, 100% = pink noise curve\n"
                           "Mix Volume: Target peak level for the entire mix\n"
                           "Reference Level: Pink noise standard (-18dB broadcast, -12dB music, -6dB loud)\n"
                           "Frequency Range: Focus analysis on specific frequency bands\n"
                           "Attack/Release: Response speed for level changes";
    g.drawFittedText (helpText, getLocalBounds().removeFromBottom(120), juce::Justification::centred, 5);
}

void PinkNoiseAutoMixerAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (50);  // Space for title
    area.removeFromBottom (120); // Space for help text
    
    auto controlArea = area.reduced (20);
    
    // Top row: Bypass button and combo boxes
    auto topRow = controlArea.removeFromTop (40);
    bypassButton.setBounds (topRow.removeFromRight (80));
    
    // Split remaining top row for combo boxes
    auto comboArea = topRow.reduced (5);
    auto refLevelArea = comboArea.removeFromLeft (comboArea.getWidth() / 2);
    auto freqRangeArea = comboArea;
    
    referenceLevelCombo.setBounds (refLevelArea.reduced (5));
    frequencyRangeCombo.setBounds (freqRangeArea.reduced (5));
    
    // Main controls area - split into two rows
    auto mainControlsArea = controlArea.removeFromTop (controlArea.getHeight() - 20);
    
    // Top row: Intensity and Mix Volume
    auto topControlsRow = mainControlsArea.removeFromTop (mainControlsArea.getHeight() / 2);
    auto intensityArea = topControlsRow.removeFromLeft (topControlsRow.getWidth() / 2);
    auto mixVolumeArea = topControlsRow;
    
    intensitySlider.setBounds (intensityArea.reduced (10));
    mixVolumeSlider.setBounds (mixVolumeArea.reduced (10));
    
    // Bottom row: Attack and Release
    auto bottomControlsRow = mainControlsArea;
    auto attackArea = bottomControlsRow.removeFromLeft (bottomControlsRow.getWidth() / 2);
    auto releaseArea = bottomControlsRow;
    
    attackTimeSlider.setBounds (attackArea.reduced (10));
    releaseTimeSlider.setBounds (releaseArea.reduced (10));
}
