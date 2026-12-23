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
