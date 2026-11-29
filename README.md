# Digital Circus Engine (DCE)

Mobile-first C++17 3D engine foundation for surreal, colorful, glitch-driven worlds and autonomous character simulations. Inspired by *The Amazing Digital Circus*, while remaining a general-purpose engine.

## Platform / build
- Android NativeActivity, Android 8+ (API 26)
- ARMv7 and ARM64
- OpenGL ES 3.0
- C++17, CMake, Gradle
- GitHub Actions: host smoke tests + Android debug APK artifact

## Implemented code
- NativeActivity/EGL lifecycle and GLES3 shader compile/link diagnostics
- Indexed cube renderer with vertex colors, normals, directional diffuse and ambient lighting
- Camera orbit and pinch-zoom gestures
- Math vectors and Mat4 perspective, look-at, translation, scale, axis rotations and multiplication
- ECS registry, transform/color/tag/physics components
- Hierarchical scene graph with parent-child relationships, cycle protection and recursive deletion
- CPU mesh data and procedural cube, plane, UV-sphere, cylinder and cone generators
- Mesh validation for triangle indices and finite position/normal values
- Material/light data structures with value normalization
- Frame clock, pointer input abstraction, system scheduler
- Basic gravity, integration and axis-aligned collision resolution
- AI suite: personality traits, utility action selection, goals, bounded event memory, relationship values, mood state, keyed dialogue and event director
- Behavior trees: condition/action nodes, sequence, selector, inverter and bounded repeat
- Character controller: AI/manual takeover, pause, manual velocity/action override, editable name/personality/mood/goals and memory reset
- Grid navigation: A* pathfinding over configurable walkable/blocked cells
- Host smoke tests covering core math, ECS, graph, meshes, materials, lights, physics, behavior trees and pathfinding

## Build
Open GitHub Actions -> Android CI. The pipeline runs host smoke tests, builds assembleDebug, and uploads dce-debug-apk.

## Status
DCE is an actively developed engine foundation, not yet a complete production engine. The current renderer uses a demo cube; mesh/material/light data are not yet fully integrated into a general draw pipeline. Device runtime, lifecycle robustness, scene serialization, asset loading, advanced physics, AI, editor, audio and networking remain future work.

## Layout
- app/src/main/cpp/core: math, logging, timing, input, systems
- app/src/main/cpp/scene: world, ECS and scene graph
- app/src/main/cpp/render: shaders, renderer, mesh and material data
- app/src/main/cpp/physics: lightweight physics
- app/src/main/cpp/tests: host smoke tests
- app/src/main: Android wrapper / manifest

See ROADMAP.md.
