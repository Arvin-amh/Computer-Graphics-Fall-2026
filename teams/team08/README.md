# team08 · Shopping Mall

This folder belongs to our team alone. Nothing outside `teams/team08/` is changed.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Roza Ganjipour | 40131040 | rozagp |
| Bardia Sabagh | 40131411 | bardia1122 |

## Place

- Plot: **CO-2** (commercial district, 80 × 100 m, gate on +z)
- Place from `city/places.json`: `shopping-mall` (مرکز خرید)
- The idea in one paragraph: a modern shopping centre seen down one main axis.
  From the street gate a stone boulevard lined with trees and lamps leads
  past a round fountain plaza to the three-storey glass mall, with its shop
  signs on the ground floor and an entrance under a curved glass canopy. A
  glass dome on the mall roof is the landmark you see from the street. On the
  left, a driveway with a boom gate runs to a two-deck parking garage with a
  ramp; on the right is a food court with a vaulted roof, an awning and a
  terrace of tables and parasols. Gardens with trees fill the back corners.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Mall with glass dome, food court, parking garage, boulevard, fountain plaza, gardens | done |
| 2 | | |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| O | order experiment: swaps R and T(p) of the garage barrier boom |
| V | shows the hand-computed awning vertex as a magenta sphere |

## Code map

| File | What it holds |
|---|---|
| `src/MallZone.cpp` | the zone: `init()` builds the dome mesh and the display list, adds colliders; `draw()` calls the list and the barrier |
| `src/Layout.h`, `src/Layout.cpp` | **state**: every position, angle and size as data (`SiteLayout`, `Placement`, `CarSlot`), derived from `ctx.plot()` |
| `src/CustomShapes.*` | hand-made shapes: `wedge`, `barrelVault`, `RevolvedDome` (surface of revolution) |
| `src/Parts.*` | reusable objects: tree, car, table set, lamp post, planter, facade bay, entrance bay |
| `src/Buildings.*` | the mall (hierarchy), the dome landmark, the food court, the garage, the barrier, building colliders |
| `src/Site.*` | ground, lawns, paths, driveway, terrace, fountain, street furniture, site colliders |

Drawing functions only draw in their own local frame; where an object
stands is data in `SiteLayout`. Plot sizes are read from `ctx.plot()`
(`halfWidth = plot.width / 2`, `halfDepth = plot.depth / 2`), never written as 40 or 50.

## Site plan

![Site plan with the name of every part](report/site-plan.jpg)

## Minimums (Table 1)

| Item | Our plot | Where |
|---|---|---|
| Ground and paths | whole plot designed: paving, 7 lawns, boulevard with inlays, mall plaza, fountain plaza, cross path, driveway with zebra crossing, wooden terrace. No plain area above 20 × 20 m (garage decks have painted bays and cars, the mall roof has the dome, skylights and AC units). Paths join the gate to the mall, the garage and the food court | `Site.cpp` `drawGround()`, `Layout.cpp` (lawns) |
| Main structures | 3: **mall** (3 floors, 13.5 m, 28 m with the dome; > 60 parts), **food court** (walls, 6 glass bays, roof slab, 3 vaults, awning, name board, 6 planters), **parking garage** (2 decks + ground, 15 columns, slabs, parapets, ramp, painted bays, 26 cars, lift tower 9.6 m) | `Buildings.cpp` `drawMall()`, `drawFoodCourt()`, `drawGarage()` |
| Landmark | the glass dome on the mall roof: plinth, drum, 12 pilasters, gilded ring, glass dome, lantern, lantern cap, spire (19 parts), top at 28 m, seen from the gate | `Buildings.cpp` `drawDomeLandmark()` |
| Basic transforms | translate, rotate and scale everywhere. Non-uniform scale: `scaledBox()` (`glScalef(w, h, d)` of a unit box, used for walls, slabs, glass, signs...), tree crowns `S(1, 1.3, 1)`, entrance canopy `S(1, 0.35, 1)`, awning `S(21, 0.3, 2.2)`, lantern cap. Rotations about axes other than y: awning `Rx(15°)`, barrier boom `Rz(70°)`, car wheels `Rz(90°)`, fountain bowl `Rx(180°)` | `Parts.cpp`, `Buildings.cpp`, `Site.cpp` |
| Rotation about a point | 3: mall door leaf about its hinge, garage barrier boom about its pivot, food-court awning about its top back edge; each marked `// T(p)`, `// R`, `// T(-p)` | `Parts.cpp` `drawEntranceBay()`, `Buildings.cpp` `drawBarrier()` and `drawFoodCourtBuilding()` |
| Reuse | `drawTree` ×32 (rows by a rule + array), `drawCar` ×26 (row data), `drawTableSet` ×6 (3 × 2 grid, yaw by index), `drawLampPost` ×10 (loop over z), `drawFacadeBay` ×52, `drawPlanter` ×6. Trees vary in scale and yaw; cars and side bays are turned | `Layout.cpp`, `Parts.cpp`, `Site.cpp` `drawEach()` |
| Hand-made shapes | `wedge` (closed prism, 5 faces: garage ramp, awning) and `barrelVault` (closed, 12 curved faces + base + 2 × 12 cap triangles = 37 faces: 3 food-court roof vaults, mall entrance canopy) | `CustomShapes.cpp` |
| Hierarchy | mall → floor (×3) → facade bays (16 per floor: 8 front, 4 + 4 on the sides), plus the roof frame → dome | `Buildings.cpp` `drawMall()`, `drawMallFloor()` |

