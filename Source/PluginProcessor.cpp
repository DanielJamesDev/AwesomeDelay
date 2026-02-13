/*
  ==============================================================================

    PluginProcessor.cpp
    Created: 02/12/2026
    Author: Daniel James
    Description: Audio processor for awesome delay VST plugin

  ==============================================================================
*/


#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
// Constructor: initializes buses, parameters, presets, and smoothing objects
AwesomeDelayAudioProcessor::AwesomeDelayAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    apvts(*this, nullptr, "PARAMETERS", createParameters()),
    presets(createFactoryPresets())
{
    // Cache raw parameter pointers for fast access
    timeParam = apvts.getRawParameterValue("TIME");
    feedbackParam = apvts.getRawParameterValue("FEEDBACK");
    mixParam = apvts.getRawParameterValue("MIX");
    gainParam = apvts.getRawParameterValue("GAIN");

    // Initialize smoothed values with default sample rate and smoothing times
    delayTimeSmoothed.reset(44100.0, 0.5);
    feedbackSmoothed.reset(44100.0, 0.1);
    mixSmoothed.reset(44100.0, 0.1);
    gainSmoothed.reset(44100.0, 0.1);
}

//==============================================================================
// Define plugin parameters exposed to the host and GUI
juce::AudioProcessorValueTreeState::ParameterLayout
AwesomeDelayAudioProcessor::createParameters()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Delay time: 20–2000 ms, skewed around 500 ms for more natural control
    auto timeRange = juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.5f);
    timeRange.setSkewForCentre(500.0f);

    // Add parameters: TIME, FEEDBACK, MIX, GAIN
    layout.add(std::make_unique<juce::AudioParameterFloat>("TIME", "Delay Time", timeRange, 500.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("FEEDBACK", "Feedback",
        juce::NormalisableRange<float>(0.0f, 0.95f, 0.01f), 0.4f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("MIX", "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("GAIN", "Output Gain",
        juce::NormalisableRange<float>(-24.0f, 6.0f, 0.1f), 0.0f));

    return layout;
}

//==============================================================================
// Prepare delay buffer and smoothing objects for playback
void AwesomeDelayAudioProcessor::prepareToPlay(double newSampleRate, int samplesPerBlock)
{
    sr = newSampleRate;

    // Allocate a delay buffer: 2 channels, enough for 2 seconds + safety margin
    int maxDelaySamples = static_cast<int>(2.0 * sr) + samplesPerBlock * 2;
    delayBuffer.setSize(2, maxDelaySamples);
    delayBuffer.clear();
    writePosition = 0;

    // Reset smoothing objects with new sample rate
    delayTimeSmoothed.reset(sr, 0.5);
    feedbackSmoothed.reset(sr, 0.01); // tighter smoothing to avoid runaway feedback
    mixSmoothed.reset(sr, 0.1);
    gainSmoothed.reset(sr, 0.1);
}

//==============================================================================
// Clear delay buffer when resources are released
void AwesomeDelayAudioProcessor::releaseResources()
{
    delayBuffer.clear();
    writePosition = 0;
}

//==============================================================================
// Main audio processing loop
void AwesomeDelayAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();
    const int bufferSize = delayBuffer.getNumSamples();

    // Load target values from parameters
    float timeTarget = timeParam->load();
    float feedbackTarget = feedbackParam->load();
    float mixTarget = mixParam->load();
    float gainTarget = gainParam->load();

    // Update smoothed values
    delayTimeSmoothed.setTargetValue(timeTarget);
    feedbackSmoothed.setTargetValue(feedbackTarget);
    mixSmoothed.setTargetValue(mixTarget);
    gainSmoothed.setTargetValue(gainTarget);

    // Process each sample
    for (int i = 0; i < numSamples; ++i)
    {
        const float delayMs = juce::jmax(delayTimeSmoothed.getNextValue(), 20.0f);
        const float feedback = juce::jlimit(0.0f, 0.95f, feedbackSmoothed.getNextValue());
        const float mix = mixSmoothed.getNextValue();
        const float gain = juce::Decibels::decibelsToGain(gainSmoothed.getNextValue());

        // Convert delay time from milliseconds to fractional samples
        const float delaySamplesFloat = delayMs * 0.001f * sr;
        const int   delaySamplesInt = static_cast<int>(delaySamplesFloat);
        const float frac = delaySamplesFloat - static_cast<float>(delaySamplesInt);

        // Process each channel
        for (int ch = 0; ch < numChannels && ch < 2; ++ch)
        {
            auto* channelData = buffer.getWritePointer(ch);
            auto* delayData = delayBuffer.getWritePointer(ch);

            // Calculate positions for linear interpolation
            int readPos1 = writePosition - delaySamplesInt;
            int readPos2 = writePosition - (delaySamplesInt + 1);

            while (readPos1 < 0) readPos1 += bufferSize;
            while (readPos2 < 0) readPos2 += bufferSize;
            readPos1 %= bufferSize;
            readPos2 %= bufferSize;

            const float input = channelData[i];
            const float delayed1 = delayData[readPos1];
            const float delayed2 = delayData[readPos2];
            const float delayed = delayed1 * (1.0f - frac) + delayed2 * frac;

            // Write into delay buffer with feedback
            delayData[writePosition] = input + delayed * feedback;

            // Denormal number protection
            if (std::abs(delayData[writePosition]) < 1.0e-12f)
                delayData[writePosition] = 0.0f;

            // Mix dry/wet signal and apply gain
            channelData[i] = (input * (1.0f - mix) + delayed * mix) * gain;
        }

        // Increment write position
        writePosition = (writePosition + 1) % bufferSize;
    }
}

//==============================================================================
// Load a preset by index
void AwesomeDelayAudioProcessor::setCurrentProgram(int index)
{
    if (index >= 0 && index < static_cast<int>(presets.size()))
    {
        currentPreset = index;
        const auto& p = presets[index];

        auto timeRange = apvts.getParameterRange("TIME");
        auto feedbackRange = apvts.getParameterRange("FEEDBACK");
        auto mixRange = apvts.getParameterRange("MIX");
        auto gainRange = apvts.getParameterRange("GAIN");

        apvts.getParameter("TIME")->setValueNotifyingHost(timeRange.convertTo0to1(p.time));
        apvts.getParameter("FEEDBACK")->setValueNotifyingHost(feedbackRange.convertTo0to1(p.feedback));
        apvts.getParameter("MIX")->setValueNotifyingHost(mixRange.convertTo0to1(p.mix));
        apvts.getParameter("GAIN")->setValueNotifyingHost(gainRange.convertTo0to1(p.gain));
    }
}

// Return the name of a preset
const juce::String AwesomeDelayAudioProcessor::getProgramName(int index)
{
    if (index >= 0 && index < static_cast<int>(presets.size()))
        return presets[index].name;
    return {};
}

//==============================================================================
// Save plugin state
void AwesomeDelayAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    xml->setAttribute("currentPreset", currentPreset);
    copyXmlToBinary(*xml, destData);
}

// Load plugin state
void AwesomeDelayAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(apvts.state.getType()))
    {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
        currentPreset = xml->getIntAttribute("currentPreset", 0);
    }
}

//==============================================================================
// Create the editor GUI
juce::AudioProcessorEditor* AwesomeDelayAudioProcessor::createEditor()
{
    return new AwesomeDelayAudioProcessorEditor(*this);
}

//==============================================================================
// Required by JUCE: factory function
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AwesomeDelayAudioProcessor();
}
