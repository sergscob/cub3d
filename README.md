# Cub3D

A 3D raycasting game inspired by Wolfenstein 3D, developed as part of the 42 curriculum.
This project focuses on real-time rendering, map parsing, collision handling, and event-driven game loops using MinilibX.

[![42 School Project](https://img.shields.io/badge/42-Project-blue)](https://www.42.fr/)

![Cub3D gameplay](assets/screenshots/gameplay.png)

## Description

Cub3D is a first-person exploration game engine written in C.
It parses a `.cub` configuration file, loads textures and colors, validates map integrity,
and renders a textured 3D scene using a classic DDA raycasting approach.

The project includes gameplay-oriented extensions on top of the base 42 subject:

- **Textured Raycasting**: Per-column wall projection with directional textures
- **DDA Traversal**: Grid-based ray marching for fast wall intersection
- **Fish-Eye Correction**: Distance correction using angle delta cosine
- **Map Parser**: Validation of file extension, textures, colors, and map closure
- **Interactive Doors**: Open/close doors in front of the player (`A` <-> `X`)
- **Animated Sprites**: Animated wall sprites and animated monsters
- **Monster System**: Autonomous movement, depth-sorted rendering, and collision defeat condition
- **Weapon Overlay**: Idle/movement bob animation and attack state
- **Minimap**: Real-time local minimap with FOV rays
- **Input System**: Keyboard and mouse support with optional mouse lock

## Project Structure

```text
cub3d/
├── Makefile                          # Build rules and targets
├── README.md                         # Project documentation
├── include/                          # Main headers
│   ├── cub3d.h                       # Core types, constants, and prototypes
│   ├── game.h                        # Legacy module header
│   ├── hook.h                        # Legacy module header
│   ├── map.h                         # Legacy module header
│   ├── parser.h                      # Legacy module header
│   ├── player.h                      # Legacy module header
│   └── rendering.h                   # Legacy module header
├── libft/                            # Custom C utility library
│   ├── Makefile
│   ├── include/
│   │   └── libft.h
│   └── src/                          # Utility functions (strings, memory, printf, gnl, ...)
├── minilibx-linux/                   # MLX graphics library (Linux)
├── assets/
│   ├── screenshots/
│   │   └── gameplay.png              # Gameplay preview used in README
│   └── textures/
│       └── xpm/                      # Wall, door, monster, weapon, UI textures
├── map/
│   └── test.cub                      # Example map file
├── src/
│   ├── main.c                        # Program entry point
│   ├── game/
│   │   ├── init.c                    # Data initialization and entity setup
│   │   ├── init_mlx.c                # Window/image creation and MLX hooks
│   │   ├── gaming_loop.c             # Main per-frame update/render loop
│   │   ├── fps.c                     # FPS computation and display
│   │   ├── door.c                    # Door detection and toggle logic
│   │   ├── monster.c                 # Monster update and rendering list prep
│   │   ├── monster_utils.c           # Monster movement helpers
│   │   ├── trig_utils.c              # Trigonometric caching helpers
│   │   ├── rand.c                    # RNG helper
│   │   └── close_game.c              # Resource cleanup and exit
│   ├── hook/
│   │   └── key_hook.c                # Keyboard and mouse callbacks
│   ├── map/
│   │   └── map.c                     # Map cell helpers and validations
│   ├── parser/
│   │   ├── parser.c                  # File parsing entry point
│   │   ├── parse_utils.c             # Element extraction (textures/colors)
│   │   ├── parse_map.c               # Map lines loading/normalization
│   │   └── validate.c                # Map validity checks
│   ├── player/
│   │   ├── player.c                  # Movement dispatch, attack, spawn setup
│   │   ├── move_player.c             # Forward/backward/strafe movement
│   │   └── move_vision.c             # Player rotation helpers
│   └── rendering/
│       ├── rendering.c               # Wall columns drawing pipeline
│       ├── raycast.c                 # DDA raycasting core
│       ├── rendering_utils.c         # Pixel writes and texture selection
│       ├── texture.c                 # Texture pixel sampling
│       ├── load_textures.c           # Texture loading and assets init
│       ├── minimap.c                 # Minimap and FOV rays
│       ├── animation.c               # Sprite and weapon animations
│       ├── player_view.c             # Weapon overlay rendering
│       └── monster_draw.c            # Depth-aware monster sprite draw
└── obj/                              # Compiled object files (generated)
```

## Instructions

### Prerequisites

- **GCC** or **Clang** compiler
- **GNU Make**
- **X11 development packages** (Linux)
- **Xext / BSD development packages** (required by MinilibX Linux)

On Debian/Ubuntu, a common setup is:

```bash
sudo apt-get update
sudo apt-get install gcc make xorg libxext-dev libbsd-dev
```

### Installation

1. **Clone the repository**:

```bash
git clone <repository-url> cub3d
cd cub3d
```

2. **Compile the project**:

```bash
make
```

This will:

- Compile `libft`
- Compile `minilibx-linux`
- Compile all `cub3d` source files
- Generate the `cub3d` executable

### Usage

Run the game with a valid `.cub` map:

```bash
./cub3d map/test.cub
```

Controls:

- `W` / `S` or `UP` / `DOWN`: Move forward/backward
- `A` / `D`: Strafe left/right
- `LEFT` / `RIGHT`: Rotate camera
- Mouse move (when lock enabled): Look left/right
- Left click: Attack
- `E`: Toggle door in front of the player
- `L`: Toggle mouse lock
- `ESC`: Quit

### Map Format

Required header elements:

- `NO <path>`: North wall texture
- `SO <path>`: South wall texture
- `WE <path>`: West wall texture
- `EA <path>`: East wall texture
- `F r,g,b`: Floor color (0-255)
- `C r,g,b`: Ceiling color (0-255)

Supported map symbols:

- `1`: Solid wall
- `2`: Animated wall sprite
- `0`: Empty floor
- `A`: Closed door
- `X`: Open door
- `M`: Monster spawn
- `N`, `S`, `E`, `W`: Player spawn/orientation
- ` ` (space): Void/outside padding

### Cleaning

- Remove object files:

```bash
make clean
```

- Remove all compiled files:

```bash
make fclean
```

- Rebuild from scratch:

```bash
make re
```

## Resources

### Official Documentation

- [42 Cub3D Subject](https://cdn.intra.42.fr/pdf/pdf/960/cub3d.en.pdf) - Project specification
- [MinilibX Linux](https://github.com/42Paris/minilibx-linux) - Graphics library source and docs
- [Xlib Manual](https://tronche.com/gui/x/xlib/) - X11 programming reference

### Raycasting References

- [Lode's Computer Graphics Tutorial - Raycasting](https://lodev.org/cgtutor/raycasting.html) - DDA and projection basics
- [Permadi Ray Casting Tutorial](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/) - Historical and practical guide

### Useful Man Pages

```bash
man open
man read
man close
man malloc
man free
man gettimeofday
man math
```

## Difficulty and Solution

### Challenges Encountered

#### 1. Real-Time Raycasting Performance

**Difficulty**: Casting one ray per screen column each frame while preserving stable FPS.

**Solution**: Implemented DDA traversal and precomputed trigonometric tables to reduce expensive runtime operations.

#### 2. Map Validation Robustness

**Difficulty**: Ensuring malformed maps are rejected (open borders, invalid symbols, missing player, duplicate entries).

**Solution**: Added strict parser stages for extension checks, mandatory element validation, and per-cell closure checks.

#### 3. Texture and Sprite Rendering

**Difficulty**: Correctly mapping texture coordinates and handling transparency for overlays/sprites.

**Solution**: Added dedicated texture sampling utilities and separate rendering passes for walls, monsters, minimap, and weapon.

#### 4. Depth Ordering for Monsters

**Difficulty**: Sprites must be hidden by closer walls and drawn in the right order.

**Solution**: Stored per-column wall distances during raycasting, sorted active monsters by distance, and clipped sprite columns against depth buffer.

#### 5. Gameplay Interaction (Doors + Attack)

**Difficulty**: Supporting responsive interactions without breaking collision and rendering consistency.

**Solution**: Implemented front-cell door toggling and short-range attack logic tied to weapon animation timing.

### Key Takeaways

- **Data-oriented design helps**: A central runtime state (`t_data`) simplifies frame updates and rendering pipelines.
- **Validation first**: Early parser checks prevent hard-to-debug runtime crashes.
- **Separation of concerns matters**: Distinct parser/player/render modules keep the code maintainable.
- **Frame timing is essential**: `delta_time` based movement keeps controls consistent across machines.
- **Cleanup cannot be optional**: Explicit resource destruction is mandatory with MLX/X11 workflows.

## Features

### Rendering Features

- Textured walls by orientation (`NO`, `SO`, `WE`, `EA`)
- Ceiling/floor color rendering
- DDA raycasting with fish-eye correction
- Animated decorative wall sprites (`2`)
- Real-time minimap and FOV visualization

### Gameplay Features

- Fluid movement and camera rotation (keyboard + mouse)
- Door interaction (`E`)
- Monster AI movement and collision defeat condition
- Monster elimination via mouse attack
- Weapon animation (idle/move/attack)
- FPS display in the window

## Author

**Dylan Gibrat**

---

*This project is part of the 42 school curriculum. The goal is to learn low-level graphics programming, raycasting mathematics, and real-time game loop architecture in C.*