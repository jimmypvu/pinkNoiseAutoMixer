# Pink Noise Auto Mixer VST3

A VST3 audio plugin that automatically balances mix levels using pink noise as a reference curve.

## What is Pink Noise Mixing?

Pink noise mixing is a technique where you use pink noise as a reference level to balance your mix. Each element in your mix should sit just above the pink noise floor, creating a natural frequency balance since pink noise has equal energy per octave (similar to how we perceive sound).

## Features

- **Intensity Control**: Blend between original levels (0%) and full pink noise curve matching (100%)
- **Mix Volume Peak**: Set the target peak level for your entire mix
- Real-time pink noise generation and level analysis
- VST3, AU, and Standalone formats

## Controls

### Intensity (0% - 100%)
- **0%**: Preserves all original track volumes
- **100%**: Each track peaks just above the pink noise reference level
- **50%**: Balanced blend between original and pink noise levels

### Mix Volume Peak (-60dB to 0dB)
- Sets the target peak level for the entire mix after pink noise balancing
- Default: -12dB (safe headroom for mastering)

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
