# C++ Object-Oriented Starship Shooter

A terminal-based 2D arcade shooter built in C++ using core object-oriented design (OOD) principles, dynamic heap memory management, and custom data structures.

## Overview
Originally transitioned from a procedural C implementation, this project refactors the game into a modular C++ architecture with decoupled state management, real-time input handling, enemy wave spawning, multi-frame explosion animations, and a snake-like boss entity that spawns every 20 points.

## Key Features & OOD Concepts
- **Encapsulation & Decoupled Architecture:** `GameMechs` manages the 2D game board, score, input buffer, and game-over state, while active entities (`Player`, `Enemy`, `Bullet`, `Explosion`, `Boss`) interact through shared pointer references (aggregation/association) without owning the board.
- **Composition ("Has-A"):** Game entities own heap-allocated `objPos` coordinate/symbol objects, and `Boss` owns a custom `objPosArrayList` to track its 30+ body segments.
- **Inheritance & Runtime Polymorphism ("Is-A"):** `Boss` publicly inherits from `Enemy` and overrides virtual methods (`move()`, `draw()`, `shotDestroyed()`, and `~Enemy()`) to support snake-like movement and head-only collision detection.
- **Custom Dynamic Data Structure:** Implemented `objPosArrayList` (200-element capacity) supporting head/tail insertion and removal with bounds and capacity exception handling.
- **Memory Management (Rule of Four/Six & RAII):** Implemented deep-copy constructors, copy assignment operators, and destructors across heap-allocated objects (`objPos`, 2D game board, and entity pointer arrays) to prevent shallow-copy crashes, dangling pointers, and memory leaks.
- **Visual Feedback:** Includes a 3-frame `Explosion` animation class triggered upon enemy destruction.

## Controls
| Key | Action |
| :--- | :--- |
| `A` / `D` | Move starship left / right |
| `Space` / `W` | Fire laser |
| `ESC` | Exit game |

## Project Structure
- `Project.cpp` — Main game loop (`Initialize`, `GetInput`, `RunLogic`, `DrawScreen`, `LoopDelay`, `CleanUp`)
- `GameMechs.hpp` / `.cpp` — Board state, scoring, input buffer, and game-over flags
- `objPos.hpp` / `.cpp` — Coordinate and ASCII symbol wrapper with deep-copy semantics
- `objPosArrayList.hpp` / `.cpp` — Dynamic array-based list for multi-segment entities
- `Player.hpp` / `.cpp` — Player ship movement, shooting, and collision handling
- `Enemy.hpp` / `.cpp` — Base enemy class with virtual methods for polymorphic extension
- `Boss.hpp` / `.cpp` — Polymorphic snake-like boss subclass inheriting from `Enemy`
- `Bullet.hpp` / `.cpp` — Projectile movement and enemy hit detection
- `Explosion.hpp` / `.cpp` — Multi-frame destruction animation handler

## Build & Run
Compile using the provided `Makefile` (or `g++`):

```bash
make
./Project
