cmake_minimum_required(VERSION 3.22)
project(ReverbReggaetonDembow VERSION 0.1.0)

option(RRD_FETCH_JUCE "Download JUCE when it is not available locally" ON)
if(RRD_FETCH_JUCE)
    include(FetchContent)
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
else()
    find_package(JUCE CONFIG REQUIRED)
endif()

juce_add_plugin(ReverbReggaetonDembow
    COMPANY_NAME "RAYSKIP TV"
    BUNDLE_ID "tv.rayskip.reverbreggaetondembow"
    PLUGIN_MANUFACTURER_CODE RySk
    PLUGIN_CODE RrDb
    FORMATS VST3
    PRODUCT_NAME "Reverb Regueton y Dembow"
    DESCRIPTION "Artist-inspired vocal processing for reggaeton and dembow"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(ReverbReggaetonDembow)
target_sources(ReverbReggaetonDembow PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(ReverbReggaetonDembow PRIVATE cxx_std_20)
target_compile_definitions(ReverbReggaetonDembow PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(ReverbReggaetonDembow PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
