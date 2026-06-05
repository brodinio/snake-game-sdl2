# Snake Game in SDL2

A classic Snake-style game written in C++ using the SDL2 library.

The player controls a snake, collects points, and tries to avoid colliding with its own body. The game includes score tracking, elapsed time, increasing speed, bonus red points, and a side information panel rendered with a bitmap font.

## Technologies

- C++
- SDL2
- Bitmap font rendering
- Basic game loop logic

## Features

- Player movement with arrow keys
- Snake body movement
- Collectible blue points
- Bonus red points with special effects
- Score system
- Timer
- Increasing game speed over time
- Collision detection
- Restart and quit controls
- Text rendering using a bitmap font

## Controls

- Arrow Up - move up
- Arrow Down - move down
- Arrow Left - move left
- Arrow Right - move right
- N - start a new game
- Q - quit the game

## Required files

The game requires the bitmap font file:

```txt
cs8x8.bmp
```

This file should be in the same folder as the executable.

## How to compile

On macOS or Linux, compile the project with:

```bash
g++ snake100.cpp -o snake100 -lSDL2
```

Or use the included Makefile:

```bash
make
```

## How to run

```bash
./snake100
```

or:

```bash
make run
```

## What I learned

During this project, I practiced creating a simple 2D game using SDL2. I learned how to create a game window, handle keyboard input, render shapes and text, use a bitmap font, implement a game loop, detect collisions, and manage basic game states such as score and time.

## Project status

Finished as a student programming project.