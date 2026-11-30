# CHIP-8 Emulator

A CHIP-8 interpreter written in C++20, with SDL2 for graphics and input. It runs the classic CHIP-8 games such as Pong, Tetris, Breakout and Space Invaders.

![IBM logo test ROM running in the emulator](docs/ibm-logo.png)

<!-- Add a GIF of Tetris or Brix here, e.g. docs/tetris.gif -->

## What is CHIP-8?

CHIP-8 is a simple interpreted programming language from the 1970s, created to make writing games easier on early microcomputers like the COSMAC VIP. It defines a small virtual machine: 4 KB of memory, 16 registers, a 64×32 monochrome display, a 16-key keypad and 35 instructions. Because it is so small, writing a CHIP-8 interpreter is a common first step into emulator development.

## Features

- All standard CHIP-8 instructions (fetch, decode and execute via a `switch`-based decoder)
- 64×32 display rendered with SDL2, scalable window size
- Sprite drawing with XOR and collision detection
- Built-in hexadecimal font (0–F)
- 16-key keypad mapped to the keyboard
- Delay and sound timers running at 60 Hz, independent of CPU speed
- Adjustable CPU speed (instructions per frame)

## Building

### Requirements

- A C++20 compiler (clang++ or g++)
- SDL2

### macOS

```bash
brew install sdl2-compat
make
```

Or without the Makefile:

```bash
clang++ -std=c++20 src/*.cpp -o chip8 -I/opt/homebrew/include/SDL2 -D_THREAD_SAFE -L/opt/homebrew/lib -lSDL2
```

### Linux (Ubuntu / WSL)

```bash
sudo apt install libsdl2-dev
g++ -std=c++20 src/*.cpp -o chip8 $(sdl2-config --cflags --libs)
```

## Usage

```bash
./chip8 <Scale> <CyclesPerFrame> <ROM>
```

| Argument | Meaning | Example |
|---|---|---|
| `Scale` | Size of each CHIP-8 pixel on screen | `10` → 640×320 window |
| `CyclesPerFrame` | Instructions executed per frame (60 frames/s) | `10` → 600 instructions/s |
| `ROM` | Path to a CHIP-8 program | `roms/PONG` |

Example:

```bash
./chip8 10 10 roms/TETRIS
```

ROMs are not included in this repository. Public-domain games and test ROMs can be found online, for example in the [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite).

## Controls

The original 16-key hexadecimal keypad is mapped to the left side of the keyboard:

```
CHIP-8 keypad      Keyboard
 1 2 3 C           1 2 3 4
 4 5 6 D           Q W E R
 7 8 9 E           A S D F
 A 0 B F           Z X C V
```

Press `Esc` to quit. Each game uses its own keys; for Tetris, `Q` rotates, `W` and `E` move, and `1` drops.

## Project structure

```
src/
  chip8.hpp     The Chip8 class: machine state and instruction declarations
  chip8.cpp     ROM loading, font, all instructions, fetch-decode-execute
  platform.hpp  SDL2 window, rendering and keyboard input
  main.cpp      Command-line arguments and the main loop
```

The emulator core (`Chip8`) has no dependency on SDL. Everything platform-specific lives in `Platform`, so the frontend could be replaced without touching the CPU code.

## How it works

Each frame (60 per second), the main loop:

1. Reads keyboard input into the keypad.
2. Runs a number of CPU cycles. Each cycle **fetches** the 2-byte opcode at the program counter, **decodes** it by its hex digits, and **executes** the matching instruction.
3. Decrements the delay and sound timers once.
4. Draws the 64×32 video buffer to the window.

Memory layout:

| Address | Contents |
|---|---|
| `0x000–0x1FF` | Reserved (originally the interpreter); the font is stored at `0x050` |
| `0x200–0xFFF` | Program (ROM) and working memory |

## Known limitations and next steps

- [ ] Clip sprites at the screen edges in `Dxyn` instead of writing past the buffer
- [ ] Run the full [Timendus test suite](https://github.com/Timendus/chip8-test-suite) and document the results
- [ ] Configurable quirks (shift, load/store and jump behavior differ between interpreters)
- [ ] Sound (a beep while the sound timer is above 0)
- [ ] CMake build for easier cross-platform builds

## What I learned

- How a CPU works: registers, program counter, stack, and the fetch-decode-execute cycle
- Reading and decoding machine code with bit masks and shifts
- How sprites and a framebuffer turn bytes into pixels
- Timing: separating CPU speed from 60 Hz timers
- Structuring a C++ project with headers, source files and a platform layer
- Using SDL2 for windowing, rendering and input

## References

- [Austin Morlan – Building a CHIP-8 Emulator (C++)](https://austinmorlan.com/posts/chip8_emulator/), the guide this project follows
- [Cowgod's Chip-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Tobias V. Langhoff – Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)
