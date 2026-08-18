# Verlet Cloth

A small, from-scratch 2D cloth simulation in modern C++ using [Verlet
integration](https://en.wikipedia.org/wiki/Verlet_integration) and
constraint relaxation. Grab it with the mouse, cut it with the other
button, and watch the threads snap under their own tension.

![Dragging and tearing the cloth](docs/demo.gif)

## Why this project

Cloth sims are a classic because the payoff-to-code ratio is great: the
core idea is maybe 150 lines (a handful of points, a handful of distance
constraints, relax repeatedly), but the result *feels* like real physics.
I built this to get comfortable with:

- Verlet integration (no explicit velocity — it's implicit in
  `position - previous`, which makes the whole thing numerically stable
  without needing a fancy integrator)
- Iterative constraint relaxation (Jakobsen's method) instead of solving
  a big linear system
- Decoupling simulation from render rate with a fixed-timestep
  accumulator loop, so physics stays consistent even if frames spike
- Stress-based rendering (thread colour tracks how close it is to
  snapping) as a small but satisfying polish pass

## Controls

| Input | Effect |
|---|---|
| Left-click + drag | Grab the nearest point and drag it |
| Right-click + drag | Tear through the cloth |
| `W` | Toggle wind |
| `R` | Reset the cloth |

## How it works, briefly

- **Points** store only a current and previous position. Velocity is
  derived (`position - previous`), so integration is just:
  `newPos = position + (position - previous) * damping + acceleration * dt²`
- **Constraints** are simple distance links between two points. Each
  physics step, every constraint is nudged back toward its rest length,
  and this is repeated several times per step (`ConstraintIterations` in
  `Config.h`) so the whole mesh converges toward something consistent —
  this is what makes it behave like fabric instead of a bag of springs.
- **Tearing** happens two ways: manually (right-click deactivates any
  constraint near the cursor), and automatically (a constraint stretched
  past `TearStretchMultiplier × restLength` snaps on its own).

All the tunable constants — cloth size, gravity, damping, tear
threshold, wind strength — live in `src/Config.h`.

## Build

Requires CMake ≥ 3.14 and a C++17 compiler. [raylib](https://www.raylib.com/)
is fetched automatically the first time you configure (via
`FetchContent`) — no manual install needed.

```bash
git clone https://github.com/anurag6202/verlet-cloth.git
cd verlet-cloth
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/VerletCloth        # Windows: build\Release\VerletCloth.exe
```

First configure will take a minute while raylib builds; after that,
incremental builds are fast.

## Ideas for extending it

- Spatial hashing so point/constraint lookups scale past a few thousand
  points
- Self-collision (cloth colliding with itself)
- Wind driven by a simple noise field instead of a single sine wave
- Swap the rectangular topology for a loaded rope or a soft-body blob

## License

MIT — do whatever you want with it.
