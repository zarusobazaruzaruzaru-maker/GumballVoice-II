#include "PluginProcessor.h"
#include "PluginEditor.h"

GumballVoiceProcessor::GumballVoiceProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

void GumballVoiceProcessor::prepareToPlay (double sampleRate, int)
{
    tone.prepare (sampleRate);
}

bool GumballVoiceProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void GumballVoiceProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    int position = 0;

    const auto renderUntil = [&] (int end)
    {
        for (; position < end; ++position)
        {
            const float sample = tone.nextSample();

            for (int channel = 0; channel < numChannels; ++channel)
                buffer.setSample (channel, position, sample);
        }
    };

    for (const auto metadata : midi)
    {
        renderUntil (juce::jlimit (0, numSamples, metadata.samplePosition));

        const auto message = metadata.getMessage();

        if (message.isNoteOn())
            tone.noteOn (message.getNoteNumber());
        else if (message.isNoteOff())
            tone.noteOff (message.getNoteNumber());
        else if (message.isAllNotesOff() || message.isAllSoundOff())
            tone.allNotesOff();
    }

    renderUntil (numSamples);
}

juce::AudioProcessorEditor* GumballVoiceProcessor::createEditor()
{
    return new GumballVoiceEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GumballVoiceProcessor();
}
