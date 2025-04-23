#include "Oscillator.h"
#include <cmath>

void Oscillator::prepare(const juce::dsp::ProcessSpec& spec)
{
    osc.prepare(spec);
    setWaveType(0);
    setOctave(1);
    setBaseFrequency(baseFreq);
}

void Oscillator::setBaseFrequency(float freq)
{
    baseFreq = freq;
    osc.setFrequency(freq * octaveMul);
}

void Oscillator::setWaveType(int type)
{
    switch (type)
    {
        case 1: partials = { 0.0f, 1.0f };                         break; // triangle (only even harmonics)
        case 2: partials = { 1.0f, 0.5f, 0.33f, 0.25f, 0.2f };      break; // saw
        case 3: partials = { 1.0f, 0.0f, 1.0f, 0.0f, 1.0f };         break; // square
        case 4: partials = { 1.0f, 0.8f, 0.6f, 0.4f, 0.2f, 0.1f };   break; // “Rich1”
        case 5: partials = { 1.0f, 0.5f, 0.25f, 0.125f, 0.0625f };   break; // “Rich2”
        default: partials = { 1.0f };                               break; // sine
    }
    rebuildWaveform();
}

void Oscillator::setOctave(int octave)
{
    static constexpr float muls[] = { 0.5f, 1.0f, 2.0f, 4.0f };
    octaveMul = (octave >= 0 && octave < 4 ? muls[octave] : 1.0f);
    osc.setFrequency(baseFreq * octaveMul);
}

void Oscillator::rebuildWaveform()
{
    osc.initialise([this](float x) {
        float sum = 0.0f, norm = 0.0f;
        for (size_t k = 0; k < partials.size(); ++k)
        {
            sum  += partials[k] * std::sin((float)(k + 1) * x);
            norm += partials[k];
        }
        return norm > 0.0f ? sum / norm : 0.0f;
    });
}

float Oscillator::renderSample()
{
    return osc.processSample(0.0f);
}
