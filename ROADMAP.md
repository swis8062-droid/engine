# Roadmap

## Milestone 0 — Repository foundation
- [x] Android project / native C++17 layout
- [x] Android NativeActivity entry point and GLES3 context
- [x] GitHub Actions Android build workflow
- [x] Core math, logging, world/entity basics
- [ ] Confirm CI builds APK and archive artifact

## Milestone 1 — Runtime foundations
- [ ] Lifecycle and frame timing
- [ ] Input abstraction (touch + keyboard/gamepad)
- [ ] ECS components and systems
- [ ] Scene serialization and versioned save format

## Milestone 2 — Renderer
- [ ] GLES3 shader/program management
- [ ] Mesh buffers, materials, texture loading
- [ ] Camera, depth, lighting, sky
- [ ] Post-process: color grading, distortion, glitch effects
- [ ] Resource cache and asset pipeline

## Milestone 3 — Simulation
- [ ] Physics abstraction and collision queries
- [ ] Navigation / pathfinding
- [ ] Character state and behavior trees
- [ ] Dialogue, memory, relationships
- [ ] AI director and event scheduling

## Milestone 4 — Tools
- [ ] Runtime debug UI
- [ ] Scene inspector/editor
- [ ] Profiling and diagnostics
- [ ] Content import pipeline

## Milestone 5 — World/game systems
- [ ] Procedural generation
- [ ] Save/load, settings, localization
- [ ] Audio
- [ ] Multiplayer architecture and transport implementation

## Quality gates
Every milestone should include tests, build checks, and documentation. No milestone is marked complete until CI validates it.