Vertex budget: 77 742 of 100 000 per frame (`check`).

## Hierarchy (section 6)

```text
Plot frame
└── Mall frame               M_mall  = T(0, 0, -30) · Ry(0°)
    ├── Shell (body, roof slab, parapets, AC units, skylights)
    ├── Floor f frame        M_floor = T(0, 4.5·f, 0)          f = 0, 1, 2
    │   ├── Slab band                                            (f > 0)
    │   ├── Front bay b      M_bay   = T(-21 + 6·b, 0, 13.7)    b = 0..7
    │   │   └── mullions, glass, sign band  (or entrance doors on f = 0, b = 3, 4)
    │   ├── Left bay  s      M_bay   = T(-23.7, 0, -10.5 + 7·s) · Ry(-90°)
    │   └── Right bay s      M_bay   = T( 23.7, 0, -10.5 + 7·s) · Ry(+90°)
    ├── Entrance canopy      T(0, 4.6, 17) · Ry(90°) · S(1, 0.35, 1)
    └── Roof frame           T(0, 14, 0)
        └── Dome landmark: plinth, drum, pilasters, ring, dome, lantern, cap, spire
```

Each frame is defined only relative to its parent. The parent test: change
`mall` in `Layout.cpp` (for example `mall.x = 5` or `mall.yaw = 10`) and the
floors, bays, canopy and dome all move with it.

## Math in Code

The food-court awning (`Buildings.cpp`, `drawFoodCourtBuilding()`) is a unit
wedge, scaled, then tilted down about its hinge (the top back edge where it
meets the wall), then placed in the food-court frame:

```text
M = T(27, 0, 6) · T(0, 3.4, 8.1) · T(p) · Rx(15°) · T(-p) · S(21, 0.3, 2.2),    p = (0, 0.3, -1.1)
```

| Factor | Role | Code |
|---|---|---|
| `S(21, 0.3, 2.2)` | stretches the unit wedge to 21 m wide, 0.3 m thick, 2.2 m deep (non-uniform scale) | `glScalef(kAwningWidth, kAwningThickness, kAwningDepth)` |
| `T(-p)` | moves the hinge to the origin | `glTranslatef(0, -t, d/2)` |
| `Rx(15°)` | tilts the awning down by 15° | `glRotatef(kAwningTiltDegrees, 1, 0, 0)` |
| `T(p)` | puts the hinge back; it has not moved | `glTranslatef(0, t, -d/2)` |
| `T(0, 3.4, 8.1)` | the awning frame: 3.4 m up, its centre 1.1 m in front of the glass (z = 7 + 1.1) | `glTranslatef(0, kAwningY, D/2 + d/2)` |
| `T(27, 0, 6)` | the food-court frame in the plot (`layout.foodCourt`) | `glTranslatef(fc.x, fc.y, fc.z)` |

With `c = cos 15° = 0.9659`, `s = sin 15° = 0.2588`:

```text
        | 1  0   0  0 |
Rx(15°)=| 0  c  -s  0 |        M = | 21   0       0       27      |
        | 0  s   c  0 |            |  0   0.2898 -0.5694   3.1255 |
        | 0  0   0  1 |            |  0   0.0776  2.1250  13.9849 |
                                   |  0   0       0        1      |
```

### A vertex by hand

Vertex A of the unit wedge, the front bottom-left corner, is `(-0.5, 0, 0.5)`.

