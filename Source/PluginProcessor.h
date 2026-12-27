#pragma once
#include <JuceHeader.h>

class ReverbReggaetonDembowAudioProcessor final : public juce::AudioProcessor
{
public:
    ReverbReggaetonDembowAudioProcessor();
    ~ReverbReggaetonDembowAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Reverb Regueton y Dembow"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 5.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    struct VoicePreset { float lowDb, midDb, highDb, thresholdDb, ratio, attackMs, releaseMs, room, reverbWet, delayMs, feedback, delayWet; };
    static VoicePreset getPreset(int artistIndex);
    void updateReverb(int artistIndex);

    double currentSampleRate = 44100.0;
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters reverbParams;
    std::vector<std::vector<float>> delayBuffer;
    int delayWritePosition = 0;
    std::vector<float> lowState, highState, compEnvelope, doublerBuffer;
    int doublerWritePosition = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverbReggaetonDembowAudioProcessor)
};
