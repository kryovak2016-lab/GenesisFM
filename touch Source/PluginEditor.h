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
