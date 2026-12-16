# team14 · Swimming Pool — Aquatic Centre

| Name | Student ID | GitHub login |
|---|---|---|
| Mohammad Mahdi Haeri (محمد مهدی حائری) | 40131008 | MahdiHaeri |
| Seyed Ali Mohammad Dastan (سید علی محمد داستان) | 40131017 | seyedalida |

**Plot SP-6 · Sports & Leisure · 80 × 100 m · place `swimming-pool`.**

From the gate, the visitor walks into a paved plaza with a revolved fountain and a
leaning wave sign. A straight axis lined with lamps leads to the glass front of the
indoor **Aquatic Hall**, a 25 m, eight-lane competition pool under a barrel-vault roof
with a grandstand. Left of the axis, the **Locker & Changing Pavilion** serves the
**Leisure Pool**, with rows of sun loungers and umbrellas. On the right, the 10 m
**Diving Tower** stands over the 4.5 m deep **Diving Pool** and marks the plot from the
street. Behind it, the **Slide Tower** drops a three-piece slide into a splash pool,
next to a snack **Kiosk**. A cross promenade joins everything in front of the hall,
and a pump house and branching trees fill the back corners.

![Labelled site map](report/site-map.jpg)

## Phase 1 minimums (Table 1)

| Row | In our plot | Where |
|---|---|---|
| Ground & paths | The whole plot is designed: lawn cut around three sunken pools, teak decks, a two-tone plaza, a main axis, a cross promenade and branch paths to every structure, plus a hedge and glass fence. No uniform empty area is larger than 20 × 20 m. | `Grounds.cpp`: `drawGrounds`, `drawLawnWithHoles`, `drawDeckAround`, `drawPlaza`, `drawFence`; paths are data in `Layout.cpp` |
| Main structures (≥3, ≥8 parts, one >8 m / 2 floors) | **Aquatic Hall**: 14.1 m tall, podium, stairs, pool, 7 lane ropes, 16 starting blocks, grandstand with 60 seats, walls, vault, 18 window bays, tie beams. **Locker Pavilion**: 2 storeys (7.8 m), 9 windows, hinged door, canopy, 6 solar panels, showers. **Slide Tower**: 11.8 m, 4 columns, 2 decks, roof, 2 stair flights, 3 slide pieces with posts. The **Kiosk** is an extra structure. | `AquaticHall.cpp: drawAquaticHall`, `LockerPavilion.cpp: drawLockerPavilion`, `SlideTower.cpp: drawSlideTower, drawKiosk` |
| Landmark (≥5 parts, ≥4 m, visible from the street) | **Diving tower**: 2 pylons, 2 cross braces, 4 platforms (3/5/7.5/10 m) with blue edges and 8 railings, a ladder, a mast and a flag. It is 13.6 m to the flag top and sits straight in the view through the gate. | `DivingTower.cpp: drawDivingTower` |
| Basic transforms | `block()` stretches a unit cube with `glScalef(w, h, d)`; every wall, slab, lane rope, plank and panel uses it (hundreds of non-uniform parts). Rotations about axes other than y: slide pieces `Rx(pitch)`, solar panels `Rx(25°)`, kiosk awning `Rx(20°)`, lounger backrests and palm fronds `Rx`; hall tie beams, diving-tower braces and the palm trunk `Rz`. | `Primitives.cpp: block`, `SlideTower.cpp`, `LockerPavilion.cpp: drawSolarPanels`, `AquaticHall.cpp: drawRoof` |
| Rotation about a point (≥2) | 1) the pavilion door about its hinge, `p = (−0.6, 0, 0)`; 2) every lounger backrest about its hinge edge, `p = (0, 0, 0.375)`; 3) the kiosk awning about its back edge, `p = (0, 0, −0.8)`. Each has `T(p)`, `R` and `T(-p)` comments in the code. | `LockerPavilion.cpp: drawEntrance`, `Furniture.cpp: sunLounger`, `SlideTower.cpp: drawKioskAwning` |
| Reuse (3 own geometries × ≥5) | `sunLounger` × 13 (rule: two rows, `x = first + 3i`, varied backrest angle), `beachUmbrella` × 9 (data array, each with its own heading and scale), `palmTree` × 12 (loop along the edges, scale and heading by rule), `startingBlock` × 16, `spectatorSeat` × 60, `windowBay` × 27, `branchingTree` × 6 | `Furniture.cpp`; instances in `Layout.cpp: buildLayout`, drawn by `Landscape.cpp`, `AquaticHall.cpp` |
| Hand-built shapes (≥2, one ≥10 faces) | `vaultRoof`: closed barrel-vault shell, **50 faces** (12 segments × 4 + 2). `steppedPrism`: closed flight of steps, 4n + 2 faces (22 for the hall stairs, 50 for each slide-tower flight). `wedgePrism`: 6 faces (starting blocks, kiosk awning). Also `archInfill` (glass gable fan) and `revolvedSurface`. Every face is counter-clockwise from outside, with `glNormal3f(0,1,0)` before `glBegin`. | `CustomShapes.cpp` |
| Hierarchy (3 levels, ≥12 leaves) | Hall → Grandstand → Row (3) → Seat (**60 leaves**); also Hall → Façade → Window bay (18 leaves) | `AquaticHall.cpp: drawGrandstand, drawSeatRow, drawFrontFacade` |

