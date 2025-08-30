# Pink Noise Auto Mixer VST3

A VST3 audio plugin that automatically balances mix levels using pink noise as a reference curve.

## What is Pink Noise Mixing?

Pink noise mixing is a technique where you use pink noise as a reference level to balance your mix. Each element in your mix should sit just above the pink noise floor, creating a natural frequency balance since pink noise has equal energy per octave (similar to how we perceive sound).

## Features

### Essential Controls
- **Reference Pink Noise Level**: Choose from standard mixing levels (-18dB, -12dB, -6dB) for different mixing standards
- **Frequency Range**: Focus analysis range (20Hz-20kHz, 100Hz-10kHz, etc.) to target specific frequency content
- **Attack/Release Times**: Control how quickly the plugin responds to level changes
- **Bypass**: A/B comparison switch for instant before/after comparison
- **Intensity Control**: Blend between original levels (0%) and full pink noise curve matching (100%)
- **Mix Volume**: Set the target level for your entire mix

### Advanced Features
- **Frequency Weighting**: Emphasize certain frequency ranges (vocal range boost, etc.)
- **Spectrum Display**: Visual feedback showing pink noise reference vs current mix
- **Individual Channel Enable/Disable**: Exclude certain tracks from processing
- **Individual Track Volumes**: Set specific volume levels for each track/bus (-60dB to +12dB)

### Format Support
- VST3, AU, and Standalone formats
- Real-time pink noise generation and level analysis

## Controls

### Essential Controls

#### Reference Pink Noise Level
- **-18dB**: Conservative mixing standard, plenty of headroom
- **-12dB**: Balanced approach for most genres
- **-6dB**: Hot mixing level for competitive loudness

#### Frequency Range
- **20Hz-20kHz**: Full spectrum analysis
- **100Hz-10kHz**: Focus on most critical mixing range
- **Custom**: Set specific low/high frequency bounds

#### Attack/Release Times
- **Attack**: How quickly levels increase (1ms - 1000ms)
- **Release**: How quickly levels decrease (10ms - 5000ms)
- **Presets**: Fast, Medium, Slow response settings

#### Intensity (0% - 100%)
- **0%**: Preserves all original track volumes
- **100%**: Each track peaks just above the pink noise reference level
- **50%**: Balanced blend between original and pink noise levels

#### Bypass
- Toggle between processed and unprocessed signal for comparison

## Building

### Prerequisites
- CMake 3.15+
- C++17 compatible compiler (Visual Studio 2019+, GCC 7+, Clang 6+)
- Git

### Setup
1. Clone JUCE framework:
```bash
git clone https://github.com/juce-framework/JUCE.git
```

2. Configure with CMake:
```bash
cmake -B build
```

3. Build:
```bash
cmake --build build --config Release
```

### Output Locations
- **VST3**: `build/PinkNoiseAutoMixer_artefacts/Release/VST3/`
- **Standalone**: `build/PinkNoiseAutoMixer_artefacts/Release/Standalone/`

## Installation

Copy the `.vst3` file to your DAW's plugin directory:
- **Windows**: `C:\Program Files\Common Files\VST3\`
- **macOS**: `~/Library/Audio/Plug-Ins/VST3/`

## Usage

1. Load the plugin on your mix bus or master channel
2. Adjust **Intensity** to control how much pink noise balancing is applied
3. Set **Mix Volume Peak** to your desired output level
4. The plugin will automatically adjust individual channel levels to match the pink noise curve

## Technical Details

- Uses Paul Kellet's pink noise generation algorithm
- RMS-based level analysis with 100ms time constant
- Real-time processing with minimal latency
- Cross-platform compatibility (Windows, macOS, Linux)

## License

This project is open source. See LICENSE file for details.
