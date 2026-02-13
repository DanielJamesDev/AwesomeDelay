/*
  ==============================================================================

    PluginEditor.cpp
    Created: 02/12/2026
    Author: Daniel James
    Description: Audio processor for Awesome Delay VST plugin

  ==============================================================================
*/


#include "PluginEditor.h"

//==============================================================================
// Constructor: sets up all GUI components, slider attachments, and presets
AwesomeDelayAudioProcessorEditor::AwesomeDelayAudioProcessorEditor(AwesomeDelayAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    // Set plugin window size
    setSize(650, 350);

    //==========================
    // Title Label
    //==========================
    titleLabel.setText("Awesome Delay", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(28.0f, juce::Font::plain));
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(titleLabel);

    //==========================
    // TIME SLIDER (milliseconds)
    //==========================
    timeSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    timeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    timeSlider.setTextValueSuffix(" ms");
    timeSlider.setNumDecimalPlacesToDisplay(0);
    timeSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    timeSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff333333));
    addAndMakeVisible(timeSlider);

    timeLabel.setText("Time", juce::dontSendNotification);
    timeLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    timeLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    timeLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(timeLabel);

    //==========================
    // FEEDBACK SLIDER (0–1, shown as 0–100%)
    //==========================
    feedbackSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    feedbackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    feedbackSlider.setTextValueSuffix(" %");
    feedbackSlider.setNumDecimalPlacesToDisplay(0);
    feedbackSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    feedbackSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff333333));

    // Display conversion: 0.0–1.0 → 0–100% and back
    feedbackSlider.textFromValueFunction = [](double value) {
        return juce::String(static_cast<int>(value * 100.0)) + "%";
    };
    feedbackSlider.valueFromTextFunction = [](const juce::String& text) {
        return text.getFloatValue() / 100.0;
    };
    addAndMakeVisible(feedbackSlider);

    feedbackLabel.setText("Feedback", juce::dontSendNotification);
    feedbackLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    feedbackLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    feedbackLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(feedbackLabel);

    //==========================
    // MIX SLIDER (0–1, shown as 0–100%)
    //==========================
    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    mixSlider.setTextValueSuffix(" %");
    mixSlider.setNumDecimalPlacesToDisplay(0);
    mixSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    mixSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff333333));

    mixSlider.textFromValueFunction = [](double value) {
        return juce::String(static_cast<int>(value * 100.0)) + "%";
    };
    mixSlider.valueFromTextFunction = [](const juce::String& text) {
        return text.getFloatValue() / 100.0;
    };
    addAndMakeVisible(mixSlider);

    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    mixLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);

    //==========================
    // GAIN SLIDER (dB)
    //==========================
    gainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    gainSlider.setTextValueSuffix(" dB");
    gainSlider.setNumDecimalPlacesToDisplay(1);
    gainSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    gainSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff333333));
    addAndMakeVisible(gainSlider);

    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    gainLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    gainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(gainLabel);

    //==========================
    // SLIDER ATTACHMENTS: link GUI sliders to processor parameters
    //==========================
    timeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, "TIME", timeSlider);
    feedbackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, "FEEDBACK", feedbackSlider);
    mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, "MIX", mixSlider);
    gainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        processor.apvts, "GAIN", gainSlider);

    //==========================
    // PRESET DROPDOWN
    //==========================
    for (int i = 0; i < processor.getNumPrograms(); ++i)
        presetBox.addItem(processor.getProgramName(i), i + 1);

    presetBox.setSelectedId(processor.getCurrentProgram() + 1);
    presetBox.onChange = [this] {
        processor.setCurrentProgram(presetBox.getSelectedItemIndex());
    };
    presetBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff333333));
    presetBox.setColour(juce::ComboBox::textColourId, juce::Colours::white);
    presetBox.setColour(juce::ComboBox::arrowColourId, juce::Colours::cyan);
    addAndMakeVisible(presetBox);
}

//==============================================================================
// Destructor
AwesomeDelayAudioProcessorEditor::~AwesomeDelayAudioProcessorEditor() {}

//==============================================================================
// Paint background and border
void AwesomeDelayAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black); // dark background
   
}

//==============================================================================
// Layout sliders, labels, and preset box dynamically
void AwesomeDelayAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();

    // Title at top
    titleLabel.setBounds(area.removeFromTop(50));

    // Preset dropdown
    auto presetArea = area.removeFromTop(60);
    presetBox.setBounds(presetArea.withTrimmedTop(15)
        .withTrimmedBottom(15)
        .withWidth(200)
        .withX((getWidth() - 200) / 2));

    // Slider grid setup
    int sliderWidth = 100;
    int sliderHeight = 100;
    int spacing = 40;
    int totalWidth = 4 * sliderWidth + 3 * spacing;
    int startX = (getWidth() - totalWidth) / 2;
    int yPos = 150;

    // Arrange sliders and labels
    timeSlider.setBounds(startX, yPos, sliderWidth, sliderHeight);
    timeLabel.setBounds(startX, yPos - 25, sliderWidth, 25);

    feedbackSlider.setBounds(startX + sliderWidth + spacing, yPos, sliderWidth, sliderHeight);
    feedbackLabel.setBounds(startX + sliderWidth + spacing, yPos - 25, sliderWidth, 25);

    mixSlider.setBounds(startX + 2 * (sliderWidth + spacing), yPos, sliderWidth, sliderHeight);
    mixLabel.setBounds(startX + 2 * (sliderWidth + spacing), yPos - 25, sliderWidth, 25);

    gainSlider.setBounds(startX + 3 * (sliderWidth + spacing), yPos, sliderWidth, sliderHeight);
    gainLabel.setBounds(startX + 3 * (sliderWidth + spacing), yPos - 25, sliderWidth, 25);
}
