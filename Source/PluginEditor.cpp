#include "PluginEditor.h"

GumballVoiceEditor::GumballVoiceEditor (GumballVoiceProcessor& processorToEdit)
    : AudioProcessorEditor (processorToEdit)
{
    setSize (420, 200);
}

void GumballVoiceEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff23262d));

    auto area = getLocalBounds().reduced (20);
    auto footer = area.removeFromBottom (24);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (34.0f, juce::Font::bold));
    g.drawText ("GumballVoice II", area, juce::Justification::centred);

    g.setColour (juce::Colour (0xffaeb4c0));
    g.setFont (juce::FontOptions (14.0f));
    g.drawText ("v" JucePlugin_VersionString "  Step 1", footer, juce::Justification::centred);
}
