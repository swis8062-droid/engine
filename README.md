# Digital Circus Engine (DCE)

A mobile-first 3D engine project inspired by the surreal, colorful, glitchy stagecraft of *The Amazing Digital Circus*. This repository is the engine itself, not a game-content repository.

## Targets
- Android 8.0+ (API 26), ARM64 and ARMv7
- C++17 core, Android NativeActivity, OpenGL ES 3
- Gradle + CMake; reproducible GitHub Actions builds
- Runtime/editor architecture designed for simulation, AI actors, dialogue, relationships, procedural scenes, save/load, and networking

## Build
The Android APK is built in GitHub Actions by the **Android CI** workflow on pushes and manual dispatch. Locally, use Android Studio with the Android SDK, NDK, and CMake installed.

## Project status
The repository is being built in verified milestones. Current milestone: foundational runtime, Android shell, CI build pipeline, and testable core. This is not yet a finished production engine; later milestones add renderer features, physics, tools, simulation systems, and networking.

## Architecture
- `engine/core`: lifecycle, logging, math, runtime
- `engine/scene`: entities and world
- `engine/render`: GLES3 renderer
- `engine/platform/android`: NativeActivity bridge
- `app`: Android application wrapper
- `tests`: host-side core tests

See [ROADMAP.md](ROADMAP.md).
