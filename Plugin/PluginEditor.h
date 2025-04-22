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

    // Main sliders
    juce::Slider osc1Slider, osc2Slider, subSlider, noiseSlider;
    juce::Slider masterSlider, cutoffSlider, resonanceSlider, driveSlider;
    juce::ComboBox filterTypeBox;
    juce::ComboBox polyModeBox;
    juce::ToggleButton legatoButton;

    // Labels
    juce::Label osc1Label, osc2Label, subLabel, noiseLabel;
    juce::Label masterLabel, cutoffLabel, resonanceLabel, driveLabel;
    juce::Label filterTypeLabel, polyModeLabel, legatoLabel;

    // ADSR sliders
    juce::Slider ampAttack, ampDecay, ampSustain, ampRelease;
    juce::Slider filtAttack, filtDecay, filtSustain, filtRelease;
    juce::Slider envAmt;
    juce::Label ampALabel, ampDLabel, ampSLabel, ampRLabel;
    juce::Label filtALabel, filtDLabel, filtSLabel, filtRLabel;
    juce::Label envAmtLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> osc1Attachment, osc2Attachment, subAttachment, noiseAttachment;
    std::unique_ptr<SliderAttachment> masterAttachment, cutoffAttachment, resonanceAttachment, driveAttachment;
    std::unique_ptr<SliderAttachment> ampAAtt, ampDAtt, ampSAtt, ampRAtt;
    std::unique_ptr<SliderAttachment> filtAAtt, filtDAtt, filtSAtt, filtRAtt;
    std::unique_ptr<SliderAttachment> envAmtAtt;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> filterTypeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> polyModeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> legatoAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RAWAudioProcessorEditor)
};
