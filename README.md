# Rubik's Cube Simulator & Solver

A 3D Rubik's Cube simulator with an integrated optimal solver built with C++17 and [raylib](https://www.raylib.com/).

![screenshot](https://img.shields.io/badge/platform-Linux-blue) ![language](https://img.shields.io/badge/language-C%2B%2B17-yellow) ![raylib](https://img.shields.io/badge/raylib-4.x/5.x-green)

## Features

- Fully interactive 3D Rubik's Cube with smooth face rotation animations
- Manual move input via on-screen buttons (all 18 WCA-standard moves)
- Random scramble generator (22 moves)
- Optimal two-phase solver (Kociemba-like algorithm) with solve times in microseconds
- Adjustable animation speed (0.5x, 1x, 2x, 3x)
- Orbital camera controlled by mouse drag
- On-screen HUD showing scramble, solution, solve time, and FPS

## Requirements

- C++17 compiler (gcc/clang)
- [raylib](https://www.raylib.com/) installed system-wide (headers in `/usr/local/include`, lib in `/usr/local/lib`)
- OpenGL, X11, pthreads

## Build & Run

```bash
make
./rubik "R U R' U'"
```

The command-line argument is a space-separated string of moves in standard WCA notation.

### GUI Controls

| Button     | Action                              |
|------------|-------------------------------------|
| U/R/F/D/L/B | Face turns (click for CW, cycle)   |
| Clear      | Clear scramble list                 |
| Erase      | Remove last move                    |
| Apply      | Execute scramble on 3D cube         |
| Solve      | Compute and animate solution        |
| Random     | Generate 22-move random scramble    |
| Reset      | Return cube to solved state         |
| Speed      | Cycle animation speed               |

## Project Structure

```
├── main.cpp           Entry point, GUI, 3D rendering
├── rubik.hpp          Main header
├── common.cpp         Move-to-string mapping
├── parser.cpp         Move parser and random scrambler
├── solver/
│   ├── Pieces.hpp     Enums for faces, corners, edges, moves
│   ├── CubieCube.hpp  Cube state representation
│   ├── CubieCube.cpp  Cube state operations
│   ├── Tables.hpp     Pruning table declarations
│   ├── Tables.cpp     Table precomputation
│   ├── Solver.hpp     Solver declaration
│   └── Solver.cpp     Two-phase IDA* implementation
├── raylib/            raylib headers and static library
├── Makefile           Build system
└── LICENSE            MIT License
```

## License

MIT License — see [LICENSE](LICENSE).

Copyright (c) 2026 Amehri Tarik
