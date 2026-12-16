# Snake

C11 project using raylib 6.2. The 704 × 704 window displays a 22 × 22 grid of 32-pixel tiles.
Press Esc or close the window to exit.

## Controls

| Key                | Action                       |
| ------------------ | ---------------------------- |
| WASD / Arrow keys  | Move                         |
| Enter / Space      | Start                        |
| P                  | Pause / resume               |
| R                  | Restart after game over      |
| M                  | Mute / unmute sound          |
| Esc                | Quit                         |

Background music (`assets/music.mp3`) loops while the game runs. It needs a
working audio output (on WSL2, the PulseAudio server provided by WSLg). If no
audio device is available, the game runs without sound.

## Build and run

On x86-64 Linux, use a C compiler, GNU Make, curl, sha256sum and tar.
Running the program requires the X11 runtime library (libX11.so.6)
and an X11 or XWayland display with OpenGL support.

```sh
make run
```

The first build downloads the official raylib archive from GitHub, verifies
its SHA-256 checksum and extracts it under `build/`. No system installation
of raylib is required.

Use `make` to build without launching. Use `make clean` to remove the
executable and downloaded library.
