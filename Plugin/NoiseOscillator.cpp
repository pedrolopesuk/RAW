#include "NoiseOscillator.h"

float NoiseOscillator::renderSample()
{
    return juce::Random::getSystemRandom().nextFloat() * 2.0f - 1.0f;
}
