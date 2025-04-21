#include "PluginProcessor.h"
#include "PluginEditor.h"

RAWAudioProcessor::RAWAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}


void RAWAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec{ sampleRate, static_cast<juce::uint32>(samplesPerBlock), 1 };

    osc1.prepare(spec);
    osc2.prepare(spec);
    subOsc.prepare(spec);
    noise.prepare(spec);
    gain.prepare(spec);

    osc1.setWaveform(1); // saw
    osc2.setWaveform(2); // square
    subOsc.setWaveform(0); // sine
    osc1.setFrequency(110.0f);
    osc2.setFrequency(220.0f);
    subOsc.setFrequency(55.0f);

    gain.setGainLinear(0.2f);

    filter.reset();
    filter.setMode(juce::dsp::LadderFilterMode::LPF24);
    filter.prepare(juce::dsp::ProcessSpec {
        sampleRate,
        static_cast<juce::uint32>(samplesPerBlock),
        static_cast<juce::uint32>(getTotalNumOutputChannels()) // important!
    });

}

void RAWAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();

    // Process incoming MIDI messages
    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();

        if (msg.isNoteOn())
        {
            currentMidiNote = msg.getNoteNumber();
            float freq = juce::MidiMessage::getMidiNoteInHertz(currentMidiNote);

            osc1.setFrequency(freq);
            osc2.setFrequency(freq * 1.01f); // slight detune
            subOsc.setFrequency(freq * 0.5f); // octave lower
        }
        else if (msg.isNoteOff())
        {
            if (msg.getNoteNumber() == currentMidiNote)
                currentMidiNote = -1;
        }
    }

    // Synthesize audio only if a note is active
    float gainOsc1   = *parameters.getRawParameterValue("osc1Gain");
    float gainOsc2   = *parameters.getRawParameterValue("osc2Gain");
    float gainSub    = *parameters.getRawParameterValue("subGain");
    float gainNoise  = *parameters.getRawParameterValue("noiseGain");
    float masterGain = *parameters.getRawParameterValue("masterGain");
    
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        float sampleValue = 0.0f;
    
        if (currentMidiNote != -1)
        {
            float s1 = osc1.renderSample() * gainOsc1;
            float s2 = osc2.renderSample() * gainOsc2;
            float sub = subOsc.renderSample() * gainSub;
            float ns = noise.renderSample() * gainNoise;
    
            float mix = (s1 + s2 + sub + ns) * 0.25f * 0.75f;  // 25% quieter overall
            sampleValue = mix * (masterGain / 0.4f);        // normalize around 40%
        }
    
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample(ch, sample, sampleValue);
    }

                // 🧠 Apply the filter to the whole audio buffer after synthesis
                float cutoff = std::max(20.0f, static_cast<float>(*parameters.getRawParameterValue("cutoff")));
                float resonance = std::clamp(static_cast<float>(*parameters.getRawParameterValue("resonance")), 0.1f, 1.0f);
            
                filter.setCutoffFrequencyHz(cutoff);
                filter.setResonance(resonance);
                
                juce::dsp::AudioBlock<float> block(buffer);
                juce::dsp::ProcessContextReplacing<float> context(block);
                filter.process(context);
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
    params.push_back(std::make_unique<juce::AudioParameterFloat>("masterGain", "Master Gain", 0.0f, 1.0f, 0.4f));  // default = 40%
    params.push_back(std::make_unique<juce::AudioParameterFloat>("cutoff", "Cutoff", juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.5f), 1000.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("resonance", "Resonance", 0.1f, 1.0f, 0.3f));
    
    

    return { params.begin(), params.end() };
}

juce::AudioProcessorEditor* RAWAudioProcessor::createEditor()
{
    return new RAWAudioProcessorEditor(*this);
}


