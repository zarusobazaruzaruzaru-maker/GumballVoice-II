#pragma once

#include "PluginProcessor.h"

class GumballVoiceEditor final : public juce::AudioProcessorEditor
{
public:
    explicit GumballVoiceEditor (GumballVoiceProcessor&);
    void paint (juce::Graphics&) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GumballVoiceEditor)
};
