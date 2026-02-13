/*
  ==============================================================================

    PluginEditor.h
    Created: 02/12/2026
    Author: Daniel James
    Description: Audio processor for awesome delay VST plugin

  ==============================================================================
*/


#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
// GUI class for Awesome Delay plugin
// Manages all sliders, labels, preset box, and their attachments to parameters
//==============================================================================
class AwesomeDelayAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    // Constructor: links this editor to the processor and sets up the GUI
    AwesomeDelayAudioProcessorEditor(AwesomeDelayAudioProcessor&);

    // Destructor
    ~AwesomeDelayAudioProcessorEditor() override;

    // Paint callback: draw background and border
    void paint(juce::Graphics&) override;

    // Layout callback: positions sliders, labels, and preset box
    void resized() override;

private:
    // Reference to the processor
    AwesomeDelayAudioProcessor& processor;

    //==========================
    // Sliders for delay parameters
    //==========================
    juce::Slider timeSlider;     // Delay time in milliseconds
    juce::Slider feedbackSlider; // Feedback amount (0–1, displayed as 0–100%)
    juce::Slider mixSlider;      // Dry/wet mix (0–1, displayed as 0–100%)
    juce::Slider gainSlider;     // Output gain in decibels

    //==========================
    // Labels for sliders
    //==========================
    juce::Label timeLabel;
    juce::Label feedbackLabel;
    juce::Label mixLabel;
    juce::Label gainLabel;
    juce::Label titleLabel;     // Plugin title

    //==========================
    // Preset selection dropdown
    //==========================
    juce::ComboBox presetBox;

    //==========================
    // Attachments to link sliders to processor parameters
    //==========================
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> timeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> feedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;

    // Prevent copying and enable leak detection
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AwesomeDelayAudioProcessorEditor)
};
