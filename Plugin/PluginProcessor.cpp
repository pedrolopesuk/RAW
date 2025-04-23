#include "PluginProcessor.h"
#include "PluginEditor.h"

RAWAudioProcessor::RAWAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

void RAWAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1 };

    osc1.prepare(spec);
    osc2.prepare(spec);
    subOsc.prepare(spec);
    noise.prepare(spec);
    gain.prepare(spec);
    filter.prepare({ sampleRate, static_cast<juce::uint32>(samplesPerBlock), static_cast<juce::uint32>(getTotalNumOutputChannels()) });
    filter.reset();

    driveStage.reset();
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

    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();
        int note = msg.getNoteNumber();

        if (msg.isNoteOn())
        {
            if (isMono)
            {
                monoHeldNotes.addIfNotAlreadyThere(note);

                if (currentMidiNote == -1 || !legato)
                {
                    ampEnvelope.noteOn();
                    filterEnvelope.noteOn();
                }

                currentMidiNote = note;
                float freq = juce::MidiMessage::getMidiNoteInHertz(note);
                osc1.setFrequency(freq);
                osc2.setFrequency(freq * 1.01f);
                subOsc.setFrequency(freq * 0.5f);
            }
            else
            {
                activeNotes.addIfNotAlreadyThere(note);

                if (activeNotes.size() == 1 || !legato)
                {
                    ampEnvelope.noteOn();
                    filterEnvelope.noteOn();
                }

                float freq1 = juce::MidiMessage::getMidiNoteInHertz(activeNotes[0]);
                float freq2 = (activeNotes.size() > 1) ? juce::MidiMessage::getMidiNoteInHertz(activeNotes[1]) : freq1;

                osc1.setFrequency(freq1);
                osc2.setFrequency(freq2 * 1.01f);
                subOsc.setFrequency(freq1 * 0.5f);

                currentMidiNote = activeNotes.getLast();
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
                        int lastHeld = monoHeldNotes.getLast();
                        currentMidiNote = lastHeld;

                        float freq = juce::MidiMessage::getMidiNoteInHertz(lastHeld);
                        osc1.setFrequency(freq);
                        osc2.setFrequency(freq * 1.01f);
                        subOsc.setFrequency(freq * 0.5f);

                        if (!legato)
                        {
                            ampEnvelope.noteOn();
                            filterEnvelope.noteOn();
                        }
                    }
                    else
                    {
                        currentMidiNote = -1;
                        ampEnvelope.noteOff();
                        filterEnvelope.noteOff();
                    }
                }
            }
            else
            {
                activeNotes.removeFirstMatchingValue(note);
                if (activeNotes.isEmpty())
                {
                    currentMidiNote = -1;
                    ampEnvelope.noteOff();
                    filterEnvelope.noteOff();
                }
                else
                {
                    float freq1 = juce::MidiMessage::getMidiNoteInHertz(activeNotes[0]);
                    float freq2 = (activeNotes.size() > 1) ? juce::MidiMessage::getMidiNoteInHertz(activeNotes[1]) : freq1;

                    osc1.setFrequency(freq1);
                    osc2.setFrequency(freq2 * 1.01f);
                    subOsc.setFrequency(freq1 * 0.5f);

                    currentMidiNote = activeNotes.getLast();
                }
            }
        }
    }

    float gainOsc1 = *parameters.getRawParameterValue("osc1Gain");
    float gainOsc2 = *parameters.getRawParameterValue("osc2Gain");
    float gainSub = *parameters.getRawParameterValue("subGain");
    float gainNoise = *parameters.getRawParameterValue("noiseGain");
    float masterGain = *parameters.getRawParameterValue("masterGain");

    ampParams.attack  = *parameters.getRawParameterValue("ampA");
    ampParams.decay   = *parameters.getRawParameterValue("ampD");
    ampParams.sustain = *parameters.getRawParameterValue("ampS");
    ampParams.release = *parameters.getRawParameterValue("ampR");
    ampEnvelope.setParameters(ampParams);

    filterParams.attack  = *parameters.getRawParameterValue("filtA");
    filterParams.decay   = *parameters.getRawParameterValue("filtD");
    filterParams.sustain = *parameters.getRawParameterValue("filtS");
    filterParams.release = *parameters.getRawParameterValue("filtR");
    filterEnvelope.setParameters(filterParams);

    float cutoff = std::max(20.0f, static_cast<float>(*parameters.getRawParameterValue("cutoff")));
    float envAmt = *parameters.getRawParameterValue("envAmt"); // 0.0–10.0
    float rawResonance = *parameters.getRawParameterValue("resonance"); // [0.0–1.0]
    float mappedResonance = juce::jmap(std::pow(rawResonance, 2.0f), 0.0f, 1.0f, 0.01f, 0.7f);
    

    juce::dsp::AudioBlock<float> block(buffer);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        float sampleValue = 0.0f;

        if (currentMidiNote != -1 && ampEnvelope.isActive())
        {
            float s1 = osc1.renderSample() * gainOsc1;
            float s2 = osc2.renderSample() * gainOsc2;
            float sub = subOsc.renderSample() * gainSub;
            float ns = noise.renderSample() * gainNoise;

            float mix = (s1 + s2 + sub + ns) * 0.25f * 0.75f;
            float ampEnvVal = ampEnvelope.getNextSample();
            float filtEnvVal = filterEnvelope.getNextSample();

            float modulatedCutoff = std::clamp(
                cutoff + filtEnvVal * envAmt * 1000.0f,
                20.0f,
                20000.0f
            );

            filter.setCutoffFrequencyHz(modulatedCutoff);
            sampleValue = mix * ampEnvVal * (masterGain / 0.4f);
        }

        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample(ch, sample, sampleValue);
    }

    filter.setResonance(std::clamp(mappedResonance, 0.01f, 1.0f));
    int filterChoice = parameters.getRawParameterValue("filterType")->load();
    filter.setMode(filterChoice == 0
                   ? juce::dsp::LadderFilterMode::LPF12
                   : juce::dsp::LadderFilterMode::LPF24);

    juce::dsp::ProcessContextReplacing<float> context(block);
    filter.process(context);

    float driveAmount = *parameters.getRawParameterValue("drive");
    if (driveAmount > 0.001f)
    {
        block.multiplyBy(1.0f + driveAmount * 4.0f);
        driveStage.process(context);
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

    params.push_back(std::make_unique<juce::AudioParameterFloat>("osc1Gain", "Osc 1 Gain", 0.0f, 1.0f, 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("osc2Gain", "Osc 2 Gain", 0.0f, 1.0f, 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("subGain",  "Sub Gain",   0.0f, 1.0f, 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("noiseGain","Noise Gain", 0.0f, 1.0f, 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("masterGain", "Master Gain", 0.0f, 1.0f, 0.4f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("cutoff", "Cutoff", juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.5f), 1000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("resonance", "Resonance", 0.0f, 1.0f, 0.3f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("drive", "Drive", 0.0f, 1.0f, 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>("filterType", "Filter Type", juce::StringArray { "LPF12", "LPF24" }, 1));
    params.push_back(std::make_unique<juce::AudioParameterChoice>("polyMode", "Voice Mode", juce::StringArray { "Mono", "Para" }, 0));
    params.push_back(std::make_unique<juce::AudioParameterBool>("legato", "Legato Mode", true));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampA", "Amp Attack",  0.001f, 5.0f, 0.01f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampD", "Amp Decay",   0.001f, 5.0f, 0.1f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampS", "Amp Sustain", 0.0f, 1.0f, 0.8f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ampR", "Amp Release", 0.001f, 5.0f, 0.5f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtA", "Filter Attack",  0.001f, 5.0f, 0.01f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtD", "Filter Decay",   0.001f, 5.0f, 0.2f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtS", "Filter Sustain", 0.0f, 1.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("filtR", "Filter Release", 0.001f, 5.0f, 0.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("envAmt", "Env Amount", juce::NormalisableRange<float>(0.0f, 10.0f, 0.01f), 5.0f));

    return { params.begin(), params.end() };
}
