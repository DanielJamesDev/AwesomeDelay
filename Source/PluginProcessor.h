/*
  ==============================================================================

    PluginProcessor.h
    Created: 02/12/2026
    Author: Daniel James
    Description: Audio processor for awesome delay VST plugin

  ==============================================================================
*/


#pragma once
#include <JuceHeader.h>
#include "Presets.h"

//==============================================================================
// Main audio processor class for the Awesome Delay plugin
class AwesomeDelayAudioProcessor : public juce::AudioProcessor
{
public:
    // Constructor / Destructor
    AwesomeDelayAudioProcessor();
    ~AwesomeDelayAudioProcessor() override = default;

    //==============================================================================
    // Core audio processing overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    // GUI editor
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //==============================================================================
    // Plugin information
    const juce::String getName() const override { return "Awesome Delay"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    //==============================================================================
    // Channel configuration support
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override
    {
        return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet()
            && !layouts.getMainInputChannelSet().isDisabled();
    }

    //==============================================================================
    // Preset/program management
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override {}
    int getCurrentProgram() override { return currentPreset; }
    int getNumPrograms() override { return static_cast<int>(presets.size()); }

    //==============================================================================
    // State saving/restoring
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==============================================================================
    // Parameter tree for host automation and GUI control
    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameters();

private:
    //==============================================================================
    // Internal delay buffer
    juce::AudioBuffer<float> delayBuffer;
    int writePosition = 0;
    double sr = 44100.0;

    // Smoothed parameters for interpolation
    juce::LinearSmoothedValue<float> delayTimeSmoothed;
    juce::LinearSmoothedValue<float> feedbackSmoothed;
    juce::LinearSmoothedValue<float> mixSmoothed;
    juce::LinearSmoothedValue<float> gainSmoothed;

    // Raw parameter pointers (for efficiency)
    std::atomic<float>* timeParam = nullptr;
    std::atomic<float>* feedbackParam = nullptr;
    std::atomic<float>* mixParam = nullptr;
    std::atomic<float>* gainParam = nullptr;

    // Presets storage
    std::vector<Preset> presets;
    int currentPreset = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AwesomeDelayAudioProcessor)
};
