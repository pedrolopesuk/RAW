#pragma once
#include <juce_dsp/juce_dsp.h>
#include <vector>

class Oscillator
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void setFrequency(float freq);
    /** partialAmps[k] is the amplitude of the (k+1)th harmonic. */
    void setHarmonicProfile(const std::vector<float>& partialAmps);
    float renderSample();

private:
    juce::dsp::Oscillator<float> osc;
    std::vector<float> partials { 1.0f };  // default: pure sine
    void rebuildWaveform();
};
