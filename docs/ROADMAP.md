# 12-Month Game Engine Roadmap

## Phase 1: Fundamentals (Months 1-3)
- [x] Choose language (C++17 with Lua scripting)
- [x] Set up build system and project structure
- [x] Implement math library (Vec2/3/4, Mat4, Quaternion — 41 tests passing)
- [x] OpenGL rendering basics (GL loader, shaders, mesh, MVP pipeline)
- [x] Build a window with input handling (GLFW + OpenGL 4.1 context)

## Phase 2: 2D Prototype (Months 4-5)
- [ ] 2D sprite rendering
- [ ] Basic game loop with fixed timestep
- [ ] Simple 2D physics (AABB collision)
- [ ] Input mapping system
- [ ] Basic audio playback
- [ ] Build a simple 2D game (e.g., Breakout)

## Phase 3: 3D Rendering (Months 6-7)
- [ ] 3D mesh loading and rendering
- [ ] Camera system (perspective, orthographic)
- [ ] Basic lighting (Phong/Blinn-Phong)
- [ ] Texture mapping
- [ ] Simple scene graph

## Phase 4: Subsystem Integration (Months 8-10)
- [ ] 3D physics with collision detection (GJK, BVH)
- [ ] ECS implementation
- [ ] Animation system (skeletal)
- [ ] Audio system (3D positional)
- [ ] Asset pipeline (model/texture loading)
- [ ] Basic scripting integration (Lua or similar)

## Phase 5: Optimization & Quality (Months 11-12)
- [ ] Profiling tools integration
- [ ] Memory pooling and allocation optimization
- [ ] Frustum culling, LOD, draw call batching
- [ ] Unit test suite (math, physics, ECS)
- [ ] CI pipeline (GitHub Actions)

## Phase 6: Demo (Months 13-14)
- [ ] Integrated engine demo (small 3D game)
- [ ] Basic editor/tools (optional)
- [ ] Documentation
- [ ] Cross-platform build verification

## Milestone Projects
| Phase | Project |
|-------|---------|
| 2 | Breakout clone (2D) |
| 3 | 3D scene viewer with camera |
| 4 | Simple 3D platformer |
| 6 | Complete demo game |
