#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
const juce::StringArray artistNames {
    "Bad Bunny", "Anuel AA", "Karol G", "Feid", "Rauw Alejandro", "Daddy Yankee",
    "Ozuna", "J Balvin", "Arcangel", "Wisin & Yandel", "El Alfa", "Rochy RD",
    "La Perversa", "Bulin 47", "Yaisel LM", "Chimbala", "Melymel", "Dembow Clasico"
};
float dbToGain(float db) { return juce::Decibels::decibelsToGain(db); }
}

ReverbReggaetonDembowAudioProcessor::ReverbReggaetonDembowAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout ReverbReggaetonDembowAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    auto addChoice = [&layout](const char* id, const char* name) {
        juce::StringArray choices { "Bad Bunny", "Anuel AA", "Karol G", "Feid", "Rauw Alejandro", "Daddy Yankee", "Ozuna", "J Balvin", "Arcangel", "Wisin & Yandel", "El Alfa", "Rochy RD", "La Perversa", "Bulin 47", "Yaisel LM", "Chimbala", "Melymel", "Dembow Clasico" };
        layout.add(std::make_unique<juce::AudioParameterChoice>(id, name, choices, 0));
    };
    auto addBool = [&layout](const char* id, const char* name, bool initial) {
        layout.add(std::make_unique<juce::AudioParameterBool>(id, name, initial));
    };
    addChoice("eqArtist", "EQ Artist"); addChoice("compArtist", "Compressor Artist");
    addChoice("reverbArtist", "Reverb Artist"); addChoice("delayArtist", "Delay Artist");
    addBool("eqOn", "EQ On", true); addBool("compOn", "Compressor On", true);
    addBool("reverbOn", "Reverb On", true); addBool("delayOn", "Delay On", true);
    addBool("limiterOn", "Limiter On", true); addBool("doublerOn", "Doubler On", false);
    layout.add(std::make_unique<juce::AudioParameterFloat>("output", "Output", juce::NormalisableRange<float>(-18.0f, 6.0f, 0.1f), 0.0f));
    return layout;
}

bool ReverbReggaetonDembowAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& in = layouts.getMainInputChannelSet();
    const auto& out = layouts.getMainOutputChannelSet();
    return (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo()) && in == out;
}

void ReverbReggaetonDembowAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    const int channels = juce::jmax(1, getTotalNumOutputChannels());
    lowState.assign((size_t) channels, 0.0f); highState.assign((size_t) channels, 0.0f);
    compEnvelope.assign((size_t) channels, 0.0f);
    const int maxDelay = (int) (sampleRate * 2.0) + samplesPerBlock + 1;
    delayBuffer.assign((size_t) channels, std::vector<float>((size_t) maxDelay, 0.0f));
    doublerBuffer.assign((size_t) channels * (size_t) ((int)(sampleRate * 0.04) + 2), 0.0f);
    delayWritePosition = doublerWritePosition = 0;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, (juce::uint32) channels };
    reverb.prepare(spec);
    reverb.reset();
}

void ReverbReggaetonDembowAudioProcessor::releaseResources() { reverb.reset(); }

