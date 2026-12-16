# L18 — Profiling (Solution)

**Video Game Development (804237 DESVJ) · CITM UPC**

The completed version of `L18_Profiling`. Builds on `L17_SceneManager_Solution`.
The game is instrumented with Tracy: run the Tracy server and press *Connect* to
see where each frame goes. **L** still leaks memory on purpose.

## The idea

> **Do not guess what is slow. Measure it.**

A profiler answers one question: *which part of my frame costs the most?* We use
two tools, and they answer different questions:

| Tool | What it shows | Use it for |
|---|---|---|
| **Tracy** | What your code does **over time**: how long each function takes, frame by frame, and the memory allocations you report to it | Slow frames, expensive functions, allocations |
| **RenderDoc** | What the **GPU holds in one captured frame**: textures, draw calls, buffers | Texture leaks, what is really drawn |

A texture that is never unloaded is not a time problem, so Tracy will not show it.
That is a RenderDoc question.

## Tracy in this branch

- `vcpkg.json` lists `tracy`, pinned in `overrides` to 0.11.1.
- Debug and Release x64 define `TRACY_ENABLE` and `TRACY_IMPORTS` (vcpkg builds
  Tracy as a DLL) and add `/Zc:preprocessor`.
- `src/TracyMemory.cpp` is part of the project.

### The Tracy version

The override makes vcpkg install **Tracy 0.11.1**. The Tracy **server**
(the profiler window) must be exactly the same version: **0.11.1**. A server of
another version cannot read what the game sends, so download the 0.11.1 release
from the Tracy repository, not the latest.

## What each TODO does

| Marker | File | Answer |
|---|---|---|
| `L18: TODO 1` | `Engine.cpp` `Update()` | `ZoneScoped` at the start of the main loop |
| `L18: TODO 2` | `Engine.cpp` | `ZoneScoped` in `PrepareUpdate()`, `FinishUpdate()`, `PreUpdate()`, `DoUpdate()` and `PostUpdate()` |
| `L18: TODO 3` | `Map.cpp` `PostUpdate()` | `ZoneScoped` |
| `L18: TODO 4` | `EntityManager.cpp`, `Player.cpp`, `Enemy.cpp`, `Item.cpp`, `Pathfinding.cpp` | `ZoneScoped` in the entity update and draw, the player, the item, the enemy and its pathfinding, `PropagateAStar()` and `DrawPath()` |
| `L18: TODO 5` | `PlatformGame.vcxproj` | `TracyMemory.cpp` added to the project |

`src/TracyMemory.cpp` replaces the global `operator new` / `operator delete`, so
every allocation is reported to Tracy with a call stack 12 levels deep.

## Keys

| Key | What it does |
|---|---|
| **Left click** | on **Play**: start. On the map: move the enemy (L13) |
| **1** | in level 2: go to level 1 |
| **2** | in level 1: go to level 2 |
| **0** | in a level: back to the main menu |
| **F1** | physics debug draw |
| **L** | in level 1: leak 1 MB of memory |
| **F5** / **F6** | in a level: save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

## Build

Open `PlatformGame.sln`, select **x64**, build and run. The first build takes a
few minutes: vcpkg compiles Tracy.

To profile: run the Tracy server (0.11.1), then run the game and press *Connect*.

## Homework

- Profile a frame in the main menu and in level 1. Which function grows?
- Press **J**, **K** and **B** on the same map. Which search costs more per frame?
- Make the map twice as wide in Tiled. Which zone grows, and by how much?
- Use the allocations view: which part of the game allocates every frame?
- Press **L** a few times in level 1. Find the leak in Tracy: which line made it?

## Reference

- Tracy Profiler — <https://github.com/wolfpld/tracy>
- RenderDoc — <https://renderdoc.org>