`check`: **PASS, 0 failed, 0 warnings**. 58 772 of 100 000 vertices; `draw()` ≈ 1.7 ms;
every vertex is inside the plot; the gate is open; 26 colliders.

## Hierarchy: the hall's coordinate tree

```text
plot frame (set by the city before draw)
└── hall            T_h = T(0, 0, −D + 19) · Ry(hall.yaw)        site.hall (Layout.cpp)
    ├── podium, stairs, indoor pool, walls        (in the hall frame)
    ├── roof        T(0, 9.6, 0) → vaultRoof, archInfill ×2, tie beams Rz(±10.8°)
    ├── façade      T_f = T(0, 1.6, 14.8)
    │   └── window bay b, b = 0…9 (lower & upper)   T(x_b, 0 | 4, 0)   18 leaves
    └── grandstand  T_g = T(0, 1.6, −11.6)    steppedPrism(3, 0.45, 1.0)
        └── row r, r = 0…2        T_r = T(0, 0.45(r+1), −(r+0.5))
            └── seat s, s = 0…19  T_s = T(0.7(s − 9.5), 0, 0)    60 leaves
```

A seat's matrix is `M = T_h · T_g · T_r · T_s`. Each level is defined only relative to
its parent, and the non-uniform scales are applied only at the leaves (`block()`).
**Test:** we changed only `site.hall` (moved it to x = −4 and turned it by 10°). Every
part moved and turned with it, and the colliders followed, because they come from the
same `Placement`:

![The hall moved and turned by changing only its placement](report/hierarchy-moved.jpg)

## Math in code

The kiosk awning (`SlideTower.cpp: drawKioskAwning`, a `wedgePrism`) is placed by

```text
M = T(K) · Ry(−20°) · T(A) · T(p) · Rx(20°) · T(−p)
K = (14, 0, −1)       kiosk position in the plot (site.kiosk)
Ry(−20°)              kiosk heading, turns its counter towards the main axis
A = (0, 2.45, 2.8)    centre of the awning in the kiosk frame
p = (0, 0, −0.8)      hinge: the awning's back edge, in the awning's own frame
```

Reading from right to left: `T(−p)` moves the hinge to the origin, `Rx(20°)` drops the
front edge, and `T(p)` puts the hinge back, so the back edge stays on the wall. `T(A)`
then places the awning on the kiosk, and `T(K)·Ry` place the kiosk in the plot. The
product is

```text
    | 0.93969  −0.11698  −0.32139  13.05884 |
M = | 0        0.93969   −0.34202   2.17638 |
    | 0.34202   0.32139   0.88302   1.58580 |
    | 0         0         0         1       |
```

### One vertex by hand

The front-right bottom corner of the wedge, `v = (2.5, 0, 0.8)`:

```text
T(−p) v            = (2.5,  0,        1.6)
Rx(20°)            : y' = 0·cos20 − 1.6·sin20 = −0.54723
                     z' = 0·sin20 + 1.6·cos20 =  1.50351
                   = (2.5, −0.54723,  1.50351)
T(p)               = (2.5, −0.54723,  0.70351)
T(A)               = (2.5,  1.90277,  3.50351)
Ry(−20°)           : x' =  2.5·cos20 − 3.50351·sin20 = 1.15095
                     z' =  2.5·sin20 + 3.50351·cos20 = 4.14726
                   = (1.15095, 1.90277, 4.14726)
T(K)               = (15.15095, 1.90277, 3.14726)
```

`MyZone.cpp` draws a small orange sphere at the hand-computed point
`kHandComputedVertex = (15.151, 1.903, 3.147)` (key **M**). It sits exactly on the
awning corner:

