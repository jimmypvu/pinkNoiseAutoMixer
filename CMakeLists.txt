cmake_minimum_required(VERSION 3.15)

project(PinkNoiseAutoMixer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

# Add JUCE as a subdirectory (we'll clone it next)
add_subdirectory(JUCE)

# Create the plugin
juce_add_plugin(PinkNoiseAutoMixer
    COMPANY_NAME "YourCompany"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Juce
    PLUGIN_CODE Pnkm
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Pink Noise Auto Mixer")

# Add source files
target_sources(PinkNoiseAutoMixer
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/PinkNoiseGenerator.cpp
        Source/LevelAnalyzer.cpp
        Source/FrequencyFilter.cpp)

# Link JUCE modules
target_link_libraries(PinkNoiseAutoMixer
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Compiler definitions
target_compile_definitions(PinkNoiseAutoMixer
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)
