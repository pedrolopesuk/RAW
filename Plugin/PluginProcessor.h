#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "Oscillator.h"
#include "NoiseOscillator.h"
#include "AnalogADSR.h"

class RAWAudioProcessor : public juce::AudioProcessor
{
public:
    RAWAudioProcessor();
    ~RAWAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override               { return "RAW"; }
    bool acceptsMidi() const override                         { return true; }
    bool producesMidi() const override                        { return false; }
    double getTailLengthSeconds() const override              { return 0.0; }

    int getNumPrograms() override                             { return 1; }
    int getCurrentProgram() override                          { return 0; }
    void setCurrentProgram(int) override                      {}
    const juce::String getProgramName(int) override           { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override {}
    void setStateInformation(const void* data, int sizeInBytes) override {}

    juce::AudioProcessorValueTreeState parameters;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    Oscillator            osc1, osc2, subOsc;
    NoiseOscillator       noise;
    juce::dsp::Gain<float>       gain;
    juce::dsp::LadderFilter<float> filter;
    juce::dsp::WaveShaper<float>   driveStage;

    AnalogADSR            ampEnvelope;
    AnalogADSR            filterEnvelope;

    juce::Array<int>      monoHeldNotes;
    juce::Array<int>      activeNotes;
    int                   currentMidiNote = -1;

    // waveform & octave controls
   juce::AudioParameterChoice* osc1WaveParam;
   juce::AudioParameterChoice* osc2WaveParam;
   juce::AudioParameterChoice* subWaveParam;
   juce::AudioParameterChoice* octaveParam;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RAWAudioProcessor)
};
