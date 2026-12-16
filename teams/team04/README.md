# team04 · Cinema Multiplex

This folder belongs to your team alone. Do not change anything outside
`teams/team04/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Arian Mohseni | 40131902 | ArianArsenal |
| Mohammad Hossein Fayyaz | 40131031 | mHoseinFayaz |

## Place

- Plot: CU-4 (Culture & Education district), 80 × 100 m
- Place from `city/places.json`: `cinema` · سینما · Cinema Multiplex
- The idea in one paragraph: a night-out cinema on a public plaza. A red
  carpet runs from the street gate straight to the glass lobby of a
  two-storey multiplex, under a curved canopy with a marquee. A giant film
  reel on a pylon marks the plot from the street; a striped ticket and
  popcorn kiosk, poster stands and a leaning billboard line the plaza. Behind
  the plaza, an open-air cinema (screen, rising rows of seats, projector
  booth) sits on the left and a car park with a raised barrier on the right.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | The plot modelled with transformations: building hierarchy, reusable parts, handmade shapes | done |
| 2 | | |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| L | Display list off / on (compare the draw time with F3) |
| V | Show a magenta marker on the hand-computed canopy vertex |

## Sources and licences

We made every part ourselves. The benches, flower beds and park lamps are
`citylab::props` from the course SDK. No images or outside files are used.

---

# Phase 1 report · Build the Plot

## Plan of the plot

![Top view of the plot with the structures named](report/map.jpg)

```
z = -50  ┌─────────────────────────────────────────────────────────┐  (back)
         │ screen          ┌──────────────────────────┐   P  P    │
         │ ═════           │   auditorium block       │   car park │
         │ seats ▪▪▪▪▪▪▪   │   (16 m)                  │   ▭ │ ▭    │
         │ seats ▪▪▪▪▪▪▪   ├──────────────────────────┤   ▭ │ ▭    │
         │  (open-air)     │   lobby, 2 storeys (12 m) │   ▭ │ ▭    │
         │ projector ■     └──────╮ doors/canopy ╭────┘  barrier ╱ │
z ≈ -11  │═══════════════ plaza ══╡ red carpet ╞═════════════════│
         │   lawn island          ║            ║    lawn island    │
         │                  poster║            ║poster   kiosk ▣   │
         │   lawn island          ║            ║                   │
         │       film reel ◎      ║            ║    billboard ▱    │
         │  trees                 ║            ║            trees  │
z = +50  └───────────────────────── gate ─────────────────────────┘  (street)
       x = -40                                                 x = +40
