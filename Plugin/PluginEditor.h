#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class RAWAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    RAWAudioProcessorEditor(RAWAudioProcessor&);
    ~RAWAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    RAWAudioProcessor& processor;

    juce::Slider osc1Slider, osc2Slider, subSlider, noiseSlider, masterSlider, cutoffSlider, resonanceSlider;
    juce::Label osc1Label, osc2Label, subLabel, noiseLabel, masterLabel, cutoffLabel, resonanceLabel;
    

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> osc1Attachment, osc2Attachment, subAttachment, noiseAttachment, masterAttachment, cutoffAttachment, resonanceAttachment;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RAWAudioProcessorEditor)
};
