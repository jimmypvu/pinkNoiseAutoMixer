#include "PluginProcessor.h"
#include "PluginEditor.h"

PinkNoiseAutoMixerAudioProcessorEditor::PinkNoiseAutoMixerAudioProcessorEditor (PinkNoiseAutoMixerAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (600, 400);

    // Intensity Slider
    intensitySlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    intensitySlider.setRange (0.0, 1.0, 0.01);
    intensitySlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    addAndMakeVisible (&intensitySlider);

    intensityLabel.setText ("Intensity", juce::dontSendNotification);
    intensityLabel.attachToComponent (&intensitySlider, false);
    intensityLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&intensityLabel);

    // Mix Volume Slider
    mixVolumeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    mixVolumeSlider.setRange (-60.0, 0.0, 0.1);
    mixVolumeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    mixVolumeSlider.setTextValueSuffix (" dB");
    addAndMakeVisible (&mixVolumeSlider);

    mixVolumeLabel.setText ("Mix Volume Peak", juce::dontSendNotification);
    mixVolumeLabel.attachToComponent (&mixVolumeSlider, false);
    mixVolumeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&mixVolumeLabel);

    // Attack Time Slider
    attackTimeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    attackTimeSlider.setRange (1.0, 1000.0, 1.0);
    attackTimeSlider.setSkewFactorFromMidPoint (50.0);
    attackTimeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    attackTimeSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&attackTimeSlider);

    attackTimeLabel.setText ("Attack", juce::dontSendNotification);
    attackTimeLabel.attachToComponent (&attackTimeSlider, false);
    attackTimeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&attackTimeLabel);

    // Release Time Slider
    releaseTimeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    releaseTimeSlider.setRange (10.0, 5000.0, 1.0);
    releaseTimeSlider.setSkewFactorFromMidPoint (200.0);
    releaseTimeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 20);
    releaseTimeSlider.setTextValueSuffix (" ms");
    addAndMakeVisible (&releaseTimeSlider);

    releaseTimeLabel.setText ("Release", juce::dontSendNotification);
    releaseTimeLabel.attachToComponent (&releaseTimeSlider, false);
    releaseTimeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&releaseTimeLabel);

    // Reference Level ComboBox
    referenceLevelCombo.addItem ("-18 dB", 1);
    referenceLevelCombo.addItem ("-12 dB", 2);
    referenceLevelCombo.addItem ("-6 dB", 3);
    addAndMakeVisible (&referenceLevelCombo);

    referenceLevelLabel.setText ("Reference dB", juce::dontSendNotification);
    referenceLevelLabel.attachToComponent (&referenceLevelCombo, false);
    referenceLevelLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&referenceLevelLabel);

    // Mode Toggle Button
    modeToggleButton.setButtonText ("Individual Mode");
    modeToggleButton.setClickingTogglesState (true);
    modeToggleButton.onStateChange = [this] { modeToggleChanged(); };
    addAndMakeVisible (&modeToggleButton);

    modeLabel.setText ("Mode (Buss/Individual)", juce::dontSendNotification);
    modeLabel.attachToComponent (&modeToggleButton, false);
    modeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (&modeLabel);

    // Track Exclusion Label (initially hidden)
    trackExcludeLabel.setText ("Exclude Tracks:", juce::dontSendNotification);
    trackExcludeLabel.setJustificationType (juce::Justification::centredLeft);
    addAndMakeVisible (&trackExcludeLabel);
    trackExcludeLabel.setVisible (false);

    // Set up parameter attachments for proper persistence
    intensityAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.parameters, "intensity", intensitySlider);
    mixVolumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.parameters, "mixvolume", mixVolumeSlider);
    attackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.parameters, "attack", attackTimeSlider);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.parameters, "release", releaseTimeSlider);
    referenceLevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(audioProcessor.parameters, "reflevel", referenceLevelCombo);
    modeToggleAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(audioProcessor.parameters, "mode", modeToggleButton);
    
    // Initialize track exclusion controls
    updateTrackExcludeControls();
    
    // Start timer to check for channel count changes
    startTimer(500); // Check every 500ms
}