| Step | Result |
|---|---|
| `S(21, 0.3, 2.2)` | (−10.5, 0, 1.1) |
| `T(-p)` = T(0, −0.3, 1.1) | (−10.5, −0.3, 2.2) |
| `Rx(15°)`: y' = y·c − z·s, z' = y·s + z·c | y' = −0.2898 − 0.5694 = −0.8592; z' = −0.0776 + 2.1250 = 2.0474 → (−10.5, −0.8592, 2.0474) |
| `T(p)` = T(0, 0.3, −1.1) | (−10.5, −0.5592, 0.9474) |
| `T(0, 3.4, 8.1)` | (−10.5, 2.8408, 9.0474) |
| `T(27, 0, 6)` | **(16.5, 2.841, 15.047)** |

`MallZone.cpp` draws a small sphere at these hand-computed numbers (key
**V**), and at start-up it also logs the same product computed with glm:
`awning vertex by glm: (16.5, 2.84082, 15.0474), by hand: (16.5, 2.841, 15.047)`.
The sphere sits exactly on the corner of the awning:

![The sphere on the computed vertex](report/vertex-check.jpg)

## Order experiment

The garage barrier boom (`Buildings.cpp`, `drawBarrier()`, key **O**). In the
boom's frame the hinge is `p = (-L/2, 0, 0)`.

- Correct: `T(boom) · T(p) · Rz(70°) · T(-p)`. The boom turns about the hinge on the post.
- Swapped: `T(boom) · Rz(70°) · T(p) · T(-p)`. Now `T(p) · T(-p) = I`, so this is
  `T(boom) · Rz(70°)`: the boom turns about its own centre. Its left half
  swings down into the ground, and it is no longer attached to the post.

| Before (correct) | After (R and T(p) swapped) |
|---|---|
| ![before](report/order-before.jpg) | ![after](report/order-after.jpg) |

## Bonus: surface of revolution

`RevolvedDome::build()` in `CustomShapes.cpp`: a quarter ellipse profile
`(R cos φ, H sin φ, 0)`, φ from 0 to 90° in 12 stacks, is turned about y in
32 slices. Every vertex and normal is computed with the matrix `Ry(θ)`
written out (`glm::mat3` with the columns of Ry), once in `init()`. That gives
13 × 33 = 429 vertices, drawn with `GL_QUAD_STRIP` bands and a closing fan.
The same mesh is reused 3 times: the main dome, the gilded lantern cap
(scaled small) and the fountain bowl (turned 180° about x and flattened).

## Pictures

| | |
|---|---|
| ![From the gate, at eye height](report/gate.jpg) | ![From above](report/aerial.jpg) |
| ![The landmark close up](report/landmark.jpg) | ![Fountain plaza](report/fountain-plaza.jpg) |
| ![Food court and terrace](report/food-court.jpg) | ![Inside the garage](report/garage.jpg) |
| ![Entrance door turned about its hinge](report/entrance-door.jpg) | |

## Check

`python3 tools/citylab.py check team08`: PASS, 0 failures. Vertex budget
77 742 / 100 000, every vertex inside the plot, the gate is open, OpenGL
usage balanced, 76 colliders. The draw-time line must be measured on our own
computers (the run used for these pictures had no graphics card).

## Contributions, sources and AI tools

The work was split in two halves of about the same size; each member
committed their own half.

- **Roza Ganjipour**: the site and the building blocks.
  - `team.json`, `assets/`
  - `Layout.h/.cpp`: the site layout as data (positions, sizes, lawns, tree
    rows and groves, lamps, benches, terrace grid, parking spaces)
  - `CustomShapes.h/.cpp`: the hand-made `wedge` and `barrelVault`, and the
    surface of revolution `RevolvedDome` (bonus)
  - `Parts.h/.cpp`: the reusable tree, car, table set, lamp post, planter,
    facade bay, and the entrance bay with the door turned about its hinge
  - `Site.h/.cpp`: ground, lawns, paths, driveway, terrace, fountain and the
    site colliders
- **Bardia Sabagh**: the buildings, the zone and the report.
  - `Buildings.h/.cpp`: the mall and its hierarchy, the dome landmark, the
    food court with its awning, the parking garage, the barrier (order
    experiment) and the building colliders
  - `MallZone.cpp`: the zone (display list, keys, vertex check)
  - `README.md` and `report/`: this report, the hand calculation and the
    screenshots
- AI tools: Claude (Anthropic) helped draft code and the report text.
- Sources and licences: no external images or files; all geometry is our
  own code using the CityLab SDK. The benches and flower beds are the city's
  `props::bench()` and `props::flowerBed()`.
