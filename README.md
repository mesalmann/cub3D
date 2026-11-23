*This project has been created as part of the 42 curriculum by mesalman, hdere.*

# cub3D

## Description

cub3D is a small raycasting engine written in C with the MiniLibX graphics
library. It reads a scene description file (`.cub`) and renders a
first-person view from inside a maze, in the spirit of Wolfenstein 3D.

The program has two parts:

- **Parser**: reads the `.cub` file and validates the wall textures, the
  floor and ceiling colors and the map. The map must be closed by walls and
  contain exactly one player. The result is stored in a shared `t_cub`
  structure.
- **Executor**: opens the window and casts one ray per screen column with
  the DDA grid traversal algorithm. It draws textured walls and the
  floor/ceiling colors, and handles movement, rotation and a clean exit.

Features:

- A different wall texture for each wall orientation (`NO`, `SO`, `WE`, `EA`)
- Floor and ceiling colors read from the scene file
- Frame-rate independent movement and rotation
- Wall collision with sliding along walls
- Clean exit with `ESC` or the window close button, with all resources freed
- Builds on Linux and macOS

## Instructions

### Requirements

On Linux (Debian/Ubuntu), MiniLibX needs the X11 development packages:

```sh
sudo apt-get install gcc make xorg libxext-dev libbsd-dev
```

The Makefile picks the MiniLibX version for the current system:
`minilibx-linux/` on Linux and `minilibx_mms/` on macOS.

### Build

```sh
make        # builds libft, MiniLibX and cub3D
make clean  # removes object files
make fclean # removes object files and the executable
make re     # rebuilds everything
```

### Run

```sh
./cub3D maps/valid/candy_maze.cub
```

More example scenes are in `maps/valid/`. The scenes in `maps/invalid/`
are meant to be rejected.

### Controls

| Key               | Action                    |
|-------------------|---------------------------|
| `W` / `S`         | Move forward / backward   |
| `A` / `D`         | Move left / right         |
| `←` / `→`         | Look left / right         |
| `ESC`, close button | Quit                    |

### Scene file

```
NO ./game_assets/marshmallow_64.xpm
SO ./game_assets/chocolate_arcade.xpm
WE ./game_assets/west_wall.xpm
EA ./game_assets/east_wall.xpm
F 120,80,40
C 220,200,255

111
1E1
111
```

- `NO`, `SO`, `WE`, `EA`: paths to `.xpm` wall textures
- `F`, `C`: floor and ceiling colors as `R,G,B`, each in `[0,255]`
- The map comes last. It uses `0` (floor), `1` (wall), spaces, and one of
  `N`, `S`, `E`, `W` for the player's start position and direction.

If the file is invalid, the program prints `Error` followed by a short
explanation and exits with status `1`.

## Resources

- Lode Vandevenne, *Raycasting*: https://lodev.org/cgtutor/raycasting.html
- J. Amanatides and A. Woo, *A Fast Voxel Traversal Algorithm for Ray
  Tracing*, Eurographics 1987 (the grid traversal idea behind DDA)
- F. Permadi, *Ray-Casting Tutorial*: https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/
- MiniLibX documentation (42 Docs): https://harm-smits.github.io/42docs/libs/minilibx
- MiniLibX for Linux: https://github.com/42Paris/minilibx-linux

### Use of AI

An AI assistant (Claude) was used during development. We used it mostly
for the executor and less for the parser:

- As a tutor, to explain raycasting concepts (camera plane, DDA,
  perpendicular wall distance, texture mapping) and the math behind them
  step by step.
- To review the code against the subject, the Norm and memory safety
  rules, and to point out bugs and macOS/Linux compatibility issues.
- To help write and refactor parts of the code. We reviewed and tested all
  of it and can explain it.
- To draft this README.
