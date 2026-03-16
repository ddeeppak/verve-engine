# Verve Game Engine

## Overview
Custom game engine built from scratch. Following a 12-month incremental learning plan.

## Architecture
- **Pattern:** Entity-Component-System (ECS) — composition over inheritance
- **Subsystems:** Rendering, Physics, Audio, Input, Scripting, Animation/AI, Networking, Scene Graph, Asset Pipeline, Memory/Concurrency Management, Tools/Editor
- **Platform Abstraction Layer** for cross-platform support

## Performance Targets
- 60 FPS (~16.7ms frame budget)
- Data-oriented design for cache efficiency
- Profile early and often

## Tech Stack
- **Core:** C++17
- **Scripting:** Lua (via sol2)
- **Build:** CMake 3.20+ with vcpkg
- **Platform:** SDL2
- **Graphics:** OpenGL 4.x (Vulkan later)
- **Editor GUI:** Dear ImGui
- **Testing:** Catch2
- **CI:** GitHub Actions
- **License:** MIT

## Build & Test
- Configure: `cmake -B build -G "MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic -DVCPKG_HOST_TRIPLET=x64-mingw-dynamic -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/mingw32-make.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe`
- Build: `cmake --build build -j$(nproc)`
- Run sandbox: `./build/bin/sandbox.exe`
- Run tests: `./build/bin/verve_tests.exe`
- Compiler: GCC 15.2.0 (MinGW-W64 UCRT)
- vcpkg triplet: x64-mingw-dynamic

## Conventions
- Keep subsystems decoupled — communicate via events/messages
- Use ECS for game objects, not deep inheritance hierarchies
- Profile before optimizing — no premature optimization
- Write tests for math libraries and core systems
