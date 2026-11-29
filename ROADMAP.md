# Roadmap
## Milestone 0: repository and Android shell
- [x] NativeActivity project skeleton
- [x] C++17 / CMake foundation
- [x] GLES3 context and basic draw
- [x] Android CI workflow
- [ ] CI APK validation

## Milestone 1: runtime foundations
- [x] World/entity basics
- [x] ECS registry with transform/color/tag
- [x] Frame clock with delta-time clamp
- [x] Pointer input abstraction
- [ ] Full component/system scheduler
- [ ] Lifecycle-safe resource recreation
- [ ] Versioned scene serialization

## Milestone 2: renderer
- [x] Runtime shader compilation and linking
- [x] VAO/VBO geometry
- [x] Animated color shader
- [ ] Mesh resource abstraction
- [ ] Camera matrices and 3D depth
- [ ] Materials/textures and lighting
- [ ] Post-process/glitch pipeline

## Milestone 3: simulation
- [ ] Physics/collision system
- [ ] Navigation and pathfinding
- [ ] Behavior trees and AI agents
- [ ] Dialogue, memory, relationship models
- [ ] AI Director

## Milestone 4: tools
- [ ] Debug UI
- [ ] Scene inspector
- [ ] Profiling overlay
- [ ] Asset import and pipeline

## Milestone 5: game-ready features
- [ ] Procedural environments
- [ ] Save/load and settings
- [ ] Audio engine
- [ ] Networking
- - [ ] Multiplayer session layer
