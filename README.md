# Verlet Mosaic

A Verlet physics simulation that drops discs into a bounded circle, and they
collide until they settle into a packing. Its determinism can be used to make
moving mosaics that settle into an image. Inspired by Youtuber [Pezzza](https://www.youtube.com/@PezzzasWork)'s work.

You can see it in action [on my website](https://youssefbiaz.com/workshop/collision-mosaic).

Written in C++20 with [SFML](https://www.sfml-dev.org/).

## Build and run

Requires CMake 3.28+ and a C++20 compiler. SFML is fetched and built from
source, so the first configure takes a few minutes.

```sh
cmake -B build
cmake --build build
./build/bin/main
```

On Linux, SFML also needs some system packages. On Ubuntu or Debian:

```sh
sudo apt update
sudo apt install libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
    libfreetype-dev libflac-dev libvorbis-dev libgl1-mesa-dev libegl1-mesa-dev
```

Out of the box this runs the plain simulation, full screen: blank discs falling
into a circle. `Space` restarts, `Escape` quits.

## How the physics works

Verlet integration keeps no velocity. Each disc stores only where it is and
where it was a moment ago, and the gap between those two positions implies its
velocity:

```
next = current + (current - previous) + acceleration * dt^2
```

This simplifies collision resolution and the bounding area constraint. To push a disc, you move it.
Collision resolution finds every overlapping pair and slides each one halfway
out of the other; the wall constraint yanks any escapee back to the boundary.
Neither of them mentions velocity at all. Since velocity is implied, shortening the gap between them damps the motion automatically.
Bounce, friction and settling all fall out of pushing the discs around.

The run is fully deterministic. A fixed seed, a fixed timestep, and a fixed
substep count mean the same build always produces the same pile — which is what
makes the two-pass trick below possible.

## How the picture works

The simulation runs twice.

**Pass 1 — record.** Blank discs fall and settle. Once the circle has been full
and undisturbed for a few seconds, every disc's resting position is written to
`output/ending_positions.csv`, one `x,y` per line in spawn order.

```cpp
// src/conf.h
const bool write_ending_positions = true;
const bool read_ending_positions = false;
```

**Pass 2 — replay.** The same simulation runs again — identical, because it is
deterministic — but now each disc is textured with the square of the image
centred on _its own_ row of that CSV. Disc number 400 shows the crop of the
painting at the spot where disc number 400 is going to end up, from the first
frame onward.

```cpp
const bool write_ending_positions = false;
const bool read_ending_positions = true;
```

Because the physics is identical in both passes, the recorded spot is exactly
where the disc arrives, and the fragments assemble into the provided image with no
seams.

Determinism is load-bearing here: adding or removing a single call to the random
number generator changes the whole sequence and invalidates an existing CSV.
Re-run pass 1 after any change to spawn logic or random generation.

## Capturing a video

Frames can be written straight off the render target as a numbered PNG
sequence — much better than screen-recording, because a full pile can drop to a
few frames per second and the output is still smooth. Every frame is saved no
matter how long it took to compute.

```cpp
// src/conf.h
const bool capture_frames = true;
```

The simulation then renders off-screen at `capture_size` and mirrors a
scaled-down copy into a small window so the run is watchable. It closes itself
after `capture_max_frames`, so a capture can be left unattended. Frames land in
`frames/frame_00000.png`, ready for anything that reads an image sequence.

Note that 800 frames at 1440x1440 is a couple of gigabytes of PNG, and that the
PNG writes dominate the frame time.

## Configuration

Everything is in `src/conf.h` — there is nothing to configure anywhere else. The
knobs worth reaching for first:

|                                          |                                                                                                                                                                                     |
| ---------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `radius` / `bounding_radius`             | disc size and circle size                                                                                                                                                           |
| `num_objs`                               | how many discs. Tuned to just fill the circle at the ~83% density random packing actually reaches — overshoot and the collisions can never resolve, so the pile never comes to rest |
| `substeps`                               | collision passes per frame. Fewer is faster and squishier                                                                                                                           |
| `spawn_per_step`                         | fill rate, and so the length of a run                                                                                                                                               |
| `random_seed`                            | a different seed packs differently, which moves the defects in the finished picture                                                                                                 |
| `deep_spawn_prob` / `deep_spawn_falloff` | how much chaos, and how early it stops                                                                                                                                              |
| `img_filename`                           | the image. Any square image works; see below                                                                                                                                        |

### Spawning

Discs normally appear in the top half of the circle, so the pile grows tidily
from the bottom up and early arrivals never move again. That is orderly but
dull. A fraction instead spawn anywhere in the full circle, landing inside the
settled pile and shoving it around.

That fraction decays as the circle fills, so the chaos is front-loaded: the last
discs all come from above, and the picture locks in undisturbed. `deep_spawn_prob`
sets how much of it there is; `deep_spawn_falloff` sets how quickly it stops.

## Layout

```
src/conf.h              every tunable parameter
src/main.cc             setup, the loop, the two-pass switch
src/solver.h            gravity, spawning, collision resolution
src/verlet_object.h     one disc; the integrator itself
src/renderer.h          drawing, and the per-disc texture rects
src/position_tracker.h  the landing spots
src/file_io.h           the landing-spot CSV
src/frame_capture.h     PNG sequence output
src/events.cc           keyboard and window events
```

## Future work

This currently runs in real time for less than a few thousand discs, but there's
plenty of room for improvement. Feel free to take a stab at it. Here are some
ideas for inspiration (or for me to pick up in future maybe).

**Grid-based collision.** Collision resolution is O(n²) over every pair, which
is what caps the disc count. A uniform grid of cells one diameter wide, checking
only neighbouring cells, would make far denser scenes practical. With a careful implementation, you could add
**multi-threading** to get even more performance out of the sim.

**Varying radii.** Random sizes within a range, with collision response weighted
by radius as a stand-in for mass.

**Rotation.** Verlet-integrate an angular position alongside the linear one and
texture the discs with rotation, to see the spin that friction imparts.

**Restitution and friction coefficients.** Right now the only damping is what
falls out of the constraint. Explicit coefficients could give more interesting
collisions and different materials.
