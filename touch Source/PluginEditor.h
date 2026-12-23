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
    
    juce::TextButton loadButton { "Load SoundFont (.sf2)" };
    juce::Label statusLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SF2LoaderAudioProcessorEditor)
};
#include "PluginProcessor.h"
#include "PluginEditor.h"

SF2LoaderAudioProcessorEditor::SF2LoaderAudioProcessorEditor(SF2LoaderAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    addAndMakeVisible(loadButton);
    loadButton.onClick = [this]()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "Select a SoundFont file...", 
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory), 
            "*.sf2"
        );

        auto chooserFlags = juce::FileBrowserComponent::openMode 
                          | juce::FileBrowserComponent::canSelectFiles;

        chooser->launchAsync(chooserFlags, [this, chooser](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file.existsAsFile())
            {
                audioProcessor.loadSoundFont(file);
                statusLabel.setText("Loaded: " + file.getFileName(), juce::dontSendNotification);
            }
        });
    };

    addAndMakeVisible(statusLabel);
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
