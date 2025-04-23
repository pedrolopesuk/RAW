#include "PluginEditor.h"

RAWAudioProcessorEditor::RAWAudioProcessorEditor(RAWAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(1080, 420);

    auto& params = processor.parameters;

    auto configureSlider = [](juce::Slider& slider, juce::Label& label, const juce::String& name) {
        slider.setSliderStyle(juce::Slider::LinearVertical);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
        slider.setRange(0.0, 1.0, 0.01);
        label.setText(name, juce::dontSendNotification);
        label.attachToComponent(&slider, false);
    };

    configureSlider(osc1Slider, osc1Label, "Osc 1");
    configureSlider(osc2Slider, osc2Label, "Osc 2");
    configureSlider(subSlider, subLabel, "Sub");
    configureSlider(noiseSlider, noiseLabel, "Noise");
    configureSlider(masterSlider, masterLabel, "Master");
    configureSlider(cutoffSlider, cutoffLabel, "Cutoff");
    configureSlider(resonanceSlider, resonanceLabel, "Resonance");
    configureSlider(driveSlider, driveLabel, "Drive");

    // Envelope sliders
    auto configureADSR = [](juce::Slider& slider, juce::Label& label, const juce::String& text) {
        slider.setSliderStyle(juce::Slider::LinearVertical);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 40, 20);
        label.setText(text, juce::dontSendNotification);
        label.attachToComponent(&slider, false);
    };

    configureADSR(ampAttack, ampALabel, "A");
    configureADSR(ampDecay, ampDLabel, "D");
    configureADSR(ampSustain, ampSLabel, "S");
    configureADSR(ampRelease, ampRLabel, "R");

    configureADSR(filtAttack, filtALabel, "FA");
    configureADSR(filtDecay, filtDLabel, "FD");
    configureADSR(filtSustain, filtSLabel, "FS");
    configureADSR(filtRelease, filtRLabel, "FR");

    configureADSR(envAmt, envAmtLabel, "EnvAmt");

    // Filter Type
    filterTypeBox.addItem("LPF12", 1);
    filterTypeBox.addItem("LPF24", 2);
    filterTypeLabel.setText("Filter Type", juce::dontSendNotification);
    filterTypeLabel.attachToComponent(&filterTypeBox, false);

    // Voice Mode
    polyModeBox.addItem("Mono", 1);
    polyModeBox.addItem("Para", 2);
    polyModeLabel.setText("Voice Mode", juce::dontSendNotification);
    polyModeLabel.attachToComponent(&polyModeBox, false);

    legatoButton.setButtonText("Legato");
    legatoLabel.setText("Legato Mode", juce::dontSendNotification);
    legatoLabel.attachToComponent(&legatoButton, false);

    osc1WaveLabel.setText("Osc1 Wave", juce::dontSendNotification);
    osc1WaveBox.addItemList({ "Sine","Tri","Saw","Square","Rich1","Rich2" }, 1);
    addAndMakeVisible(osc1WaveLabel); addAndMakeVisible(osc1WaveBox);

    osc2WaveLabel.setText("Osc2 Wave", juce::dontSendNotification);
    osc2WaveBox.addItemList({ "Sine","Tri","Saw","Square","Rich1","Rich2" }, 1);
    addAndMakeVisible(osc2WaveLabel); addAndMakeVisible(osc2WaveBox);

    subWaveLabel.setText("Sub Wave", juce::dontSendNotification);
    subWaveBox.addItemList({ "Sine","Tri","Saw","Square","Rich1","Rich2" }, 1);
    addAndMakeVisible(subWaveLabel); addAndMakeVisible(subWaveBox);

    octaveLabel.setText("Octave", juce::dontSendNotification);
    octaveBox.addItemList({ "16'","8'","4'","2'" }, 1);
    addAndMakeVisible(octaveLabel); addAndMakeVisible(octaveBox);

    // Add GUI
    addAndMakeVisible(osc1Slider);     addAndMakeVisible(osc1Label);
    addAndMakeVisible(osc2Slider);     addAndMakeVisible(osc2Label);
    addAndMakeVisible(subSlider);      addAndMakeVisible(subLabel);
    addAndMakeVisible(noiseSlider);    addAndMakeVisible(noiseLabel);
    addAndMakeVisible(masterSlider);   addAndMakeVisible(masterLabel);
    addAndMakeVisible(cutoffSlider);   addAndMakeVisible(cutoffLabel);
    addAndMakeVisible(resonanceSlider);addAndMakeVisible(resonanceLabel);
    addAndMakeVisible(driveSlider);    addAndMakeVisible(driveLabel);

    addAndMakeVisible(ampAttack);      addAndMakeVisible(ampALabel);
    addAndMakeVisible(ampDecay);       addAndMakeVisible(ampDLabel);
    addAndMakeVisible(ampSustain);     addAndMakeVisible(ampSLabel);
    addAndMakeVisible(ampRelease);     addAndMakeVisible(ampRLabel);

    addAndMakeVisible(filtAttack);     addAndMakeVisible(filtALabel);
    addAndMakeVisible(filtDecay);      addAndMakeVisible(filtDLabel);
    addAndMakeVisible(filtSustain);    addAndMakeVisible(filtSLabel);
    addAndMakeVisible(filtRelease);    addAndMakeVisible(filtRLabel);

    addAndMakeVisible(envAmt);         addAndMakeVisible(envAmtLabel);

    addAndMakeVisible(filterTypeBox);  addAndMakeVisible(filterTypeLabel);
    addAndMakeVisible(polyModeBox);    addAndMakeVisible(polyModeLabel);
    addAndMakeVisible(legatoButton);   addAndMakeVisible(legatoLabel);

    // Attachments
    osc1Attachment = std::make_unique<SliderAttachment>(params, "osc1Gain", osc1Slider);
    osc2Attachment = std::make_unique<SliderAttachment>(params, "osc2Gain", osc2Slider);
    subAttachment  = std::make_unique<SliderAttachment>(params, "subGain", subSlider);
    noiseAttachment= std::make_unique<SliderAttachment>(params, "noiseGain", noiseSlider);
    masterAttachment = std::make_unique<SliderAttachment>(params, "masterGain", masterSlider);
    cutoffAttachment = std::make_unique<SliderAttachment>(params, "cutoff", cutoffSlider);
    resonanceAttachment = std::make_unique<SliderAttachment>(params, "resonance", resonanceSlider);
    driveAttachment = std::make_unique<SliderAttachment>(params, "drive", driveSlider);

    ampAAtt = std::make_unique<SliderAttachment>(params, "ampA", ampAttack);
    ampDAtt = std::make_unique<SliderAttachment>(params, "ampD", ampDecay);
    ampSAtt = std::make_unique<SliderAttachment>(params, "ampS", ampSustain);
    ampRAtt = std::make_unique<SliderAttachment>(params, "ampR", ampRelease);

    filtAAtt = std::make_unique<SliderAttachment>(params, "filtA", filtAttack);
    filtDAtt = std::make_unique<SliderAttachment>(params, "filtD", filtDecay);
    filtSAtt = std::make_unique<SliderAttachment>(params, "filtS", filtSustain);
    filtRAtt = std::make_unique<SliderAttachment>(params, "filtR", filtRelease);

    envAmtAtt = std::make_unique<SliderAttachment>(params, "envAmt", envAmt);

    filterTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(params, "filterType", filterTypeBox);
    polyModeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(params, "polyMode", polyModeBox);
    legatoAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(params, "legato", legatoButton);

    // Attachments for waves & octave
    osc1WaveAtt = std::make_unique<ComboAttachment>(params, "osc1Wave", osc1WaveBox);
    osc2WaveAtt = std::make_unique<ComboAttachment>(params, "osc2Wave", osc2WaveBox);
    subWaveAtt  = std::make_unique<ComboAttachment>(params, "subWave",  subWaveBox);
    octaveAtt   = std::make_unique<ComboAttachment>(params, "octave",   octaveBox);
}

void RAWAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
    g.setColour(juce::Colours::white);
    g.setFont(20.0f);
    g.drawFittedText("RAW Synth", getLocalBounds(), juce::Justification::centredTop, 1);
}

void RAWAudioProcessorEditor::resized()
{
    const int sliderWidth = 80;
    const int sliderHeight = 200;
    const int margin = 20;

    // Row 1
    osc1Slider.setBounds(margin + 0 * sliderWidth, 40, sliderWidth, sliderHeight);
    osc2Slider.setBounds(margin + 1 * sliderWidth, 40, sliderWidth, sliderHeight);
    subSlider.setBounds(margin + 2 * sliderWidth, 40, sliderWidth, sliderHeight);
    noiseSlider.setBounds(margin + 3 * sliderWidth, 40, sliderWidth, sliderHeight);
    masterSlider.setBounds(margin + 4 * sliderWidth, 40, sliderWidth, sliderHeight);
    cutoffSlider.setBounds(margin + 5 * sliderWidth, 40, sliderWidth, sliderHeight);
    resonanceSlider.setBounds(margin + 6 * sliderWidth, 40, sliderWidth, sliderHeight);
    driveSlider.setBounds(margin + 7 * sliderWidth, 40, sliderWidth, sliderHeight);

    // Row 2: filter + amp env
    const int adsrY = 260;
    const int adsrW = 45;
    ampAttack.setBounds(margin + 0 * adsrW, adsrY, adsrW, 120);
    ampDecay.setBounds(margin + 1 * adsrW, adsrY, adsrW, 120);
    ampSustain.setBounds(margin + 2 * adsrW, adsrY, adsrW, 120);
    ampRelease.setBounds(margin + 3 * adsrW, adsrY, adsrW, 120);

    filtAttack.setBounds(margin + 4 * adsrW + 20, adsrY, adsrW, 120);
    filtDecay.setBounds(margin + 5 * adsrW + 20, adsrY, adsrW, 120);
    filtSustain.setBounds(margin + 6 * adsrW + 20, adsrY, adsrW, 120);
    filtRelease.setBounds(margin + 7 * adsrW + 20, adsrY, adsrW, 120);

    envAmt.setBounds(margin + 8 * adsrW + 40, adsrY, adsrW, 120);

    // Combo/toggle
    filterTypeBox.setBounds(820, 50, 100, 25);
    polyModeBox.setBounds(820, 90, 100, 25);
    legatoButton.setBounds(820, 130, 120, 25);

    // Wave & Octave layout
    osc1WaveBox.setBounds(820, 200, 100, 25);
    osc1WaveLabel.setBounds(820, 180, 100, 20);

    osc2WaveBox.setBounds(940, 200, 100, 25);
    osc2WaveLabel.setBounds(940, 180, 100, 20);

    subWaveBox.setBounds(820, 240, 100, 25);
    subWaveLabel.setBounds(820, 220, 100, 20);

    octaveBox.setBounds(940, 240, 100, 25);
    octaveLabel.setBounds(940, 220, 100, 20);
    }

