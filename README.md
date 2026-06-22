# Flappy Bird

A simple `Flappy Bird`-style C++ game built with SFML.

## Project Structure

- `Assets/` - game resources:
  - `arial.ttf` - font used for text
  - `Bird.png` - bird sprite
  - `Pipes.png` - pipe texture
  - `flap.wav`, `hit.wav`, `score.wav` - sound effects
  - `bgmusic.ogg` - background music
- `Source_code/`
  - `Main.cpp` - main game loop, input handling, state management, scoring, and high score persistence
  - `Bird.h` - bird physics, movement, rotation, collision bounds, and rendering
  - `Pipe.h` - obstacle generation, movement, scoring, collision, and optional hard-mode oscillation
- `Results/` - (empty or user output folder)

## Features

- Menu with difficulty selection:
  - `1` = Easy
  - `2` = Medium
  - `3` = Hard
- Playable bird with gravity and flap control
- Pipe obstacles with increasing challenge
- Moving ground and score tracking
- High score saved to `highscore.txt`
- Pause, resume, and retry options
- Background music and sound effects

## Controls

- `Space` - flap/jump
- `P` or `Escape` - pause/resume
- `Space` (Game Over) - restart
- `M` (Game Over) - return to menu

## Dependencies

The project uses SFML for graphics and audio.

Install SFML for your environment before building.

## Build Instructions

### Using MinGW / g++ on Windows

1. Open a terminal in the project root.
2. Compile the game:

```powershell
cd "c:\Users\amrit\OneDrive\Desktop\MyWorks\My Projects\Flappy Bird"
g++ Source_code\Main.cpp -o FlappyBird -I"<SFML_include_path>" -L"<SFML_lib_path>" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

3. Copy the `Assets` folder into the same directory as the generated executable if it is not already there.
4. Run:

```powershell
.\FlappyBird.exe
```

### Using Visual Studio

1. Create a new Win32 Console or Desktop project.
2. Add `Main.cpp`, `Bird.h`, and `Pipe.h` from `Source_code/`.
3. Configure SFML include directories and library directories.
4. Link against:
   - `sfml-graphics.lib`
   - `sfml-window.lib`
   - `sfml-system.lib`
   - `sfml-audio.lib`
5. Place the `Assets` folder alongside the executable.

## Notes

- The game reads from and writes to `highscore.txt` in the current working directory.
- If assets fail to load, warnings are printed to console.
- The window size is fixed at 900×600.

## License

This project is provided as-is for learning and experimentation.
