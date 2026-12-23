#pragma once
#include <JuceHeader.h>

// Forward declaration for the TinySoundFont C-struct
struct tsf; 

class SF2LoaderAudioProcessor : public juce::AudioProcessor
{
public:
    SF2LoaderAudioProcessor();
    ~SF2LoaderAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Public method for the UI to call when a file is selected
    void loadSoundFont(const juce::File& file);

private:
    double sampleRate = 44100.0;
    
    // Pointer to our TinySoundFont instance
    tsf* soundFont = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SF2LoaderAudioProcessor)
};
