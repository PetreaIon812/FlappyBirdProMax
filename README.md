# FlappyBirdProMax

A small Flappy Bird clone written in C with [raylib](https://www.raylib.com/).
Fly the bird through an endless stream of pipes, score a point for every gap you
clear, and try to beat your best score — which is saved between runs.

## Gameplay and controls

| Input | Action |
|---|---|
| `SPACE` | Start the game from the ready screen; flap while playing; restart after game over |
| `P` | Pause / resume during play |
| `ESC` | Close the window |

Rules and behaviour:

- **Bird physics** — gravity pulls the bird down, `SPACE` gives it an upward
  impulse, and falling speed is capped at `MAX_FALL_SPEED`.
- **Pipes** — a fixed pool of 5 pipe pairs scrolls right-to-left at a constant
  speed. A pipe that leaves the left edge is recycled to the back of the line
  with a new random gap position.
- **Collision** — touching the top or bottom pipe, the ceiling, or the floor
  ends the run and shows the Game Over screen.
- **Scoring** — each pipe has a score rectangle just past its right edge, as
  tall as the gap. Passing through it while inside the gap awards exactly one
  point per pipe.
- **Best score** — tracked live whenever the current score beats it, shown on
  the ready, playing, and game-over screens, and saved across runs.

## Implementation notes

- **State machine** — `READY`, `PLAYING`, `PAUSED`, `GAME_OVER` (`GameState` in
  `src/game.h`, transitions in `src/main.c`).
- **Pipe pooling** — pipes are allocated once (`pipes_create`) and recycled
  (`pipes_update` → `rightmost_x`) instead of being allocated and freed during
  play. Each pipe stores its top pipe, bottom pipe, and score rectangles, which
  are refreshed every frame.
- **Score sensor** — `getScoreRectangle` builds a gap-tall, 10 px wide sensor
  just past the pipe's right edge, and `checkBirdScoreWithPipes` uses the same
  rectangle-overlap approach as the pipe collision check. `PipePair.scored`
  guarantees one point per pipe.
- **Best-score persistence** — stored as a plain integer in
  `bestscore.dat` next to the executable. `highscore_load` returns `0` for a
  missing, empty, or malformed file, so a bad file never stops the game.
  `highscore_save` is best-effort: if the file cannot be written, the game
  keeps running with the best score in memory.

## Project structure

```
src/
  main.c         entry point, game loop, state transitions, score/best tracking
  game.h         constants, Game/PipePool/PipePair/Bird structs, GameState enum
  bird.c/.h      bird init, flap, physics update, bounds check, bird rectangle
  pipes.c/.h     pipe pool create/destroy/reset/update, pipe/score rectangles,
                 collision and scoring checks
  highscore.c/.h best score load/save with missing/malformed handling
  render.c/.h    draws pipes, bird, state text, current score and best score
  resource_dir.h raylib resource-directory helper (from raylib-quickstart)
  application.rc, icon.ico   Windows application icon
resources/
  wabbit_alpha.png   leftover template asset (not used by the current renderer)
build/               premake scripts, premake binaries, raylib checkout (after first build)
```

## Building and running

### Requirements

- A C compiler (GCC/Clang/MinGW or MSVC) and `make`/`mingw32-make` for the
  Makefile targets.
- **Internet access on the first configure/build**: premake automatically
  downloads raylib into `build/external/raylib-master` if it is not already
  present. raylib is not committed to this repository.
- **Keep the repository folder named `FlappyBirdProMax`**. premake derives the
  workspace, generated makefile, solution, and executable name from the folder
  name; renaming the folder changes the generated binary name.

### Linux

```bash
cd build
./premake5 gmake
cd ..
make
./bin/Debug/FlappyBirdProMax
```

Other configurations: `make config=release_x64` (output in `bin/Release/`),
`make clean`.

### macOS

```bash
cd build
./premake5.osx gmake
cd ..
make
./bin/Debug/FlappyBirdProMax
```

### Windows (MinGW-w64)

1. Run `build-MinGW-W64.bat` (runs `premake5.exe gmake` and cleans stale objects).
2. From the repository root, run `mingw32-make`.
3. Run `bin\Debug\FlappyBirdProMax.exe`.

### Windows (Visual Studio 2022 / 2026)

1. Run `build-VisualStudio2022.bat` or `build-VisualStudio2026.bat`. This
   generates the `.sln` / `.slnx` solution in the repository root.
2. Open the generated solution in Visual Studio, select the game project as the
   startup project, and build/run.

### Where the best score is stored

`bestscore.dat` is created beside the executable, for example:

- Linux/macOS: `bin/Debug/bestscore.dat`
- Windows: `bin\Debug\bestscore.dat`

Delete the file to reset the best score.

## Contribution table

| Member | Implemented modules / functions | Tests performed |
|---|---|---|
| Petrea Ion (`PetreaIon812`) | Project setup; bird–pipe collision (`getBirdRectangle`, `getPipeRectangle`, `checkBirdCollisionWithPipes`); score rectangle and scoring (`PipePair.scoreRectangle`, `getScoreRectangle`, `checkBirdScoreWithPipes`); persistent best score (`highscore_load`, `highscore_save`, tracking/saving in `main.c`, best-score UI in `render.c`) | High-score edge-case tests: missing, empty, valid, whitespace-padded, non-numeric, negative, trailing-garbage, overflow, save/reload round trip, unwritable path, `NULL` path/save; clean-clone build verification; manual playtest of collision, scoring, pause, game over/restart and persistence |
| Marius (`maryustabacari1234-cyber`) | Game data structures (`game.h`); bird physics and flap (`bird.c/.h`); state machine and rendering split (`main.c`, `render.c/.h`); pipe pool, random gaps, movement and recycling (`pipes.c/.h`); floor/ceiling end condition and restart | Manual gameplay checks: flap and gravity, fall-speed cap, pause/resume, pipe scrolling and recycling, bounds game over and restart |

## Test checklist

Mark each item after running the game. All checks use the normal game code; no
separate test build is required.

### Build and startup

- [ ] A fresh clone builds by following the steps above, without any local
      paths or pre-existing raylib checkout.
- [ ] The game opens at the **ready** screen showing "Press SPACE to start"
      and the current best score (0 on a first run).

### Core gameplay

- [ ] `SPACE` starts the run; pressing `SPACE` while playing flaps the bird
      upward, gravity pulls it down, and fall speed levels off at the cap.
- [ ] Pipes scroll smoothly from right to left; all 5 pipes recycle to the
      back of the line at spaced intervals, with varying gap positions.
- [ ] `P` pauses and resumes; bird and pipes stay frozen while paused.
- [ ] Touching a pipe ends the run and shows **GAME OVER** with the run's
      `SCORE` and `BEST`.
- [ ] Hitting the floor and hitting the ceiling each end the run.
- [ ] Pressing `SPACE` on **GAME OVER** returns to the ready screen, resets the
      run score to 0, and starts a fresh run.

### Scoring

- [ ] Passing through a pipe gap adds exactly 1 point per pipe, shown centered
      at the top during play.
- [ ] A single pipe cannot be scored twice.
- [ ] Crashing into a pipe edge on the same frame does not award a point.
- [ ] `BEST` updates live when the current score passes it and never decreases
      when the run is restarted.

### Persistence and robustness (rare cases)

- [ ] Finish a run with a new best score, close the game, and reopen it:
      `BEST` still shows the saved value.
- [ ] **Missing file:** delete `bestscore.dat` next to the executable and run:
      `BEST` is 0 and the game is fully playable.
- [ ] **Malformed file:** write invalid content (for example `abc`, `-5`,
      `12abc`, or an empty file) to `bestscore.dat` and run: `BEST` is 0 and
      the game is fully playable. Beating it writes a valid value back.
- [ ] **Save failure:** make the executable's folder read-only (for example
      `chmod a-w bin/Debug`) and play: the game still runs and tracks `BEST`
      in memory; saving is silently skipped. Restore write permission
      afterwards (`chmod u+w bin/Debug`).

Quick manual setup for the rare cases (Linux/macOS, debug build):

```bash
# malformed file
printf '12abc\n' > bin/Debug/bestscore.dat

# missing file
rm -f bin/Debug/bestscore.dat

# force save failure, then restore
chmod a-w bin/Debug
# ... run the game ...
chmod u+w bin/Debug
```

## Credits

Built on the [raylib-quickstart](https://github.com/raylib-extras/raylib-quickstart)
template (CC0 1.0) and uses [raylib](https://www.raylib.com/) (MIT license).
