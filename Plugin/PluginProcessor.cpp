#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "AnalogADSR.h"
#include <cmath>

RAWAudioProcessor::RAWAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

void RAWAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec {
        sampleRate,
        static_cast<juce::uint32>(samplesPerBlock),
        static_cast<juce::uint32>(getTotalNumOutputChannels())
    };

    osc1.prepare(spec);
    osc2.prepare(spec);
    subOsc.prepare(spec);
    noise.prepare(spec);
    gain.prepare(spec);

    filter.prepare(spec);
    filter.reset();

    driveStage.functionToUse = [](float x) { return std::tanh(x); };
    driveStage.prepare(spec);

    ampEnvelope.setSampleRate(sampleRate);
    filterEnvelope.setSampleRate(sampleRate);
}

void RAWAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();

    bool isMono = parameters.getRawParameterValue("polyMode")->load() == 0;
    bool legato = parameters.getRawParameterValue("legato")->load();

    // 1) Handle MIDI: update currentMidiNote without calling noteOn/off
    for (const auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();
        int note = msg.getNoteNumber();

        if (msg.isNoteOn())
        {
            if (isMono)
            {
                monoHeldNotes.addIfNotAlreadyThere(note);
                currentMidiNote = note;
                float freq = juce::MidiMessage::getMidiNoteInHertz(note);
                osc1.setFrequency(freq);
                osc2.setFrequency(freq * 1.01f);
                subOsc.setFrequency(freq * 0.5f);
            }
            else
            {
                activeNotes.addIfNotAlreadyThere(note);
                currentMidiNote = activeNotes.getLast();
                float freq1 = juce::MidiMessage::getMidiNoteInHertz(activeNotes[0]);
                float freq2 = activeNotes.size() > 1
                              ? juce::MidiMessage::getMidiNoteInHertz(activeNotes[1])
                              : freq1;
                osc1.setFrequency(freq1);
                osc2.setFrequency(freq2 * 1.01f);
                subOsc.setFrequency(freq1 * 0.5f);
            }
        }
        else if (msg.isNoteOff())
        {
            if (isMono)
            {
                monoHeldNotes.removeFirstMatchingValue(note);
                if (note == currentMidiNote)
                {
                    if (!monoHeldNotes.isEmpty())
                    {
                        int last = monoHeldNotes.getLast();
                        currentMidiNote = last;
                        float freq = juce::MidiMessage::getMidiNoteInHertz(last);
                        osc1.setFrequency(freq);
                        osc2.setFrequency(freq * 1.01f);
                        subOsc.setFrequency(freq * 0.5f);
                    }
                    else
                    {
                        currentMidiNote = -1;
                    }
                }
            }
            else
            {
                activeNotes.removeFirstMatchingValue(note);
                if (activeNotes.isEmpty())
                {
                    currentMidiNote = -1;
                }
                else
                {
                    currentMidiNote = activeNotes.getLast();
                    float freq1 = juce::MidiMessage::getMidiNoteInHertz(activeNotes[0]);
                    float freq2 = activeNotes.size() > 1
                                  ? juce::MidiMessage::getMidiNoteInHertz(activeNotes[1])
                                  : freq1;
                    osc1.setFrequency(freq1);
                    osc2.setFrequency(freq2 * 1.01f);
                    subOsc.setFrequency(freq1 * 0.5f);
                }
            }
        }
    }

    // 2) Gate logic: drives both envelopes
    bool gateIsOn = (currentMidiNote >= 0);
    ampEnvelope.setGate(gateIsOn);
    filterEnvelope.setGate(gateIsOn);

    // 3) Update ADSR parameters
    ampEnvelope.setParameters(
        *parameters.getRawParameterValue("ampA"),
        *parameters.getRawParameterValue("ampD"),
        *parameters.getRawParameterValue("ampS"),
        *parameters.getRawParameterValue("ampR")
    );
    filterEnvelope.setParameters(
        *parameters.getRawParameterValue("filtA"),
        *parameters.getRawParameterValue("filtD"),
        *parameters.getRawParameterValue("filtS"),
        *parameters.getRawParameterValue("filtR")
    );

    // 4) Per-sample processing
    juce::dsp::AudioBlock<float> block(buffer);
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        float out = 0.0f;

        // Fetch envelope values
        float a = ampEnvelope.getNextSample();
        float f = filterEnvelope.getNextSample();

        if (ampEnvelope.isActive())
        {
            float mix = (
                osc1.renderSample() * *parameters.getRawParameterValue("osc1Gain") +
                osc2.renderSample() * *parameters.getRawParameterValue("osc2Gain") +
                subOsc.renderSample() * *parameters.getRawParameterValue("subGain") +
                noise.renderSample() * *parameters.getRawParameterValue("noiseGain")
            ) * 0.25f * 0.75f;

            float baseCut = std::clamp(static_cast<float>(*parameters.getRawParameterValue("cutoff")), 20.0f, 20000.0f);
            float amt     = *parameters.getRawParameterValue("envAmt");
            filter.setCutoffFrequencyHz(std::clamp(baseCut + f * amt * 1000.0f, 20.0f, 20000.0f));

            out = mix * a * (*parameters.getRawParameterValue("masterGain") / 0.4f);
        }

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample(ch, i, out);
    }

    // 5) Final filter + drive stage
    {
        float rawRes = *parameters.getRawParameterValue("resonance");
        float mapped = juce::jmap(std::pow(rawRes, 2.0f), 0.0f, 1.0f, 0.01f, 0.7f);
        filter.setResonance(std::clamp(mapped, 0.01f, 1.0f));
        int mode = parameters.getRawParameterValue("filterType")->load();
        filter.setMode(mode == 1 ? juce::dsp::LadderFilterMode::LPF12
                                 : juce::dsp::LadderFilterMode::LPF24);
    }

    juce::dsp::ProcessContextReplacing<float> ctx(block);
    filter.process(ctx);

    float driveAmt = *parameters.getRawParameterValue("drive");
    if (driveAmt > 0.001f)
    {
        block.multiplyBy(1.0f + driveAmt * 4.0f);
        driveStage.process(ctx);
    }
}

