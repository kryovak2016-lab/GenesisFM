cmake_minimum_required(VERSION 3.15)
project(SF2Loader VERSION 1.0.0)

set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE")
add_subdirectory(${JUCE_DIR} JUCE)

juce_add_plugin(SF2Loader
    COMPANY_NAME "RetroAudio"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    PLUGIN_MANUFACTURER_CODE Rtad
    PLUGIN_CODE Sf2l
    FORMATS VST3
    PRODUCT_NAME "SF2 SoundFont Loader"
)

juce_generate_juce_header(SF2Loader)

target_sources(SF2Loader PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_features(SF2Loader PRIVATE cxx_std_17)

target_link_libraries(SF2Loader
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
