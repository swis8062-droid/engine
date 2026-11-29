# DCE Development Roadmap
Checkboxes represent code implementation, not automatically verified builds. Device runtime checks are tracked separately.

## M0 — Build foundation
- [x] NativeActivity + EGL lifecycle shell
- [x] C++17/CMake project
- [x] Android CI pipeline
- [x] First Android APK build succeeded (initial foundation commit)

## M1 — Core runtime
- [x] World/entity container
- [x] ECS registry (transform, color, tag, physics)
- [x] Frame clock and delta clamp
- [x] Pointer input abstraction
- [x] Priority system scheduler
- [ ] Component query/filter
- [ ] Resource lifecycle and context-loss recovery
- [ ] Versioned scene serialization

## M2 — Rendering
- [x] GLES3 shader compile/link diagnostics
- [x] VAO/VBO/EBO indexed geometry demo
- [x] Colored 3D cube with normals
- [x] Perspective projection and matrix helpers
- [x] Camera orbit and pinch zoom input
- [x] CPU mesh generators: cube, plane, UV sphere, cylinder, cone
- [x] Basic CPU mesh validation
- [x] Material and light data definitions
- [x] Basic directional diffuse + ambient shader lighting
- [ ] General mesh upload/draw abstraction
- [ ] Texture loading and material binding
- [ ] Point-light shader integration
- [ ] Shadows
- [ ] Post-processing / glitch effects

## M3 — World simulation
- [x] Gravity and velocity integration
- [x] Basic axis-aligned collision resolution
- [ ] Collision queries and robust contact handling
- [x] Grid navigation/pathfinding (A*)
- [x] Agent runtime (personality, goals, utility actions)
- [x] Bounded character memory and relationship data
- [x] Mood states and keyed dialogue selection
- [x] AI Director event selection and cooldowns
- [x] Behavior-tree runtime (condition/action, sequence, selector, inverter, repeat)
- [x] Character manual takeover/pause and live editor API for personality, mood, goals and memory
- [ ] Behavior-tree editor and deeper simulation integration

## M4 — Editor and tools
- [ ] Debug overlay
- [ ] Scene editor / inspector
- [ ] Performance profiler
- [ ] Asset importer

## M5 — Game-ready systems
- [ ] Procedural scene generation
- [ ] Save/load/settings/localization
- [ ] Audio engine
- [ ] Multiplayer/network layer
- [ ] Sample gameplay scene

## Validation
Initial foundation APK build succeeded. New commits require fresh CI verification. A build passing does not substitute for testing on an Android device.
