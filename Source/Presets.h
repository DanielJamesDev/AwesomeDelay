/*
  ==============================================================================

    PluginProcessor.h
    Created: 02/12/2026
    Author: Daniel James
    Description: Presets for awesome delay VST plugin

  ==============================================================================
*/


#pragma once
#include <JuceHeader.h>

//==============================================================================
// Preset structure for storing delay settings
struct Preset
{
    juce::String name;  // Name of the preset
    float time;         // Delay time in milliseconds
    float feedback;     // Feedback amount (0.0 - 1.0)
    float mix;          // Wet/dry mix (0.0 - 1.0)
    float gain;         // Output gain in dB
};

//==============================================================================
// Factory presets for the delay plugin
inline std::vector<Preset> createFactoryPresets()
{
    return
    {
        { "Clean Slap",    120.0f, 0.25f, 0.35f, 0.0f },
        { "Wide Echo",     450.0f, 0.50f, 0.50f, 0.0f },
        { "Long Throw",    900.0f, 0.65f, 0.55f, 0.0f },
        { "Ambient Tail", 1200.0f, 0.80f, 0.70f,-2.0f },
        { "Infinite Edge",1500.0f, 0.92f, 0.60f,-3.0f },
        { "Analog Slap",   280.0f, 0.45f, 0.40f, 2.0f },
        { "Digital Ping",  80.0f,  0.30f, 0.45f, 0.0f },
        { "Reverse Feel",  650.0f, 0.75f, 0.65f,-1.0f }
    };
}
