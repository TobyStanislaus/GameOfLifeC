# Conway's Game of Life

A C++ implementation of **Conway's Game of Life**, a cellular automaton in which simple rules governing individual cells produce complex emergent behaviour.

The simulation runs in the terminal on a fixed **20 × 20 grid** and progresses automatically through 100 generations.

## Features

* 20 × 20 cellular grid
* Conway's standard Game of Life rules
* Automatic generation progression
* Terminal-based visualisation
* Configurable simulation speed
* Boundary checking for cells at the edge of the grid
* Double-buffered grid updates to ensure each generation is calculated from the previous state

## How It Works

Each cell is either **alive** or **dead**. At every generation, the state of each cell is determined by the number of its eight neighbouring cells that are alive.

The standard rules are:

1. **Underpopulation** — a live cell with fewer than two neighbours dies.
2. **Survival** — a live cell with two or three neighbours survives.
3. **Overpopulation** — a live cell with more than three neighbours dies.
4. **Reproduction** — a dead cell with exactly three neighbours becomes alive.

These rules are applied simultaneously to every cell to produce the next generation.

## Implementation

The simulation is implemented in C++ using the standard library.

The grid is represented using a nested `std::array`:

```cpp
using Grid = std::array<std::array<char, GRID_SIZE>, GRID_SIZE>;
```

Two grids are maintained:

* `grid` — the current generation
* `newgrid` — the next generation

This prevents changes made to individual cells during a generation from affecting the calculation of neighbouring cells later in the same generation.

The main simulation consists of:

```text
Current Grid
     │
     ▼
Count Neighbours
     │
     ▼
Apply Game of Life Rules
     │
     ▼
Generate Next Grid
     │
     ▼
Display
     │
     ▼
Swap Grids
     │
     └──────► Repeat
```

## Configuration

Several simulation parameters can be changed at the top of `GameOfLife.cpp`:

```cpp
constexpr std::size_t GRID_SIZE = 20;
constexpr int GENERATIONS = 100;
constexpr int RATE_IN_MS = 1000;
```

These control the grid dimensions, number of generations and delay between generations respectively.

The starting configuration can also be changed by modifying the cells initialised as `ALIVE` in `main()`.

## Building and Running

### Requirements

* A C++ compiler supporting C++11 or later
* Standard C++ library

### Compile

Using `g++`:

```bash
g++ GameOfLife.cpp -o GameOfLife
```

### Run

On Windows:

```bash
GameOfLife.exe
```

On Linux/macOS:

```bash
./GameOfLife
```

## Example

The program displays each generation directly in the terminal:

```text
Generation: 0

          0 0
        0 0
          0
          
Generation: 1
...
```

The screen is cleared between generations to create a simple animation.

## Project Structure

```text
GameOfLifeC/
├── GameOfLife.cpp
├── LICENSE
└── README.md
```

## What I Learned

This project was built as an introduction to implementing a simulation in C++. It provided practice with:

* `std::array` and nested data structures
* Functions and modular program design
* References and `const` correctness
* Iterating over multi-dimensional data
* Boundary checking
* Double buffering
* Implementing mathematical rules algorithmically
* Using `std::chrono` and `std::thread` to control simulation timing
* Debugging and testing a state-based simulation

## Future Improvements

Possible extensions include:

* Allowing users to create starting patterns interactively
* Resizable grids
* Adjustable simulation speed during execution
* Predefined patterns such as gliders and oscillators
* Pause and resume functionality
* Improved terminal rendering
* Loading and saving patterns
* A graphical interface using a library such as SFML

## License

This project is licensed under the Apache License 2.0. See [`LICENSE`](LICENSE) for details.
