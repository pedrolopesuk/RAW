#pragma once
#include <juce_dsp/juce_dsp.h>
#include <vector>

class Oscillator
{
public:
    void prepare(const juce::dsp::ProcessSpec& spec);
    void setBaseFrequency(float freq);
    void setWaveType(int type);    // 0=Sine,1=Tri,2=Saw,3=Square,4=Rich1,5=Rich2
    void setOctave(int octave);    // 0→16′, 1→8′, 2→4′, 3→2′
    float renderSample();

private:
    juce::dsp::Oscillator<float> osc;
    std::vector<float> partials { 1.0f };
    float baseFreq = 440.0f;
    float octaveMul = 1.0f;

    void rebuildWaveform();
};
