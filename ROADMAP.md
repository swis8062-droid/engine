# DCE Development Roadmap
Status is tracked honestly; checkboxes mean implemented in code, not merely planned.

## M0 — Build foundation
- [x] NativeActivity + EGL lifecycle shell
- [x] C++17/CMake project
- [x] Android CI pipeline
- [ ] First APK build verified

## M1 — Core runtime
- [x] World/entity container
- [x] ECS registry (transform, color, tag data)
- [x] Frame clock and delta clamp
- [x] Pointer input abstraction
- [x] System scheduler base
- [ ] Component query/filter
- [x] Priority-ordered system scheduling (lower priority runs first; stable order tested)
- [ ] Safe resource lifecycle on pause/resume
- [ ] Versioned scene serialization

## M2 — Rendering
- [x] GLES3 shader compilation and linking
- [x] VAO/VBO/EBO and indexed geometry
- [x] Colored 3D cube
- [x] Perspective projection and matrix helpers
- [ ] Camera controller
- [ ] Mesh/resource abstraction
- [ ] Texture/material system
- [ ] Lighting and shadow options
- [ ] Post-processing / glitch effects

## M3 — World simulation
- [x] Basic gravity, velocity integration, and AABB collision resolution (axis-aligned only; tested)
- [ ] Physics and collision queries (raycasts, more robust contact handling)
- [ ] Navigation/pathfinding
- [ ] Behavior trees and agent runtime
- [ ] Dialogue and character memory
- [ ] Relationship simulation
- [ ] AI Director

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
- [ ] Sample scene/gameplay

## Validation policy
A feature is marked done only after implementation exists and appropriate tests/build checks pass. APK and device-runtime validation are tracked separately.
