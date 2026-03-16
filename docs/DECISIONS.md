# Technical Decisions

## Language: C++17
- Industry standard for engine ecosystems
- Largest library ecosystem (SDL2, OpenGL, Vulkan, Bullet, ImGui)
- All major reference engines (Godot, O3DE, Unreal) use C++
- Modern C++17 features: structured bindings, std::optional, std::variant, if-constexpr

## Scripting: Lua
- Lightweight, fast, trivial to embed
- Battle-tested in game engines (WoW, Roblox, CryEngine)
- Binding via sol2 or LuaBridge

## Build System: CMake 3.20+
- Cross-platform standard
- Package management via vcpkg

## Platform Layer: SDL2
- Handles windowing, input, audio, gamepad
- Cross-platform (Windows, Linux, macOS, mobile)

## Graphics API: OpenGL 4.x (initially)
- Easier to learn, good cross-platform support
- Plan to add Vulkan backend later via abstraction layer

## Editor GUI: Dear ImGui
- Immediate-mode GUI, perfect for engine tools
- Trivial integration with OpenGL + SDL2

## Physics: Custom → Bullet
- Build custom physics for learning (AABB, GJK)
- Option to swap in Bullet later as a backend

## Testing: Catch2
- Header-only, modern C++, expressive assertions

## CI: GitHub Actions
- Automated builds and tests on every push

## License: MIT
- Maximum flexibility, no restrictions on derivative works