PinkNoiseAutoMixerAudioProcessorEditor::~PinkNoiseAutoMixerAudioProcessorEditor()
{
    stopTimer();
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
                           "Reference dB: Pink noise standard (-18dB broadcast, -12dB music, -6dB loud)\n"
                           "Mode: Buss = adjust entire mix, Individual = adjust each track separately";
    g.drawFittedText (helpText, getLocalBounds().removeFromBottom(80), juce::Justification::centred, 4);
}

void PinkNoiseAutoMixerAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (50);  // Space for title
    area.removeFromBottom (80); // Space for help text
    
    auto controlArea = area.reduced (20);
    
    // Top row: Mode toggle and Reference Level
    auto topRow = controlArea.removeFromTop (60);
    auto modeArea = topRow.removeFromLeft (topRow.getWidth() / 2);
    auto refLevelArea = topRow;
    
    modeToggleButton.setBounds (modeArea.reduced (10));
    referenceLevelCombo.setBounds (refLevelArea.reduced (10));
    
    // Main controls area - 2x2 grid
    auto mainControlsArea = controlArea.removeFromTop (200);
    
    // Top row: Intensity and Mix Volume
    auto topControlsRow = mainControlsArea.removeFromTop (100);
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
    
    // Track exclusion section (only visible in individual mode)
    if (modeToggleButton.getToggleState())
    {
        auto trackExcludeArea = controlArea;
        trackExcludeLabel.setBounds (trackExcludeArea.removeFromTop (20));
        
        // Arrange track exclusion buttons
        int numButtons = (int)trackExcludeButtons.size();
        if (numButtons > 0)
        {
            auto buttonsArea = trackExcludeArea.reduced (5);
            int buttonsPerRow = juce::jmin(4, numButtons);
            int buttonWidth = buttonsArea.getWidth() / buttonsPerRow;
            int buttonHeight = 25;
            
            for (int i = 0; i < numButtons; ++i)
            {
                int row = i / buttonsPerRow;
                int col = i % buttonsPerRow;
                int x = col * buttonWidth;
                int y = row * (buttonHeight + 5);
                
                trackExcludeButtons[i]->setBounds (x, y, buttonWidth - 5, buttonHeight);
            }
        }
    }
}

void PinkNoiseAutoMixerAudioProcessorEditor::updateTrackExcludeControls()
{
    // Get the current number of input channels from the processor
    int numInputChannels = audioProcessor.getTotalNumInputChannels();
    
    // Only update if channel count has changed
    if (numInputChannels == currentChannelCount)
        return;
        
    currentChannelCount = numInputChannels;
    
    // Clear existing controls
    for (auto& button : trackExcludeButtons)
    {
        removeChildComponent(button.get());
    }
    trackExcludeButtons.clear();
    trackExcludeAttachments.clear();
    
    // Create new controls based on actual channel count
    // Limit to maxChannels to avoid going beyond our parameter array
    int channelsToCreate = juce::jmin(numInputChannels, PinkNoiseAutoMixerAudioProcessor::maxChannels);
    
    for (int i = 0; i < channelsToCreate; ++i)
    {
        // Track exclusion button
        auto button = std::make_unique<juce::ToggleButton>();
        button->setButtonText("Exclude Track " + juce::String(i + 1));
        
        addAndMakeVisible(button.get());
        trackExcludeButtons.push_back(std::move(button));
        
        // Create parameter attachment
        juce::String paramID = "exclude" + juce::String(i + 1);
        auto attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
            audioProcessor.parameters, paramID, *trackExcludeButtons[i]);
        trackExcludeAttachments.push_back(std::move(attachment));
    }
    
    // Update visibility based on mode
    modeToggleChanged();
    
    // Trigger a repaint to update layout
    resized();
}

void PinkNoiseAutoMixerAudioProcessorEditor::modeToggleChanged()
{
    bool isIndividualMode = modeToggleButton.getToggleState();
    
    // Update button text
    modeToggleButton.setButtonText(isIndividualMode ? "Individual Mode" : "Buss Mode");
    
    // Show/hide track exclusion controls
    trackExcludeLabel.setVisible(isIndividualMode);
    for (auto& button : trackExcludeButtons)
    {
        button->setVisible(isIndividualMode);
    }
    
    resized();
}

void PinkNoiseAutoMixerAudioProcessorEditor::timerCallback()
{
    // Check if channel count has changed and update UI accordingly
    updateTrackExcludeControls();
}