![Marker on the awning corner](report/order-before.jpg)

### Order experiment

Key **O** swaps `T(p)` and `R`: `T(A) · Rx(20°) · T(p) · T(−p)`. The two translations are
now next to each other and cancel, so the awning turns about its **centre** instead of
its hinge. Its back edge leaves the wall and lifts, and the corner moves to
`(15.134, 2.176, 3.193)`, off the marker:

| Correct `T(p)·R·T(−p)` | Swapped `R·T(p)·T(−p)` |
|---|---|
| ![before](report/order-before.jpg) | ![after](report/order-after.jpg) |

## Bonus

1. **Display list (3).** All static geometry is compiled once in `init()`
   (`MyZone.cpp`, `glNewList(staticScene_)` around `drawStaticScene`). `draw()` only
   calls the list and draws the awning and marker. Key **L** switches to immediate mode
   for comparison. On our macOS test machine, `check` measured 1.70 ms with the list and
   1.66 ms without. This driver reports that it *cannot measure display lists*, so
   there is no measurable gain here. The vertex count is the same either way (58 772).
2. **Custom matrix with `glMultMatrixf` (2).** The wave sign at the plaza leans with the
   shear `x' = x + 0.35·y` (`Bonus.cpp: drawWaveSign`). OpenGL stores the matrix
   column-major, so the shear factor (row 0, column 1) is **index 4** of the array:
   ```text
   | 1  0.35  0  0 |      GLfloat m[16] = {1,0,0,0,  0.35,1,0,0,  0,0,1,0,  0,0,0,1};
   | 0  1     0  0 |                       col 0     col 1       col 2     col 3
   | 0  0     1  0 |
   | 0  0     0  1 |
   ```
3. **Recursive tree (3).** `Furniture.cpp: branchingTree / branch`. Each branch draws a
   cylinder, moves to its tip and draws three children in its own frame
   (`Ry(120k + 25d) · Rz(32°)`, length × 0.68). Recursion depth 3 gives 1 + 3 + 9 + 27 =
   40 branches and 27 leaf clusters: 40 × 30 + 27 × 36 = **2 172 vertices per tree**, or
   13 032 for the six trees.
4. **Surface of revolution (2).** The plaza fountain (`Bonus.cpp: drawFountain`) turns a
   14-point profile about y in 24 steps. Every vertex is computed by the `Ry` matrix
   written out in `CustomShapes.cpp: rotateProfilePoint`.

## Views

| Gate at eye level (1.7 m) | From above |
|---|---|
| ![gate](report/gate.jpg) | ![top](report/top.jpg) |
| **Landmark: the diving tower** | **Inside the Aquatic Hall** |
| ![landmark](report/landmark.jpg) | ![hall](report/hall.jpg) |

## Code structure

| File | What |
|---|---|
| `Layout.h/.cpp` | `Placement`, `SiteLayout`: every position, heading and size as data, computed once from `ctx.plot()` |
| `Palette.h`, `Primitives.h/.cpp` | named colours; `block`, `patch`, `railing`, `ladder`, transparency |
| `CustomShapes.h/.cpp` | vertex-by-vertex shapes |
| `Furniture.h/.cpp` | reusable objects |
| `Grounds`, `AquaticHall`, `Pools`, `DivingTower`, `LockerPavilion`, `SlideTower`, `Landscape`, `Bonus` | one file per area or structure |
| `Colliders.cpp` | 26 colliders from the same layout data |
| `Scene.cpp`, `MyZone.cpp` | the static scene and the zone (`init` / `draw` / keys) |

## Keys

| Key | What it does |
|---|---|
| M | show or hide the hand-computed vertex marker |
| O | swap `T(p)` and `R` on the kiosk awning (order experiment) |
| L | display list on or off (compare in F3) |
| F8 | reset everything above |

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | The static aquatic centre | done |
| 2 | | |
| 3 | | |

## Contributions

- **Mohammad Mahdi Haeri:** team folder and zone setup, layout data, palette and primitives,
  hand-built shapes, the Aquatic Hall and its hierarchy, grounds, colliders, display
  list, math-in-code section.
- **Seyed Ali Mohammad Dastan:** outdoor pools, diving tower, locker pavilion, slide
  tower and kiosk (awning pivot and order experiment), reusable furniture and the
  recursive tree, fountain and shear sign, screenshots.

## Sources and licences

No external images, models or code. The `props::` lamps, benches and flower beds come
from the CityLab SDK. Every image in `report/` is a screenshot of our own plot.
