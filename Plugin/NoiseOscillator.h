#pragma once
#include <juce_core/juce_core.h>
#include <juce_dsp/juce_dsp.h>

class NoiseOscillator
{
public:
    void prepare(const juce::dsp::ProcessSpec&) {}
    float renderSample();
};
