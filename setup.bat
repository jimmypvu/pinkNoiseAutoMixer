@echo off
echo Setting up Pink Noise Auto Mixer VST3 project...

REM Check if JUCE directory exists
if not exist "JUCE" (
    echo Cloning JUCE framework...
    git clone https://github.com/juce-framework/JUCE.git
    if errorlevel 1 (
        echo Failed to clone JUCE. Please check your git installation.
        pause
        exit /b 1
    )
) else (
    echo JUCE directory already exists.
)

REM Create build directory
if not exist "build" mkdir build

REM Configure CMake
echo Configuring CMake...
cmake -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo CMake configuration failed. Trying with default generator...
    cmake -B build
    if errorlevel 1 (
        echo CMake configuration failed. Please check your CMake installation.
        pause
        exit /b 1
    )
)

echo Setup complete! To build the plugin, run:
echo cmake --build build --config Release
echo.
echo The VST3 will be located in: build\PinkNoiseAutoMixer_artefacts\Release\VST3\
pause
