cmake_minimum_required(VERSION 3.15)
project(RAW)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(JUCE)
set(PROJECT_VERSION "1.0.0")

juce_add_plugin(RAW
    COMPANY_NAME "MainLive"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORY "Instrument|Synth"
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE MLiv
    PLUGIN_CODE RAWx
    FORMATS VST3
    PRODUCT_NAME "RAW"
    VERSION 1.0.0
)

target_sources(RAW PRIVATE
    Plugin/PluginProcessor.cpp
    Plugin/PluginProcessor.h
    Plugin/PluginEditor.cpp
    Plugin/PluginEditor.h
    Plugin/Oscillator.cpp
    Plugin/Oscillator.h
    Plugin/NoiseOscillator.cpp
    Plugin/NoiseOscillator.h
)

target_compile_definitions(RAW PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)

target_link_libraries(RAW PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_core
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_dsp
    juce::juce_data_structures
)