```

The code: `src/Layout.*` (all positions, derived from `plot()`),
`src/Parts.*` (reusable parts and handmade shapes), `src/Building.cpp`
(the building hierarchy), `src/Site.cpp` (ground, kiosk, landmark, open-air
cinema, parking, plaza), `src/CinemaZone.cpp` (the zone, display list,
keys).

## Table 1: minimums

| Item | Required | In our plot | Where |
|---|---|---|---|
| Ground and paths | whole plot designed, no empty area > 20 × 20 m, paths to every main structure | lawn, paved plaza with bands and three lawn islands, red carpet gate → doors, gravel open-air area and asphalt car park, both opening onto the plaza | `drawGround` (Site.cpp) |
| Main structures | ≥ 3, each ≥ 8 parts, one ≥ 2 storeys or > 8 m | (1) cinema building: 2 storeys, 16.6 m, > 100 parts; (2) kiosk: 16 parts; (3) open-air cinema: screen 11 parts + booth 3 + 42 seats; (4) car park: 9 cars, booth, barrier | `drawBuilding`, `drawKiosk`, `drawOpenAirCinema`, `drawParking` |
| Landmark | ≥ 5 parts, ≥ 4 m, seen from the street | film reel on a pylon: plinth, gold ring, post, rim, 6 spokes, hub, 5 film frames with pictures (20 parts), 10.5 m high, near the gate | `drawLandmark` (Site.cpp) |
| Base transforms | T, R, S in many places; non-uniform S in ≥ 3 parts; a rotation about an axis other than y | `drawBlock` scales a unit cube by `glScalef(w, h, d)` for every wall, slab, column, screen and step; rotations about x (reel rim, marquee −12°, awning 25°, braces 22°, seat backs −10°, projector lens) and about z (reel spokes, film frames, barrier arm) | `Parts.cpp`, `Building.cpp`, `Site.cpp` |
| Rotation about a point | ≥ 2 parts, T(p)·R·T(−p) | the half-open entrance door (hinge on its left edge, Ry −70°); the raised car-park barrier (pivot at the post, Rz −70°) | `drawEntrance` (Building.cpp), `drawParking` (Site.cpp) |
| Reused geometry | ≥ 3 own geometries × ≥ 5 instances, placed by data or rule | `drawCinemaSeat` × 42 (nested loop over rows and seats), `drawWindow` × 18 (loop over bays), `drawTree` × 10, `drawPosterStand` × 6, `drawCar` × 9 (arrays in `Layout`) | `Parts.cpp`, `Layout.cpp` |
| Handmade shapes | ≥ 2 closed shapes, one with ≥ 10 faces | curved canopy (ring sector slab, 4·16 + 2 = 66 faces, `GL_QUAD_STRIP` + `GL_QUADS`); ramp wedge (5 faces, `GL_QUADS` + `GL_TRIANGLES`); also the popcorn bucket (bonus 4) | `drawArcCanopy`, `drawRampWedge`, `drawRevolvedMesh` |
| Hierarchy | 3 levels, ≥ 12 parts at the last level | building → storey → window: 18 windows and 22 pilasters at the last level; building → entrance → doors, steps, ramp, canopy, marquee | `drawBuilding` (Building.cpp) |

## The hierarchy

```
plot frame (set by the city)
└── building                    T_b = T(0, 0, −29)
    ├── podium, auditorium (fins, cornice, air handlers), lobby roof, blade sign
    ├── storey f (f = 0, 1)     T_f = T(0, 0.6 + 6f, 0)
    │   ├── volume, floor slab, 11 pilasters
    │   └── window w            T_w = T(−19.8 + 4.4w, 1.2, 17)
    │       └── pane, 2 jambs, head, mullion, transom, sill
    └── entrance                T_e = T(0, 0.6, 17)
        ├── door d              T(−2.85 + 1.9d, 0, 0.1)   (door 1: · T(p) · Ry(−70°) · T(−p))
        ├── 3 steps, ramp       T(7.2, −0.6, 0.5)
        ├── canopy              T(0, 4.2, −2.5)
        └── marquee             T(0, 4.65, 4.4) · Rx(−12°)
