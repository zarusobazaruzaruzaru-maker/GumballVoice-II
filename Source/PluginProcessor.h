#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "TestTone.h"

class GumballVoiceProcessor final : public juce::AudioProcessor
{
public:
    GumballVoiceProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void reset() override { tone.reset(); }
    bool isBusesLayoutSupported (const BusesLayout&) const override;

    using juce::AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.01; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}

private:
    TestTone tone;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GumballVoiceProcessor)
};
