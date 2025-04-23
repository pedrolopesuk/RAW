#include "Oscillator.h"
#include <cmath>

void Oscillator::prepare(const juce::dsp::ProcessSpec& spec)
{
    osc.prepare(spec);
    rebuildWaveform();
}

void Oscillator::setFrequency(float freq)
{
    osc.setFrequency(freq);
}

void Oscillator::setHarmonicProfile(const std::vector<float>& partialAmps)
{
    partials = partialAmps;
    rebuildWaveform();
}

void Oscillator::rebuildWaveform()
{
    // build one cycle as sum of sin(n·x)*amp[n]
    osc.initialise([this](float x) {
        float sum = 0.0f, norm = 0.0f;
        for (size_t k = 0; k < partials.size(); ++k)
        {
            float amp = partials[k];
            int   n   = int(k) + 1;
            sum  += amp * std::sin(n * x);
            norm += amp;
        }
        return norm > 0.0f ? sum / norm : 0.0f;
    });
}

float Oscillator::renderSample()
{
    return osc.processSample(0.0f);
}
