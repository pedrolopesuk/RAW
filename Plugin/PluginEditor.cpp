#include "PluginEditor.h"

RAWAudioProcessorEditor::RAWAudioProcessorEditor(RAWAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(400, 300);

    auto& params = processor.getParameters();

    auto configureSlider = [](juce::Slider& slider, juce::Label& label, const juce::String& name) {
        slider.setSliderStyle(juce::Slider::LinearVertical);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
        slider.setRange(0.0, 1.0, 0.01);
        label.setText(name, juce::dontSendNotification);
        label.attachToComponent(&slider, false);
    };

    configureSlider(osc1Slider, osc1Label, "Osc 1");
    configureSlider(osc2Slider, osc2Label, "Osc 2");
    configureSlider(subSlider,  subLabel,  "Sub");
    configureSlider(noiseSlider, noiseLabel, "Noise");

    addAndMakeVisible(osc1Slider);
    addAndMakeVisible(osc2Slider);
    addAndMakeVisible(subSlider);
    addAndMakeVisible(noiseSlider);
    addAndMakeVisible(osc1Label);
    addAndMakeVisible(osc2Label);
    addAndMakeVisible(subLabel);
    addAndMakeVisible(noiseLabel);

    osc1Attachment  = std::make_unique<SliderAttachment>(params, "osc1Gain", osc1Slider);
    osc2Attachment  = std::make_unique<SliderAttachment>(params, "osc2Gain", osc2Slider);
    subAttachment   = std::make_unique<SliderAttachment>(params, "subGain", subSlider);
    noiseAttachment = std::make_unique<SliderAttachment>(params, "noiseGain", noiseSlider);
}

void RAWAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawFittedText("RAW Synth Mixer", getLocalBounds(), juce::Justification::centredTop, 1);
}

void RAWAudioProcessorEditor::resized()
{
    const int sliderWidth = 80;
    const int sliderHeight = 200;
    const int margin = 20;

    osc1Slider.setBounds(margin + 0 * sliderWidth, 60, sliderWidth, sliderHeight);
    osc2Slider.setBounds(margin + 1 * sliderWidth, 60, sliderWidth, sliderHeight);
    subSlider.setBounds( margin + 2 * sliderWidth, 60, sliderWidth, sliderHeight);
    noiseSlider.setBounds(margin + 3 * sliderWidth, 60, sliderWidth, sliderHeight);
}
