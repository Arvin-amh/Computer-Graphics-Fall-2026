# team12 · Football Stadium

Amirabbas Entezari (40231006) and Mahan Zavari (40231027) are building a football stadium on CityLab's double plot SP-1 + SP-2 (160 × 100 m). The red-and-white Allianz Arena-inspired shell wraps an open pitch and two seating tiers. The street entrance has a شهر فرش billboard on the left and ticket windows on the right. From there, a paved approach leads to the spectator portal. A football monument marks the plaza. The east side has a walk-in fan shop with three jersey designs, a scarf, caps and a display ball, plus a parking lot with 12 marked spaces.

## Setup

Install Visual Studio Community with Desktop development with C++, the Windows SDK and CMake tools, and Python 3.8 or newer. From the repository root, run:

```powershell
python tools/citylab.py doctor
python tools/citylab.py run team12
python tools/citylab.py lint team12
python tools/citylab.py check team12
```

If PowerShell cannot resolve `python`, use `py`, `python3`, or the full path to your installed Python. With uv, use `uv python list --only-installed` to locate the executable. The [root setup guide](../../README.md#setup-method-1-visual-studio-windows-recommended) covers fresh installations.

The checker writes a JSON report and four screenshots under `build/check/`.

## Phase 1 report

The [Phase 1 handout](../../docs/phases/phase1-build-the-plot.pdf) defines the requirements below. The [architecture note](ARCHITECTURE.md) records dimensions, paths and implementation checkpoints. The latest CityLab check passed with 90,545 of 100,000 vertices, an open 10 m gate, and zero failures or warnings. The lint check also passed.

![Labeled plot plan showing the stadium, gate, ticket booth, billboard, monument, fan shop, and 12-space parking lot](report/plot-plan.png)

| Phase 1 minimum | Current scene | Implementation |
| --- | --- | --- |
| Ground and paths | Ground covers 160 × 100 m. Paved routes reach the stadium, booth, fan shop and parking lot. The 20 × 20 m empty-area limit still needs verification. | [`drawLandscape`](src/Landscape.cpp), [`makeStadiumLayout`](src/StadiumLayout.cpp) |
| Four main structures with at least eight components each, one taller than 8 m or with two storeys | Three buildings are modeled. The 24 m stadium has more than eight components. The booth has 26 pieces, and the fan shop includes walls, roof, fascia, display bays, merchandise and an interior counter. A fourth main structure remains outstanding. | [`StadiumZone::draw`](src/MyZone.cpp), [`drawTicketOffice` and `drawFanShop`](src/Facilities.cpp) |
| Street-visible landmark at least 4 m tall, with at least five components | The football sits at a center height of 4.21 m above the plot on a five-piece plinth. | [`drawMonument`](src/Landscape.cpp) |
| Translation, rotation and scaling, including at least three nonuniformly scaled parts and a non-Y rotation | Roof supports use separate width, height and length scale factors on every beam. The entrance canopy rotates about X and the football rotates about Z. | [`drawStadiumRoof`](src/Roof.cpp), [`drawMonument`](src/Landscape.cpp) |
| Two rotations about off-center pivots | One implemented. The entrance canopy tilts 12° about its hinge at stadium-local (0, 4.8, 37.6) m. | [`drawStadiumRoof`](src/Roof.cpp) |
| Three reusable models with at least five placements each | 24 trees, 11 lamps, five benches and eight bollards share their respective models. `drawObjects` applies placement, yaw and scale from the layout data. | [`makeGrounds` and `drawObjects`](src/Landscape.cpp) |
| Two closed hand-built meshes, one with at least ten faces | The football has 32 polygon panels, and each façade cushion has 12 polygon faces. Both are triangulated for drawing. | [`buildFootball`](src/Landscape.cpp), [`addCushion`](src/Architecture.cpp) |
| Three nested frames and at least 12 leaf components | Stadium → section → row → seat. The eight sections share 3,116 seat leaves. | [`StadiumZone::draw`](src/MyZone.cpp), [`drawSeatingBowl`](src/SeatingBowl.cpp) |

### Math in code

The football in [`drawMonument`](src/Landscape.cpp) uses the following model matrix for the assigned plot. OpenGL post-multiplies the current matrix, so a column vertex passes through the rightmost operation first.

```text
M = T(15, 0.02, 40) · S(1, 1, 1) · T(0, 4.19, 0) · Rz(18°) · S(0.75, 0.75, 0.75)
```

The inner scale sets the ball size, the Z rotation tilts its panels, and the inner translation raises the ball above the plinth. The outer scale adapts the monument's width and depth to the plot and equals the identity on SP-1 + SP-2. The outer translation places the monument beside the entrance.

Let φ = (1 + √5) / 2. In [`buildFootball`](src/Landscape.cpp), truncating one third of the way from (0, −1, φ) to (0, 1, φ) gives the panel vertex **v = (0, −1/3, φ, 1)**. Applying the five factors from right to left gives the following coordinates in metres.

| Operation | Position (x, y, z) |
| --- | --- |
| Scale by 0.75 | (0, −0.250000, 1.213525) |
| Rotate 18° about Z | (0.25 sin 18°, −0.25 cos 18°, 1.213525) = (0.077254, −0.237764, 1.213525) |
| Raise by 4.19 m | (0.077254, 3.952236, 1.213525) |
| Apply the unit monument scale | (0.077254, 3.952236, 1.213525) |
| Translate to plot coordinates | **(15.077254, 3.972236, 41.213525)** |

The experiment draws a pink sphere of radius 0.075 m at that plot coordinate in both captures. In the first capture it sits on the calculated panel corner. In the second, swapping the calls to `glTranslatef(0, 4.19, 0)` and `glRotatef(18, 0, 0, 1)` rotates the upward displacement as well, moving the vertex to **(13.782473, 3.767163, 41.213525)**. The sphere stays fixed at the original position. Both captures use the same camera. The two variants were built in a temporary copy for the report.

| Original order, T · R | Swapped order, R · T |
| --- | --- |
| ![Pink sphere on the computed football panel corner](report/transform-original.png) | ![Football shifted left of its original plot-local marker](report/transform-swapped.png) |

### Coordinate frames

```text
Plot
└── Stadium   T(stadiumCenter) · Ry(stadiumYawDegrees)
    └── Section   T(section.origin)
        └── Row   T(row.origin), relative to the section
            └── Seat   T(seat.position) · Ry(seat.yawDegrees), relative to the row
```

Each seat inherits the stadium, section and row transforms. The stadium transform in [`MyZone.cpp`](src/MyZone.cpp) also parents the roof, façade and pitch, so changing that drawing transform carries the whole stadium with it. [`drawSeatingBowl`](src/SeatingBowl.cpp) applies the three local seating frames and restores each parent frame on exit.

### Scene screenshots

| Gate at visitor eye height | Aerial overview | Football monument |
| --- | --- | --- |
| ![View from the street into the gate, with the billboard on the left and the ticket booth on the right](report/gate.png) | ![Aerial view of the stadium, plaza and paved approaches](report/aerial.png) | ![Close view of the football and its plinth](report/landmark.png) |

![Street-facing شهر فرش billboard on two steel posts](report/billboard.png)

| Fan shop | Parking lot |
| --- | --- |
| ![Fan shop with an open entry between jersey and merchandise displays](report/fan-shop.png) | ![Overhead view of the 12 marked stalls and central aisle](report/parking.png) |

The scene and experiment images use CityLab's screenshot command with fixed camera poses. In the interactive viewer, **F12** saves the current view.

## Review benchmarks

The roof uses 48 angular slices in its closed profile. The bowl uses fewer tread slices while retaining all 3,116 seat placements, aisle and tunnel cuts, and the original stair meshes. The façade cushions retain their original front facets and use a flat rear cap. The backing is one closed ring. Tree crowns use six slices, and the roof lettering combines adjacent painted cells.

| Release build | Checker vertices | Headroom | Mean draw time | Range of run averages |
|---|---:|---:|---:|---:|
| Before review fixes | 97,676 | 2,324 | 0.643 ms | 0.624–0.657 ms |
| Geometry changes with immediate rendering | 87,644 | 12,356 | 0.576 ms | 0.570–0.588 ms |
| Geometry changes with display lists | 87,644 | 12,356 | 0.320 ms | 0.002–0.559 ms |

Each row uses three CityLab checker runs on the same Windows MSVC/Ninja Release build configuration and RTX 3060 Laptop GPU. CityLab measures CPU time in `draw()`. Mean CPU draw time fell by about 50% from the local baseline, with substantial run-to-run variation after caching. All nine runs passed the 6 ms performance threshold. The course review measured 16.63 ms on its own setup. Geometry changes saved 10,032 vertices (10.3%). The review's proposed 85,000-vertex target remains 2,644 vertices away.

[`StadiumZone::init`](src/MyZone.cpp) compiles the static grounds, façade, roof, signs, bowl, interior decorations and pitch. [`DisplayList`](src/Geometry.h) calls each list under the same modelview transforms as immediate rendering and falls back to direct drawing if allocation fails. The dynamic materials and lights are applied at draw time in [`Architecture.cpp`](src/Architecture.cpp), [`Roof.cpp`](src/Roof.cpp) and [`MyZone.cpp`](src/MyZone.cpp). CityLab's feedback checker counts 87,644 vertices with either rendering path.

For future work, use a `team12` branch on the fork following the [course workflow](../../docs/workflow.md#once-per-team).

## Sources and licences

Amirabbas built the stadium shell, roof, seating and grounds. Mahan implemented the pitch, goals, equipment and ticket booth. The [architecture note](ARCHITECTURE.md) records the remaining ownership and stages.

The project uses CityLab's template and SDK. Allianz Arena, Munich is the architectural reference. The ticket office sign uses Vazirmatn, and the billboard uses the supplied شهر فرش artwork. [Allianz Arena interior reference](https://allianz-arena.com/de/galleries/2018/bauarbeiten-sommer-2018_3) · [Bundled font licence](../../tools/staff/fonts/README.md) · [Billboard artwork](assets/shahr-farsh-billboard.png)

Codex assisted with bootstrapping, selected geometry, the ticket booth, entrance billboard, fan shop and parking lot, CityLab validation, and the Phase 1 report and transform captures.
