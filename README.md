# ScreenClick - OpenCV Screen Capture Application

An OpenCV-based C++ application that captures the screen and performs color detection with automatic clicking functionality.

## Features

- Real-time screen capture using Windows API
- HSV color detection in specified regions
- Automatic mouse click when target color is detected
- Multiple display windows for visualization
- 30ms refresh rate for smooth operation

## Requirements

- OpenCV 4.12.0 or later
- CMake 3.5 or later
- Windows OS (uses Windows API for screen capture)
- Visual Studio or compatible C++ compiler

## Build Instructions

1. Clone the repository
2. Create a build directory: `mkdir build && cd build`
3. Configure with CMake: `cmake ..`
4. Build the project: `cmake --build . --config Debug`

## Usage

Run the executable from the build directory:
```bash
cd build/Debug
./ScreenClick.exe
```

The application will:
- Capture the screen in real-time
- Display multiple windows showing the captured screen, cropped region, and color mask
- Automatically click when the target color is detected in the specified region
- Output status messages to the console

## Files

- `main.cpp` - Main application source code
- `CMakeLists.txt` - CMake configuration file
- `.gitignore` - Git ignore file for build artifacts

## Color Detection

The application looks for a specific HSV color (75, 219, 106) in a 100x100 pixel region starting at coordinates (250, 250). When this color is detected, it automatically performs a left mouse click.
