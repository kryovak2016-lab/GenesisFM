#define TSF_IMPLEMENTATION
#include "tsf.h"

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <vector>

SF2LoaderAudioProcessor::SF2LoaderAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

SF2LoaderAudioProcessor::~SF2LoaderAudioProcessor() 
{
    if (soundFont) {
        tsf_close(soundFont);
    }
}

void SF2LoaderAudioProcessor::prepareToPlay(double sr, int) 
{ 
    sampleRate = sr; 
    if (soundFont) {
        tsf_set_output(soundFont, TSF_STEREO_INTERLEAVED, sampleRate, 0.0f);
    }
}

void SF2LoaderAudioProcessor::releaseResources() {}

void SF2LoaderAudioProcessor::loadSoundFont(const juce::File& file)
{
    if (soundFont) {
        tsf_close(soundFont);
        soundFont = nullptr;
    }

    soundFont = tsf_load_filename(file.getFullPathName().toRawUTF8());
    
    if (soundFont) {
        tsf_set_output(soundFont, TSF_STEREO_INTERLEAVED, sampleRate, 0.0f);
        tsf_set_preset(soundFont, 0); 
    }
}

void SF2LoaderAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    for (auto i = 0; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    if (!soundFont) return;

    for (const auto metadata : midiMessages)
    {
        auto msg = metadata.getMessage();
        if (msg.isNoteOn()) {
            tsf_note_on(soundFont, 0, msg.getNoteNumber(), msg.getFloatVelocity());
        } 
        else if (msg.isNoteOff()) {
            tsf_note_off(soundFont, 0, msg.getNoteNumber());
        }
    }

    int numSamples = buffer.getNumSamples();
    std::vector<float> interleaved(numSamples * 2);
    tsf_render_float(soundFont, interleaved.data(), numSamples, 0);

    float* channelL = buffer.getWritePointer(0);
    float* channelR = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int i = 0; i < numSamples; ++i) {
        channelL[i] = interleaved[i * 2];
        if (channelR) {
            channelR[i] = interleaved[i * 2 + 1];
        }
    }
    
    midiMessages.clear();
}

juce::AudioProcessorEditor* SF2LoaderAudioProcessor::createEditor()
{
    return new SF2LoaderAudioProcessorEditor(*this);
}

void SF2LoaderAudioProcessor::getStateInformation(juce::MemoryBlock& destData) {
    juce::ignoreUnused(destData);
}

void SF2LoaderAudioProcessor::setStateInformation(const void* data, int sizeInBytes) {
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new SF2LoaderAudioProcessor();
}
