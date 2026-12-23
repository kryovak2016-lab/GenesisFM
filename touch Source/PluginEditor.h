#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SF2LoaderAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    SF2LoaderAudioProcessorEditor(SF2LoaderAudioProcessor&);
    ~SF2LoaderAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SF2LoaderAudioProcessor& audioProcessor;
    
    // The background image
    juce::Image backgroundImage;
    
    // The Knobs (Wheels and Dials)
    juce::Slider pitchKnob;
    juce::Slider modKnob;
    juce::Slider volumeKnob;
    juce::Slider attackKnob;
    
    // File loader button (we'll put this at the bottom)
    juce::TextButton loadButton { "LOAD .SF2" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SF2LoaderAudioProcessorEditor)
};
    statusLabel.setText("No SoundFont Loaded", juce::dontSendNotification);
    statusLabel.setJustificationType(juce::Justification::centred);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::white);

    setSize(400, 200);
}

SF2LoaderAudioProcessorEditor::~SF2LoaderAudioProcessorEditor() {}

void SF2LoaderAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour::fromFloatRGBA(0.12f, 0.12f, 0.15f, 1.0f));
}

void SF2LoaderAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    loadButton.setBounds(area.removeFromTop(60));
    area.removeFromTop(20);
    statusLabel.setBounds(area);
}
