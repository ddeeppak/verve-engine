# Engine Architecture

## High-Level Overview

```
┌─────────────────────────────────────────────┐
│              Tools / Editor                  │
├─────────────────────────────────────────────┤
│              Engine Core                     │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐    │
│  │Rendering │ │ Physics  │ │  Audio   │    │
│  └──────────┘ └──────────┘ └──────────┘    │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐    │
│  │  Input   │ │Scripting │ │ AI/Anim  │    │
│  └──────────┘ └──────────┘ └──────────┘    │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐    │
│  │Networking│ │Scene Graph│ │  Assets  │    │
│  └──────────┘ └──────────┘ └──────────┘    │
│  ┌──────────┐ ┌──────────┐                  │
│  │ Memory   │ │Concurrency│                 │
│  └──────────┘ └──────────┘                  │
├─────────────────────────────────────────────┤
│         Platform Abstraction Layer           │
├─────────────────────────────────────────────┤
│            OS / Hardware                     │
└─────────────────────────────────────────────┘
```

## Entity-Component-System (ECS)

- **Entity:** Just an ID (integer)
- **Component:** Pure data structs (Position, Velocity, Mesh, Collider, etc.)
- **System:** Logic that operates on entities with required components

Benefits: cache-friendly data layout, easy composition, no deep inheritance.

## Engine Loop (per frame)

1. Poll input events
2. Update scripting/logic
3. Run AI/behavior trees
4. Step physics simulation
5. Update animations
6. Sync scene graph
7. Render frame
8. Play audio
9. Network sync (if multiplayer)

## Key Design Patterns

| Pattern | Usage |
|---------|-------|
| ECS | Game object management |
| Service Locator | Access global subsystems |
| Observer/Event | Decoupled messaging between systems |
| Factory | Asset and entity creation |
| Command | Undoable editor actions |
| Object Pool | Memory-efficient entity allocation |

## Spatial Data Structures

- **Quadtree** (2D) / **Octree** (3D) — spatial partitioning
- **BVH** — bounding volume hierarchy for collision broadphase
- **BSP Tree** — binary space partitioning for visibility

## Performance Budget

| Target FPS | Frame Budget |
|------------|-------------|
| 30 FPS | 33.3 ms |
| 60 FPS | 16.7 ms |
| 120 FPS | 8.3 ms |
