#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class ReverbReggaetonDembowAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit ReverbReggaetonDembowAudioProcessorEditor(ReverbReggaetonDembowAudioProcessor&);
    ~ReverbReggaetonDembowAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    ReverbReggaetonDembowAudioProcessor& audioProcessor;
    juce::Label title, subtitle, eqLabel, compLabel, reverbLabel, delayLabel, footer;
    juce::ComboBox eqChoice, compChoice, reverbChoice, delayChoice;
    juce::ToggleButton eqOn { "ON" }, compOn { "ON" }, reverbOn { "ON" }, delayOn { "ON" }, limiterOn { "LIMITER" }, doublerOn { "DOUBLER" };
    juce::Slider output;
    using ChoiceAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<ChoiceAttachment> eqAttachment, compAttachment, reverbAttachment, delayAttachment;
    std::unique_ptr<ButtonAttachment> eqOnAttachment, compOnAttachment, reverbOnAttachment, delayOnAttachment, limiterAttachment, doublerAttachment;
    std::unique_ptr<SliderAttachment> outputAttachment;
    void styleChoice(juce::ComboBox&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverbReggaetonDembowAudioProcessorEditor)
};
