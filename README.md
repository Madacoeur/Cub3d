*This project has been created as part of the 42 curriculum by aamroun, rzimaeva.*

# cub3D

## Description

cub3D is a small 3D game engine inspired by *Wolfenstein 3D* (1992), the first
famous first-person shooter. It reads a 2D map from a `.cub` file and renders a
first-person view of the maze in real time, using **raycasting** and the
**MiniLibX** graphics library.

The goal of the project is to understand how a 3D view can be built from a flat
2D grid with simple maths:

- **Parsing**: the `.cub` file gives the four wall textures (`NO`, `SO`, `WE`,
  `EA`), the floor and ceiling colors (`F`, `C`) and the map. Every error
  (unknown key, duplicate key, wrong color, open map, wrong number of players,
  missing file...) prints `Error` followed by an explicit message, and the
  program exits cleanly.
- **Raycasting**: for every column of the window, one ray is cast from the
  player. The **DDA** algorithm walks through the grid cell by cell until it
  hits a wall. The perpendicular distance to the wall (no fish-eye effect)
  gives the height of the wall slice to draw.
- **Textures**: each wall side (north, south, east, west) has its own XPM
  texture, mapped column by column on the wall slice.
- **Movement**: the player moves and turns smoothly (frame-rate independent
  speed), with wall collision.

### Controls

| Key | Action |
|---|---|
| `W` / `S` | move forward / backward |
| `A` / `D` | strafe left / right |
| `←` / `→` | turn left / right |
| `ESC` or the window's red cross | quit the game |

### Map format

```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 100,150,255

1111111111
1000000001
1011000101
1000N00001
1111111111
```

- `NO`, `SO`, `WE`, `EA`: path to an `.xpm` texture; `F`, `C`: `R,G,B` color
  (0-255). These six elements can be in any order, separated by empty lines.
- The map comes **last**: `1` wall, `0` empty space, `N`/`S`/`E`/`W` the player
  start position and orientation (exactly one), spaces allowed outside the
  playable area.
- The map must be **closed** by walls.

## Instructions

### Requirements

Linux with X11, `cc`, `make`, and the X11 development headers
(`libx11-dev`, `libxext-dev`). The MiniLibX, the libft and get_next_line are
included in the repository and compiled by the Makefile.

### Compilation

```bash
make
```

Other rules: `make clean` (remove object files), `make fclean` (also remove the
executable), `make re` (rebuild everything), `make bonus`.

### Execution

```bash
./cub3D maps/valid/subject.cub
```

The program takes exactly one argument: a map file ending with `.cub`.
Ready-to-use maps are in `maps/valid/` (one per starting orientation:
`small.cub` for N, `dir_S.cub`, `dir_E.cub`, `dir_W.cub`).

### Tests

Run the program on every test map (`maps/invalid/` must print `Error`,
`maps/valid/` must open the game):

```bash
./maps/test_maps.sh
```

Memory check with Valgrind (quit with `ESC` or the red cross, not with
`Ctrl+C`, so that everything is freed):

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./cub3D maps/valid/subject.cub
```

Memory check on an error path:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./cub3D maps/invalid/open_left.cub
```

The expected result is `All heap blocks were freed -- no leaks are possible`.
A single `Syscall param writev(vector[0]) points to uninitialised byte(s)`
message may appear: it comes from the X11 library used by the MiniLibX when
the window is created, not from our code.

## Resources

[Lode's Computer Graphics Tutorial — Raycasting](https://lodev.org/cgtutor/raycasting.html):
  the reference for the DDA algorithm, the camera plane and textured walls.
[MiniLibX documentation (harm-smits)](https://harm-smits.github.io/42docs/libs/minilibx):
  images, hooks, events and the X11 key codes.
[42 MiniLibX repository (minilibx-linux)](https://github.com/42Paris/minilibx-linux)
  and its man pages (`man/man3/`).
[Wikipedia — Digital differential analyzer](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))
[Wikipedia — Flood fill](https://en.wikipedia.org/wiki/Flood_fill): used to
  check that the map is closed.
[XPM format specification](https://en.wikipedia.org/wiki/X_PixMap)

### Usage of AI

AI was used as a learning assistant:

to explain concepts we did not understand at first (raycasting, DDA,
  fish-eye correction, texture mapping, delta time, flood fill, the map's
  requirements);
to plan the graphics part and review the code,
to generate the test maps (`maps/`), the test script and to check some of the memory leaks
