# L19 — Optimization (Solution)

**Video Game Development (804237 DESVJ) · CITM UPC**

The completed version of `L19_Optimization`. Builds on `L18_Profiling_Solution`.

## The idea

> **The cheapest work is the work you do not do.**

L18 showed where the frame goes. This lecture removes work that nobody sees or
needs:

| Technique | Where | What it saves |
|---|---|---|
| **Culling tiles** | `Map` | Only the tiles inside the camera view are drawn |
| **Culling entities** | `Enemy` | An enemy outside the view is not updated or drawn |
| **Spreading work over time** | `Enemy` | A path is searched every 30 frames, not every frame |
| **Limiting a search** | `Pathfinding` | A* gives up after 300 expansions |

Measure before and after each change with Tracy.

## What each TODO does

| Marker | File | Answer |
|---|---|---|
| `L19: TODO 1` | `Map.cpp` `GetCameraPositionInTiles()` | The camera offset, divided by the scale and negated, converted with `WorldToMap()` and clamped to the map |
| `L19: TODO 2` | `Map.cpp` `GetCameraLimitsInTiles()` | The camera position plus its size in tiles, plus 2, clamped to the map size |
| `L19: TODO 3` | `Map.cpp` `PostUpdate()` | The loops go from the camera position up to, not including, the limits |
| `L19: TODO 4` | `Render.cpp` `IsOnScreenWorldRect()` | Overlap test between a rectangle and the camera view, both in world coordinates. The margins grow the view |
| `L19: TODO 5` | `Enemy.cpp` `Update()` and `Draw()` | Return early when the enemy is outside the view |
| `L19: TODO 6` | `Enemy.cpp` `PerformPathfinding()`, `Pathfinding.cpp` | A full A* search every `repathInterval` frames, with the squared heuristic and a limit of 300 expansions |

## Keys

| Key | What it does |
|---|---|
| **Up** / **Down** | in a level: move the camera, to see what is culled |
| **Left click** | on **Play**: start. On the map: move the enemy (L13) |
| **1** | in level 2: go to level 1 |
| **2** | in level 1: go to level 2 |
| **0** | in a level: back to the main menu |
| **F1** | physics debug draw |
| **L** | in level 1: leak 1 MB of memory |
| **F5** / **F6** | in a level: save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys |
| **Esc** | quit |

The automatic search resets the pathfinding every 30 frames, so the tiles you
expand with these keys are cleared within half a second.

## Build

Open `PlatformGame.sln`, select **x64**, build and run.

To profile: run the Tracy server (**0.11.1**), then run the game and press
*Connect*.

## Homework

- Compare the `Map::PostUpdate` zone before and after culling. Then make the map
  twice as wide in Tiled. Does it change?
- Give the enemy check a margin of `-100`. Which enemies freeze, and what stops?
- A frozen enemy still has a physics body. Disable it with `b2Body_Disable()` and
  enable it again with `b2Body_Enable()`. What changes?
- Try 100, 300 and 1000 as the A* limit. Compare the drawn tiles and the time.
- Try the three heuristics in the automatic search.
