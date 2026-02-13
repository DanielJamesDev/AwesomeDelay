# AwesomeDelay

<div align="center">
  <img src="awesome_delay_screenshot.png" alt="Awesome Delay Screenshot"/>
</div>
<br>

**Awesome Delay** is a professional-grade audio delay plugin built with JUCE, featuring a clean interface, precise control over echo characteristics, and optimized for creative sound design and mixing applications.

---

## Features

- **4 Rotary Controls:** Time, Feedback, Mix, and Gain for full delay shaping
- **Built-in Presets:** Eight expertly designed presets (Clean Slap, Wide Echo, Long Throw, Ambient Tail, Infinite Edge, Analog Slap, Digital Ping, Reverse Feel)
- **Smooth Parameter Transitions:** Linear smoothing to prevent clicks and artifacts when adjusting controls
- **Stereo Processing:** Full stereo support with independent channel delay
- **VST3 / AU Compatible:** Built using JUCE for cross-platform compatibility  
- **Low CPU Usage:** Efficient processing suitable for live performance and large projects

---

## Controls

| Control      | Range             | Description |
|--------------|-----------------|-------------|
| Time    | 20 ms to 2000 ms    | Sets the delay time between the original and echoed signal |
| Feedback        | 0.0 to 0.95       | Controls how much of the delayed signal is fed back into the delay line |
| Mix       | 0.0 to 1.0  | Balances the dry (original) and wet (delayed) signal |
| Gain     | -24 dB to +6 dB  | Adjusts the output level of the processed signal |


---

## Presets

- **Clean Slap:** Short delay, subtle feedback, perfect for slapback effects 
- **Wide Echo:** Longer delay with moderate feedback, creating spacious stereo echoes 
- **Long Throw:** Extended delay and feedback for ambient textures 
- **Ambient Trail:** Very long delay with high feedback, fading into an ethereal tail
- **Infinite Edge:** Maximum feedback and long delay for experimental infinite repeats
- **Analog Slap:** Classic analog-style slapback with slightly warmer tone 
- **Digital Ping:** Short, bright digital delay with medium mix
- **Reverse Feel:** Medium delay with reversed-style feel and moderate feedback

---

## Installation

1. Open `AwesomeDelay.jucer` in **Projucer**.  
2. Save and export for your target IDE (Visual Studio, Xcode, etc.).  
3. Build the plugin in your IDE.  
4. Load the resulting VST/AU in your DAW of choice.

---

## Usage

- **Starting Points:** Use built-in presets as a base, then tweak controls to taste
- **Sound Design:** Long Throw or Ambient Tail presets are ideal for atmospheric effects 
- **Mixing:** Clean Slap and Wide Echo add width without overpowering the original signal
- **Experimental:** Infinite Edge and Reverse Feel for creative, evolving delay textures
- **Fine-Tuning:** Adjust mix and gain to balance the processed signal in the mix

---

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE.txt) for details.

---

## Contributions

Contributions are welcome! Fork the repository and submit pull requests with improvements or new features.