ReverbReggaetonDembowAudioProcessor::VoicePreset ReverbReggaetonDembowAudioProcessor::getPreset(int i)
{
    // Artist-inspired starting points, not artists' private studio settings.
    static const VoicePreset presets[] = {
        {0.0f, 1.5f, 2.5f, -16.0f, 3.0f, 5.0f, 100.0f, 0.55f, 0.28f, 280.0f, 0.25f, 0.18f},
        {1.0f, 0.5f, 3.0f, -18.0f, 4.0f, 3.0f, 85.0f, 0.42f, 0.22f, 330.0f, 0.30f, 0.16f},
        {0.5f, 1.0f, 2.0f, -17.0f, 3.2f, 8.0f, 120.0f, 0.62f, 0.30f, 360.0f, 0.24f, 0.20f},
        {0.0f, 1.0f, 3.0f, -15.0f, 2.8f, 10.0f, 140.0f, 0.70f, 0.34f, 420.0f, 0.28f, 0.22f},
        {0.0f, 0.5f, 2.5f, -16.0f, 3.0f, 6.0f, 110.0f, 0.60f, 0.30f, 300.0f, 0.32f, 0.20f},
        {1.5f, 1.0f, 2.0f, -14.0f, 2.5f, 5.0f, 90.0f, 0.45f, 0.22f, 250.0f, 0.20f, 0.15f},
        {0.0f, 1.0f, 2.5f, -16.0f, 3.0f, 7.0f, 120.0f, 0.58f, 0.28f, 380.0f, 0.25f, 0.18f},
        {0.0f, 0.8f, 2.0f, -16.0f, 2.8f, 8.0f, 130.0f, 0.55f, 0.27f, 340.0f, 0.25f, 0.18f},
        {0.5f, 1.2f, 2.8f, -17.0f, 3.5f, 5.0f, 100.0f, 0.50f, 0.26f, 310.0f, 0.28f, 0.19f},
        {1.0f, 0.5f, 2.0f, -15.0f, 2.7f, 8.0f, 125.0f, 0.52f, 0.25f, 270.0f, 0.22f, 0.17f},
        {1.5f, 1.0f, 3.0f, -14.0f, 3.5f, 2.0f, 75.0f, 0.38f, 0.18f, 220.0f, 0.35f, 0.20f},
        {1.0f, 1.0f, 2.5f, -15.0f, 3.8f, 3.0f, 80.0f, 0.42f, 0.20f, 240.0f, 0.32f, 0.18f},
        {0.5f, 1.5f, 3.0f, -16.0f, 3.2f, 4.0f, 90.0f, 0.48f, 0.24f, 260.0f, 0.30f, 0.20f},
        {1.5f, 0.8f, 2.0f, -14.0f, 3.0f, 3.0f, 85.0f, 0.40f, 0.20f, 210.0f, 0.34f, 0.18f},
        {1.0f, 1.0f, 2.5f, -15.0f, 3.4f, 3.0f, 90.0f, 0.43f, 0.21f, 230.0f, 0.32f, 0.18f},
        {1.5f, 0.5f, 2.5f, -14.0f, 3.5f, 2.5f, 80.0f, 0.38f, 0.18f, 200.0f, 0.35f, 0.20f},
        {0.5f, 1.2f, 2.5f, -15.0f, 3.2f, 4.0f, 95.0f, 0.45f, 0.22f, 250.0f, 0.30f, 0.19f},
        {0.0f, 1.0f, 2.0f, -16.0f, 3.0f, 6.0f, 110.0f, 0.52f, 0.25f, 300.0f, 0.25f, 0.18f},
        {1.0f, 0.8f, 2.2f, -15.0f, 3.0f, 4.0f, 95.0f, 0.44f, 0.22f, 230.0f, 0.30f, 0.18f}
    };
    return presets[juce::jlimit(0, 17, i)];
}

void ReverbReggaetonDembowAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels(), samples = buffer.getNumSamples();
    auto get = [this](const char* id) { return parameters.getRawParameterValue(id)->load(); };
    const int eqIdx = (int)get("eqArtist"), compIdx = (int)get("compArtist");
    const int revIdx = (int)get("reverbArtist"), delIdx = (int)get("delayArtist");
    const auto eq = getPreset(eqIdx), comp = getPreset(compIdx), rev = getPreset(revIdx), del = getPreset(delIdx);
    const bool eqOn = get("eqOn") > 0.5f, compOn = get("compOn") > 0.5f;
    const bool revOn = get("reverbOn") > 0.5f, delOn = get("delayOn") > 0.5f;
    const bool limiterOn = get("limiterOn") > 0.5f, doublerOn = get("doublerOn") > 0.5f;
    const float outputGain = dbToGain(get("output"));

    reverbParams.roomSize = rev.room; reverbParams.damping = 0.55f;
    reverbParams.wetLevel = revOn ? rev.reverbWet : 0.0f; reverbParams.dryLevel = 1.0f;
    reverbParams.width = 1.0f; reverbParams.freezeMode = 0.0f; reverb.setParameters(reverbParams);

    const int delaySize = delayBuffer.empty() ? 0 : (int)delayBuffer[0].size();
    const int delaySamples = juce::jlimit(1, juce::jmax(1, delaySize - 1), (int)(currentSampleRate * del.delayMs / 1000.0f));
    const int doublerSize = (int)(currentSampleRate * 0.04) + 2;
    const int doublerSamples = juce::jlimit(1, doublerSize - 1, (int)(currentSampleRate * 0.018));
    const float lowAlpha = 1.0f - std::exp(-2.0f * juce::MathConstants<float>::pi * 180.0f / (float)currentSampleRate);
    const float highAlpha = 1.0f - std::exp(-2.0f * juce::MathConstants<float>::pi * 3500.0f / (float)currentSampleRate);
    const float attackCoeff = std::exp(-1.0f / ((comp.attackMs * 0.001f) * (float)currentSampleRate));
    const float releaseCoeff = std::exp(-1.0f / ((comp.releaseMs * 0.001f) * (float)currentSampleRate));
    const float threshold = dbToGain(comp.thresholdDb);
    const float ratio = juce::jmax(1.0f, comp.ratio);

    for (int n = 0; n < samples; ++n)
    {
        for (int ch = 0; ch < channels; ++ch)
        {
            float x = buffer.getSample(ch, n);
            if (eqOn)
            {
                lowState[(size_t)ch] += lowAlpha * (x - lowState[(size_t)ch]);
                highState[(size_t)ch] += highAlpha * (x - highState[(size_t)ch]);
                const float lowBand = lowState[(size_t)ch];
                const float highBand = x - highState[(size_t)ch];
                const float midBand = x - lowBand - highBand;
                x += lowBand * (dbToGain(eq.lowDb) - 1.0f) + midBand * (dbToGain(eq.midDb) - 1.0f) + highBand * (dbToGain(eq.highDb) - 1.0f);
            }
            if (compOn)
            {
                const float level = std::abs(x);
                auto& env = compEnvelope[(size_t)ch];
                const float coeff = level > env ? attackCoeff : releaseCoeff;
                env = coeff * env + (1.0f - coeff) * level;
                if (env > threshold)
                {
                    const float compressed = threshold * std::pow(env / threshold, 1.0f / ratio);
                    x *= compressed / juce::jmax(env, 1.0e-6f);
                }
            }
            if (delOn && delaySize > 1)
            {
                const int read = (delayWritePosition - delaySamples + delaySize) % delaySize;
                const float echo = delayBuffer[(size_t)ch][(size_t)read];
                delayBuffer[(size_t)ch][(size_t)delayWritePosition] = x + echo * del.feedback;
                x += echo * del.delayWet;
            }
            if (doublerOn && !doublerBuffer.empty())
            {
                const int stride = doublerSize;
                const int base = ch * stride;
                const int read = (doublerWritePosition - doublerSamples + stride) % stride;
                x = 0.82f * x + 0.18f * doublerBuffer[(size_t)(base + read)];
                doublerBuffer[(size_t)(base + doublerWritePosition)] = buffer.getSample(ch, n);
            }
            buffer.setSample(ch, n, x);
        }
        if (delaySize > 1) delayWritePosition = (delayWritePosition + 1) % delaySize;
        if (doublerSize > 1) doublerWritePosition = (doublerWritePosition + 1) % doublerSize;
    }
    if (revOn)
    {
        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        reverb.process(context);
    }
    for (int ch = 0; ch < channels; ++ch)
        for (int n = 0; n < samples; ++n)
        {
            float y = buffer.getSample(ch, n);
            if (limiterOn) y = std::tanh(y * 1.15f) / std::tanh(1.15f);
            buffer.setSample(ch, n, y * outputGain);
        }
}

void ReverbReggaetonDembowAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState(); std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}
void ReverbReggaetonDembowAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* ReverbReggaetonDembowAudioProcessor::createEditor() { return new ReverbReggaetonDembowAudioProcessorEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ReverbReggaetonDembowAudioProcessor(); }