```

A window's matrix is the product of the matrices on its path from the root:
**M = T_b · T_f · T_w**. Each level is written only against its parent.
Parent-move test: change only `L.building` in `Layout.cpp`, here from
`x = 0` to `x = 8`. The podium, auditorium, storeys, windows, doors,
canopy, marquee and blade sign all move 8 m together; nothing else on the
plot changes.

| Before (x = 0) | After (x = 8, only T_b changed) |
|---|---|
| ![](report/move-before.jpg) | ![](report/move-after.jpg) |

## Math in code

**The open door** (Building.cpp, `drawEntrance`). In the door's own frame
the panel spans x ∈ [−0.9, 0.9] and the hinge is p = (−0.9, 0, 0):

```
M_door = T_b · T_e · T(x_d, 0, 0.1) · T(p) · Ry(−70°) · T(−p)
```

Read right to left on a vertex: T(−p) brings the hinge to the origin,
Ry(−70°) turns the leaf about the origin (negative, so it swings out
towards the street), T(p) takes the hinge back. The hinge is a fixed point:
T(p) · Ry · T(−p) · p = T(p) · Ry · 0 = T(p) · 0 = p.

**The barrier** (Site.cpp, `drawParking`). The arm lies along x, centred on
its origin; the pivot is its end at the post, p = (2.8, 0.06, 0):

```
M_arm = T(x_post − 2.8, 1, z_barrier) · T(p) · Rz(−70°) · T(−p)
```

The free end (−2.8, 0.06, 0) → T(−p) → (−5.6, 0, 0) → Rz(−70°) →
(−5.6 cos 70°, 5.6 sin 70°, 0) = (−1.92, 5.26, 0): the arm points up.

**The leaning billboard** (bonus 2). `multShearXByY(0.25)` multiplies the
current matrix by

```
| 1  0.25  0  0 |
| 0  1     0  0 |      x' = x + 0.25 y
| 0  0     1  0 |
| 0  0     0  1 |
```

stored column-major for `glMultMatrixf`:
`{1,0,0,0,  0.25,1,0,0,  0,0,1,0,  0,0,0,1}`.

## Hand calculation of a vertex

The canopy (`drawArcCanopy(2.5, 8, 55°, 0.45, 16)`) puts its vertices at
(r sin a, y, r cos a). Take the outer top corner at a = +55°:

```
v_local = (8 sin 55°, 0.45, 8 cos 55°) = (6.553, 0.450, 4.589)
T(0, 4.2, −2.5)  → (6.553, 4.650, 2.089)     canopy in the entrance frame
T_e = T(0, 0.6, 17) → (6.553, 5.250, 19.089)   entrance in the building frame
T_b = T(0, 0, −29)  → (6.553, 5.250, −9.911)   building in the plot frame
```

Press **V** at the plot: a magenta sphere is drawn at (6.553, 5.25, −9.911).
It sits exactly on the right front corner of the canopy, so the calculation
matches what OpenGL computes.

![The V marker on the canopy corner](report/marker-v.jpg)

## Order experiment

In `drawEntrance`, swap T(p) and T(−p) for the open door
(`T(−p) · Ry(−70°) · T(p)`). The point that stays fixed is now
−p = (0.9, 0, 0), the door's **right** edge, not its hinge:
T(−p) · Ry · T(p) · (0.9, 0, 0) = T(−p) · Ry · 0 = (0.9, 0, 0).
The free left edge (−0.9, 0, 0) → T(p) → (−1.8, 0, 0) → Ry(−70°) →
(−0.62, 0, −1.69) → T(−p) → (0.28, 0, −1.69): the door swings 1.69 m
**into** the lobby instead of out to the street, through its neighbour,
and disappears behind the glass. Matrix products do not commute; the order
decides which point stays fixed.

| Before: T(p) · R · T(−p), the door opens out | After: T(−p) · R · T(p), the door swings into the lobby |
|---|---|
| ![](report/order-before.jpg) | ![](report/order-after.jpg) |

## Bonus

1. **Display list (3).** `init()` records everything static once
   (`drawStaticScene`); `draw()` calls the list. **L** switches it off to
   compare the draw time with F3. Measured with `check` (three runs each,
   Intel Iris Plus): **with the list 3.15 / 3.17 / 3.23 ms**, **without it
   3.64 / 3.40 / 3.40 ms** per `draw()`, about 8 % faster with the list.
   The vertex count is the same either way (56 016 per frame): a display
   list saves the CPU from re-issuing every call, it does not draw less.
2. **Shear with `glMultMatrixf` (2).** The leaning billboard; the matrix is
   above.
3. **Recursive tree (3).** `drawBranch` draws one branch and calls itself
   twice at its tip, the children turned 180° apart about y, tilted 35°
   about z, 0.7 × as long and 0.65 × as thick. Depth 3: 1 + 2 + 4 + 8 = 15
   branches and 8 leaf clusters per tree; ≈ 1 200 vertices each, 10 trees.
4. **Surface of revolution (2).** The popcorn bucket on the kiosk:
   `makeRevolvedMesh` turns a profile (r, y) about y with our own
   Ry(φ) = [cos φ 0 sin φ; 0 1 0; −sin φ 0 cos φ], 14 steps, once in
   `init()`.

## Check

`py tools\citylab.py check team04` on plot CU-4: **0 failed, 0 warnings**.
Vertex budget 56 016 of 100 000; draw() ≈ 3.2 ms; 38 colliders; gate open;
every vertex inside the plot; push/pop and glBegin/glEnd balanced. `lint`:
no rule broken.

## Screenshots

From the gate at eye height, from above, and close to the landmark (taken
with the city's screenshot option at fixed camera positions):

![From the gate](report/gate-eye.jpg)

![From above](report/top.jpg)

![The film reel](report/reel-close.jpg)

## Contributions and tools

- **Arian Mohseni and Mohammad Hossein Fayyaz** worked together on every
  part of the project, on the same laptop: the idea and design of the plot,
  the code, the checks, the screenshots and this report. Both of us can
  explain any part of it.
- **Tools used:** Claude Code (Anthropic) as an AI coding assistant for the
  code, the report text and debugging.
- **Outside sources:** none besides the course SDK (`citylab::shapes`,
  `citylab::props`) and the phase document.
