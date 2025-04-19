#pragma once
#include <juce_dsp/juce_dsp.h>

class Oscillator
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void setFrequency(float freq);
    void setWaveform(int type);
    float renderSample();

private:
    juce::dsp::Oscillator<float> osc;
};
