#include "PluginEditor.h"

ReverbReggaetonDembowAudioProcessorEditor::ReverbReggaetonDembowAudioProcessorEditor(ReverbReggaetonDembowAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(900, 590);
    title.setText("REVERB", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(38.0f, juce::Font::bold)));
    title.setJustificationType(juce::Justification::centred);
    title.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(title);
    subtitle.setText("REGUETON Y DEMBOW  •  BY RAYSKIP TV  •  VST3", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    subtitle.setJustificationType(juce::Justification::centred);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff35d9ff)); addAndMakeVisible(subtitle);

    auto setupLabel = [this](juce::Label& l, const juce::String& text) {
        l.setText(text, juce::dontSendNotification); l.setFont(juce::Font(juce::FontOptions(18.0f, juce::Font::bold)));
        l.setColour(juce::Label::textColourId, juce::Colour(0xffff4bd8)); l.setJustificationType(juce::Justification::centredLeft); addAndMakeVisible(l);
    };
    setupLabel(eqLabel, "01  ECUALIZACION"); setupLabel(compLabel, "02  COMPRESOR");
    setupLabel(reverbLabel, "03  REVERB"); setupLabel(delayLabel, "04  DELAY");
    const juce::StringArray names { "Bad Bunny", "Anuel AA", "Karol G", "Feid", "Rauw Alejandro", "Daddy Yankee", "Ozuna", "J Balvin", "Arcangel", "Wisin & Yandel", "El Alfa", "Rochy RD", "La Perversa", "Bulin 47", "Yaisel LM", "Chimbala", "Melymel", "Dembow Clasico" };
    for (auto* box : { &eqChoice, &compChoice, &reverbChoice, &delayChoice })
    {
        box->addItemList(names, 1); styleChoice(*box); addAndMakeVisible(*box);
    }
    for (auto* button : { &eqOn, &compOn, &reverbOn, &delayOn, &limiterOn, &doublerOn }) addAndMakeVisible(*button);
    output.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag); output.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    output.setTextValueSuffix(" dB"); addAndMakeVisible(output);

    auto& vts = audioProcessor.parameters;
    eqAttachment = std::make_unique<ChoiceAttachment>(vts, "eqArtist", eqChoice);
    compAttachment = std::make_unique<ChoiceAttachment>(vts, "compArtist", compChoice);
    reverbAttachment = std::make_unique<ChoiceAttachment>(vts, "reverbArtist", reverbChoice);
    delayAttachment = std::make_unique<ChoiceAttachment>(vts, "delayArtist", delayChoice);
    eqOnAttachment = std::make_unique<ButtonAttachment>(vts, "eqOn", eqOn);
    compOnAttachment = std::make_unique<ButtonAttachment>(vts, "compOn", compOn);
    reverbOnAttachment = std::make_unique<ButtonAttachment>(vts, "reverbOn", reverbOn);
    delayOnAttachment = std::make_unique<ButtonAttachment>(vts, "delayOn", delayOn);
    limiterAttachment = std::make_unique<ButtonAttachment>(vts, "limiterOn", limiterOn);
    doublerAttachment = std::make_unique<ButtonAttachment>(vts, "doublerOn", doublerOn);
    outputAttachment = std::make_unique<SliderAttachment>(vts, "output", output);
    footer.setText("Cada modulo elige su artista de forma independiente. Guarda combinaciones como presets del DAW.", juce::dontSendNotification);
    footer.setFont(juce::Font(juce::FontOptions(13.0f))); footer.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    footer.setJustificationType(juce::Justification::centred); addAndMakeVisible(footer);
}

void ReverbReggaetonDembowAudioProcessorEditor::styleChoice(juce::ComboBox& box)
{
    box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff111321));
    box.setColour(juce::ComboBox::textColourId, juce::Colours::white);
    box.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xffa52cff));
    box.setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff35d9ff));
}

void ReverbReggaetonDembowAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff080914));
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff321044), 0.0f, 0.0f, juce::Colour(0xff081b35), (float)getWidth(), (float)getHeight(), false));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 18.0f);
    g.setColour(juce::Colour(0xfff52acb)); g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 18.0f, 2.0f);
    auto panel = [&g](juce::Rectangle<int> r, juce::Colour c) { g.setColour(juce::Colour(0xff101322)); g.fillRoundedRectangle(r.toFloat(), 12.0f); g.setColour(c); g.drawRoundedRectangle(r.toFloat(), 12.0f, 1.8f); };
    panel({ 22, 145, 420, 160 }, juce::Colour(0xffff38d0)); panel({ 458, 145, 420, 160 }, juce::Colour(0xff35cfff));
    panel({ 22, 325, 420, 160 }, juce::Colour(0xffff38d0)); panel({ 458, 325, 420, 160 }, juce::Colour(0xff35cfff));
    g.setColour(juce::Colours::white); g.setFont(14.0f); g.drawText("RAYSKIP TV  |  ARTIST-INSPIRED VOCAL CHAIN", 20, 535, getWidth() - 40, 24, juce::Justification::centred);
}

void ReverbReggaetonDembowAudioProcessorEditor::resized()
{
    title.setBounds(20, 12, getWidth() - 40, 52); subtitle.setBounds(20, 66, getWidth() - 40, 28);
    eqLabel.setBounds(42, 155, 260, 28); compLabel.setBounds(478, 155, 300, 28);
    reverbLabel.setBounds(42, 335, 260, 28); delayLabel.setBounds(478, 335, 260, 28);
    eqChoice.setBounds(42, 205, 260, 34); eqOn.setBounds(320, 205, 90, 34);
    compChoice.setBounds(478, 205, 260, 34); compOn.setBounds(756, 205, 90, 34);
    reverbChoice.setBounds(42, 385, 260, 34); reverbOn.setBounds(320, 385, 90, 34);
    delayChoice.setBounds(478, 385, 260, 34); delayOn.setBounds(756, 385, 90, 34);
    limiterOn.setBounds(42, 455, 130, 28); doublerOn.setBounds(185, 455, 130, 28);
    output.setBounds(730, 445, 110, 75); footer.setBounds(30, 550, getWidth() - 60, 22);
}
