# Snake Game (C + SDL2)

A simple Snake game built in C using the SDL2 library while learning the fundamentals of game programming.

![Gameplay](screenshot.png)

---

## Features

- Snake movement using arrow keys
- Random food spawning
- Snake grows after eating food
- Collision detection with walls
- Self-collision detection
- Automatic game reset after collision
- Fixed update game loop

---

## Technologies Used

- C
- SDL2
- GCC (MSYS2 MinGW)
- Visual Studio Code

---

## Project Structure

```
snake-game-sdl2/
│
├── snake.c
├── screenshot.png
├── README.md
└── .vscode/
    ├── tasks.json
    ├── launch.json
    └── c_cpp_properties.json
```

---

## Running the Project

### Requirements

- MSYS2 MinGW (UCRT64)
- SDL2 libraries
- Visual Studio Code

Open the project folder in Visual Studio Code and use the provided **Build SDL2 Game** build task to compile and run the project.

---

## Controls

| Key | Action |
|------|--------|
| ↑ | Move Up |
| ↓ | Move Down |
| ← | Move Left |
| → | Move Right |
| Esc | Exit Game |

---

## What I Learned

While building this project I learned about:

- Creating windows and renderers using SDL2
- Handling keyboard input
- Designing a basic game loop
- Collision detection
- Random food generation
- Working with structs and arrays in C
- Organizing code into functions

---

## Future Improvements

- Display score
- Pause menu
- Game Over screen
- Better graphics
- Sound effects
- Difficulty levels

---