juce::AudioProcessorEditor* RAWAudioProcessor::createEditor()
{
    return new RAWAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RAWAudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout RAWAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto makeExp = [](float lo, float hi){
        auto range = juce::NormalisableRange<float>(lo, hi);
        range.setSkewForCentre(std::sqrt(lo * hi));
        return range;
    };

    // Oscillators & gains
    params.push_back(std::make_unique<juce::AudioParameterFloat>("osc1Gain","Osc 1 Gain",0.0f,1.0f,0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("osc2Gain","Osc 2 Gain",0.0f,1.0f,0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("subGain","Sub Gain",0.0f,1.0f,0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("noiseGain","Noise Gain",0.0f,1.0f,0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("masterGain","Master Gain",0.0f,1.0f,0.4f));

    // Filter & drive
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        "cutoff","Cutoff", juce::NormalisableRange<float>(20.0f,20000.0f,1.0f,0.5f), 1000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("resonance","Resonance",0.0f,1.0f,0.3f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("drive","Drive",0.0f,1.0f,0.0f));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("filterType","Filter Type", juce::StringArray{"LPF12","LPF24"},1));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("polyMode","Voice Mode", juce::StringArray{"Mono","Para"},0));
    params.push_back(std::make_unique<juce::AudioParameterBool>("legato","Legato Mode", true));

    // Amp ADSR
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampA","Amp Attack", makeExp(0.002f,35.0f),0.01f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampD","Amp Decay",  makeExp(0.002f,35.0f),0.10f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampS","Amp Sustain", juce::NormalisableRange<float>(0.0f,10.0f),1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampR","Amp Release", makeExp(0.002f,35.0f),0.50f));

    // Filter ADSR
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtA","Filter Attack", makeExp(0.002f,35.0f),0.01f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtD","Filter Decay",  makeExp(0.002f,35.0f),0.20f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtS","Filter Sustain", juce::NormalisableRange<float>(0.0f,10.0f),0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtR","Filter Release", makeExp(0.002f,35.0f),0.50f));

    // Envelope amount
    params.push_back(std::make_unique<juce::AudioParameterFloat>("envAmt","Env Amount", juce::NormalisableRange<float>(0.0f,10.0f,0.01f),5.0f));

    return { params.begin(), params.end() };
}
