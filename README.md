# Digital Circus Engine (DCE)

Mobile-first C++17 3D engine foundation for surreal, colorful, glitch-driven worlds and autonomous character simulations. Inspired by the stagecraft and atmosphere of *The Amazing Digital Circus*, but designed as a general engine.

## Platform / build
- Android 8+ (API 26), NativeActivity
- ARMv7 and ARM64
- OpenGL ES 3.0
- C++17, CMake, Gradle
- GitHub Actions: host core smoke tests + Android debug APK artifact

## Implemented foundation
- Android app/native lifecycle and EGL context creation
- GLES3 runtime shader compile/link diagnostics
- Indexed cube mesh with color attributes, depth test and perspective projection
- Vector operations, Mat4 perspective/look-at/translation/rotation/multiply
- World/entity basics and ECS registry (transform, color, tag)
- Frame clock with delta-time clamp
- Pointer input state abstraction
- Lightweight system scheduler
- CI workflow

## Build from GitHub Actions
Open Actions → Android CI → Run workflow or push to main. The workflow runs core smoke tests, builds assembleDebug, and uploads dce-debug-apk.

## Current state
This is an actively developed foundation, not a completed production engine. The first Android APK build is not yet confirmed. The next engineering tasks are resource lifecycle cleanup, camera controls, mesh/material abstractions, scene serialization, physics, AI, editor tools, audio, and networking.

## Layout
- app/src/main/cpp/core: math, logging, timing, input, systems
- app/src/main/cpp/scene: world and ECS
- app/src/main/cpp/render: shaders and GLES renderer
- app/src/main/cpp/tests: host-side smoke tests
- app/src/main: Android wrapper/manifest

See ROADMAP.md for planned milestones.
