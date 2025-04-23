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
    juce::Slider ampAttack, ampDecay, ampSustain, ampRelease;
    juce::Slider filtAttack, filtDecay, filtSustain, filtRelease;
    juce::Slider envAmt;

    // Waveform & Octave selectors
    juce::ComboBox osc1WaveBox, osc2WaveBox, subWaveBox, octaveBox;

    // Labels
    juce::Label osc1Label, osc2Label, subLabel, noiseLabel;
    juce::Label masterLabel, cutoffLabel, resonanceLabel, driveLabel;
    juce::Label ampALabel, ampDLabel, ampSLabel, ampRLabel;
    juce::Label filtALabel, filtDLabel, filtSLabel, filtRLabel;
    juce::Label envAmtLabel;
    juce::Label osc1WaveLabel, osc2WaveLabel, subWaveLabel, octaveLabel;
    juce::Label filterTypeLabel, polyModeLabel, legatoLabel;

    // Combo boxes
    juce::ComboBox filterTypeBox, polyModeBox;
    juce::ToggleButton legatoButton;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    // Attachments
    std::unique_ptr<SliderAttachment> osc1Attachment, osc2Attachment, subAttachment, noiseAttachment;
    std::unique_ptr<SliderAttachment> masterAttachment, cutoffAttachment, resonanceAttachment, driveAttachment;
    std::unique_ptr<SliderAttachment> ampAAtt, ampDAtt, ampSAtt, ampRAtt;
    std::unique_ptr<SliderAttachment> filtAAtt, filtDAtt, filtSAtt, filtRAtt;
    std::unique_ptr<SliderAttachment> envAmtAtt;

    std::unique_ptr<ComboAttachment> filterTypeAttachment, polyModeAttachment;
    std::unique_ptr<ComboAttachment> osc1WaveAtt, osc2WaveAtt, subWaveAtt, octaveAtt;
    std::unique_ptr<ButtonAttachment> legatoAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RAWAudioProcessorEditor)
};
