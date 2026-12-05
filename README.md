# Pacman (C++ / SFML)

A small Pacman clone written in C++17 using the [SFML](https://www.sfml-dev.org/) graphics library. Pacman and the three ghosts (Blinky, Pinky, Clyde) move around a grid defined in `map.txt`, eating food while the ghosts alternate between "chase" and "scatter" behavior to hunt Pacman down.

This started as a university lab assignment: the game engine (window, grid, Pacman, rendering) was given, and the ghost AI (`YOUR_CODE_HERE/ghost.cpp` / `ghost.hpp`) was implemented as the assignment. This README documents the whole codebase as it stands and walks through building and running it on Windows, macOS and Linux.

---

## 1. How the code is organized

```
.
├── Code/                   # The game engine (window, rendering, grid, Pacman)
│   ├── main.cpp            # Entry point: prints a welcome message, runs the game
│   ├── game.hpp / .cpp     # Game class: owns the window, grid, Pacman and ghosts; main loop
│   ├── grid.hpp / .cpp     # Loads map.txt, tracks walls/food, draws the board
│   ├── entity.hpp / .cpp   # Entity base class: shared movement logic for Pacman & ghosts
│   ├── pacman.hpp / .cpp   # Pacman class (derived from Entity): keyboard input, scoring
│   ├── ghost_wrapper.hpp/.cpp
│   │                       # Ghost_Wrapper class (derived from Entity): draws a ghost and
│   │                       # drives its on-screen movement using the pathing logic below
│   ├── given.hpp           # Small convenience header students include in their ghost code
│   └── constants.hpp       # Tile size, screen size, FPS, map dimensions
├── YOUR_CODE_HERE/         # The "assignment" part: ghost decision-making
│   ├── ghost.hpp / .cpp    # Ghost base class + Blinky, Pinky, Clyde: decide *where* a
│   │                       # ghost wants to go (chase point / scatter point)
│   ├── test_program.hpp/.cpp
│   └── test_main.cpp       # A small standalone test harness for the Ghost classes,
│                           # independent of SFML/the graphical game
├── map.txt                 # The level layout (w = wall, f = food, e = empty, ghost pen)
└── README.md
```

### How the pieces fit together

* **`Entity`** (`entity.hpp/.cpp`) is the shared base class for anything that moves on the grid. It knows how to walk smoothly from the center of one tile to the center of an adjacent tile at a constant speed, and calls a pure-virtual `select_new_target()` whenever it needs a new destination. `Pacman` and `Ghost_Wrapper` both inherit from `Entity` and implement `select_new_target()` differently:
  * `Pacman::select_new_target()` looks at the keys you're pressing (via `handle_input()`) and the key you pressed most recently, and picks the next tile accordingly (arrow keys / WASD, see below).
  * `Ghost_Wrapper::select_new_target()` looks at every open adjacent tile and greedily picks the one closest to a target "goal" tile — this is the classic original-Pac-Man ghost pathing algorithm.
* **`Ghost` and its subclasses `Blinky`, `Pinky`, `Clyde`** (`YOUR_CODE_HERE/ghost.hpp/.cpp`) don't know anything about pixels or drawing — they only answer one question: *"given Pacman's current position/direction, what grid tile do I want to head towards right now?"* (`get_chase_point()`) and *"where do I retreat to when not chasing?"* (`get_scatter_point()`). Each ghost implements this differently, which is what gives Blinky, Pinky and Clyde their distinct personalities.
* **`Ghost_Wrapper`** owns a `Ghost*` and bridges the two halves: every ~10 seconds (chase) / ~5 seconds (scatter) it flips `chase_mode` and asks the `Ghost` object for a new goal point, then moves toward it tile-by-tile using the pathing algorithm described above.
* **`Grid`** (`grid.hpp/.cpp`) reads `map.txt` on startup, keeps track of which tiles are walls (`w`) vs. food (`f`) vs. empty (`e`), lets food be eaten (for scoring), and draws the board each frame.
* **`Game`** (`game.hpp/.cpp`) wires everything together: it constructs the `Grid`, `Pacman`, and the three ghosts (with their starting positions and scatter corners hard-coded in `Game::Game()`), opens the SFML window, and runs the main loop — poll input → `update()` → `draw()` → check for a collision or an empty board — every frame until the game ends.
* **`main.cpp`** just prints a welcome message, creates a `Game`, calls `run()`, then reports the final score.

### Map legend (`map.txt`)
| Character | Meaning |
|---|---|
| `w` | Wall |
| `f` | Food (worth 10 points when eaten) |
| `e` | Empty walkable tile (used mainly in the ghost pen) |

---

## 2. Requirements

You need two things, on every platform:

1. **A C++17 compiler** — Visual Studio / MSVC (Windows), Clang via Xcode Command Line Tools (macOS), or GCC/Clang (Linux).
2. **SFML 2.5 or 2.6** (the `graphics`, `window`, and `system` modules). This project was written against the SFML 2.x API — it has not been updated for SFML 3.

> Note: the repository does not currently include a `Makefile`, `CMakeLists.txt`, or IDE project file, so the steps below build it directly with the compiler (or, optionally, a short `Makefile`/`CMakeLists.txt` you can add once — a template for each is included at the bottom).

---

## 3. Getting the code

```bash
git clone https://github.com/abishe8/Pacman-Game-C-.git
cd Pacman-Game-C-
```

---

## 4. Windows setup

The easiest path on Windows is **MSYS2**, since it gives you a GCC toolchain and SFML as an installable package.

1. Install [MSYS2](https://www.msys2.org/) and follow its post-install steps (it will tell you to run `pacman -Syu` a couple of times to update).
2. Open the **"MSYS2 MinGW 64-bit"** terminal (not the plain MSYS2 terminal) from the Start menu and install the compiler + SFML:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-sfml
   ```
3. From that same MinGW 64-bit terminal, `cd` into the project folder and compile:
   ```bash
   cd /c/path/to/Pacman-Game-C-
   g++ -std=c++17 -ICode -IYOUR_CODE_HERE -I. \
       Code/*.cpp YOUR_CODE_HERE/ghost.cpp \
       -o pacman.exe -lsfml-graphics -lsfml-window -lsfml-system
   ```
4. Run it (still from the project's root folder, so it can find `map.txt`):
   ```bash
   ./pacman.exe
   ```

**Alternative (Visual Studio):** install SFML via [vcpkg](https://github.com/microsoft/vcpkg) (`vcpkg install sfml`), create a new C++ Console App project, add `Code/` and `YOUR_CODE_HERE/` as include/source directories, link against `sfml-graphics`, `sfml-window`, `sfml-system`, set the C++ standard to C++17, and set the working directory (Project Properties → Debugging → Working Directory) to the project root so the game can find `map.txt`.

---

## 5. macOS setup

1. Install Xcode Command Line Tools if you haven't already:
   ```bash
   xcode-select --install
   ```
2. Install [Homebrew](https://brew.sh/) if you don't have it, then install SFML:
   ```bash
   brew install sfml
   ```
3. From the project's root folder, compile:
   ```bash
   g++ -std=c++17 -ICode -IYOUR_CODE_HERE -I. \
       Code/*.cpp YOUR_CODE_HERE/ghost.cpp \
       -o pacman $(pkg-config --cflags --libs sfml-all 2>/dev/null || echo "-lsfml-graphics -lsfml-window -lsfml-system")
   ```
   (If Homebrew installed SFML somewhere `g++` can't find automatically — common on Apple Silicon — add `-I/opt/homebrew/include -L/opt/homebrew/lib`.)
4. Run it:
   ```bash
   ./pacman
   ```

---

## 6. Linux setup

1. Install a compiler and SFML through your package manager, e.g. on Debian/Ubuntu:
   ```bash
   sudo apt update
   sudo apt install g++ libsfml-dev
   ```
   (Fedora: `sudo dnf install gcc-c++ SFML-devel`; Arch: `sudo pacman -S gcc sfml`.)
2. From the project's root folder, compile:
   ```bash
   g++ -std=c++17 -ICode -IYOUR_CODE_HERE -I. \
       Code/*.cpp YOUR_CODE_HERE/ghost.cpp \
       -o pacman -lsfml-graphics -lsfml-window -lsfml-system
   ```
3. Run it:
   ```bash
   ./pacman
   ```

---

## 7. Running the game

Whichever platform you're on, always run the built executable **from the project's root folder** (the one containing `map.txt`) — the game loads the map using the relative path `"map.txt"`, so running it from inside `Code/` or a separate build directory will fail to find the level.

When you start it, the console will prompt:
```
Weclome to Pacman!
Press 'Enter' to start
```
Press **Enter**, and the game window will open.

**Controls:** Arrow keys or **W / A / S / D** to move.

**Win condition:** eat every piece of food on the board.
**Lose condition:** touch a ghost.

Either way, the game window closes and the console prints your final score; press **Enter** again to exit.

---

## 8. Optional: build with a Makefile instead

If you'd rather not retype the compile command every time, save this as `Makefile` in the project root (this repo's `.gitignore` already ignores `Makefile`, so it's a local, un-committed convenience file):

```makefile
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -ICode -IYOUR_CODE_HERE -I.
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system
SOURCES  := $(wildcard Code/*.cpp) YOUR_CODE_HERE/ghost.cpp
TARGET   := pacman

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)
```

Then just run:
```bash
make
./pacman      # (or pacman.exe on Windows)
```

---

## 9. Troubleshooting

* **`fatal error: SFML/Graphics.hpp: No such file or directory`** — SFML isn't installed, or isn't on your compiler's include path. Re-check the install step for your OS above.
* **Linker errors mentioning `sf::...`** — the library flags (`-lsfml-graphics -lsfml-window -lsfml-system`) must come *after* the source/object files in the command; the order in the commands above is already correct.
* **Window opens then immediately shows "You collided with a ghost..." or the map looks blank/offset** — make sure you launched the executable from the project's root directory, not from inside `Code/` or a `build/` folder, so `map.txt` can be found.
* **Nothing happens when you press arrow keys** — click the game window first so it has keyboard focus.
