#include "Oscillator.h"

void Oscillator::prepare(const juce::dsp::ProcessSpec& spec)
{
    osc.prepare(spec);
    osc.initialise([](float x) { return std::sin(x); });
}

void Oscillator::setFrequency(float freq)
{
    osc.setFrequency(freq);
}

void Oscillator::setWaveform(int type)
{
    osc.initialise([type](float x) {
        switch (type) {
            case 0: return std::sin(x);
            case 1: return x / juce::MathConstants<float>::pi;
            case 2: return x < 0.0f ? -1.0f : 1.0f;
            default: return std::sin(x);
        }
    });
}

float Oscillator::renderSample()
{
    return osc.processSample(0.0f);
}
