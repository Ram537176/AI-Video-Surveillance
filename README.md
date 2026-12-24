# AI Video Surveillance System (C++)

A B.Tech-level computer-vision project built with **C++ and OpenCV**. It reads a webcam, video file, or compatible IP-camera stream, detects pedestrians using OpenCV's built-in HOG + SVM detector, detects general scene motion using MOG2 background subtraction, displays results, and writes timestamped alerts to a log.

> Note: This is a prototype. Motion detection indicates visual movement; it does not prove that an activity is suspicious. Human detection can miss people or produce false detections. Use cameras only where you have permission and follow applicable privacy laws.

## Features
- Webcam / video file / compatible IP-camera stream input
- Human/pedestrian detection (HOG + SVM)
- Motion detection (MOG2 background subtraction)
- Bounding boxes and live status display
- Cooldown-based console alerts
- Timestamped event log at `logs/events.log`
- Optional processed video recording

## Technology
- C++17
- OpenCV
- CMake

## Project structure
```text
AI-Video-Surveillance-CPP/
├── main.cpp
├── CMakeLists.txt
├── README.md
├── .gitignore
├── logs/
└── recordings/
```

## Requirements
- C++17 compiler (Visual Studio 2019/2022 on Windows, or GCC/Clang)
- OpenCV 4.x development libraries
- CMake 3.16+

## Build (CMake)
Run these commands from the project folder after installing OpenCV and making it available to CMake:

```bash
cmake -S . -B build
cmake --build build --config Release
```

On Windows, the executable is commonly created at:
`build/Release/AI-Video-Surveillance.exe`

## Run
Default webcam:
```bash
AI-Video-Surveillance.exe 0
```

Video file:
```bash
AI-Video-Surveillance.exe "sample-video.mp4"
```

IP camera:
```bash
AI-Video-Surveillance.exe "YOUR_AUTHORIZED_CAMERA_STREAM_URL"
```

Press **Q** or **Esc** to close the windows.

## Enable video recording
In `main.cpp`, change:
```cpp
bool saveVideo = false;
```
to:
```cpp
bool saveVideo = true;
```
The processed video is written to `recordings/surveillance_output.avi`.

## Event logs
Alerts are appended to `logs/events.log`. The program creates the log file when an event is detected.

## Limitations
- HOG pedestrian detection is a classical computer-vision detector, not a modern deep neural network.
- Detection quality depends on lighting, camera angle, distance, and occlusion.
- Motion detection can react to shadows, lighting changes, and moving objects.
- This prototype does not identify individuals or classify criminal/suspicious intent.

## Author
Ram Pathak

B.Tech Computer Science Engineering
