# team26 - Wind Farm - Phase 1

A static C++17 scene built with classic OpenGL for CityLab.

## Team and assignment

- Team ID: `team26`
- Theme: Wind Farm / مزرعه‌ی بادی
- Assigned plot: `EN-2` ([CityLab layout](../../city/layout.json))

| Member | Name | Student ID | GitHub |
|---|---|---|---|
| 1 | Mobin Kabiri | 40131037 | Mobin-Kabiri |
| 2 | Hossein Goodarzi | 40131041 | amoogoodarz |

We split the work about evenly, and both of us can explain the whole plot. Hossein spent more time on the main site: the ground and paths, the buildings, the turbines, and the calculations in this report. Mobin spent more time on the extra parts: the display list, the leaning sculpture, the recursive trees, the energy tanks, and the night lamps.


## Plot idea

A compact wind-energy demonstration and service site. Five turbines make the theme visible from the street, and the tallest one stands on the entrance axis as the landmark. A two-storey operations building and a visitor centre frame the public approach; a maintenance garage and a substation sit behind them. Cross roads connect the gate to every building and turbine. Two exhibits at eye level bring the theme down to human scale: a real-size blade section and a tilted solar demonstrator. Pale turbines, teal accents, dark roads, light paving, trees and lamps match the modern, bright look of the city. The turbines are scaled to the 40 m height limit of the plot, not to a real utility-scale farm.

## Plan and scale

The plot frame has `+x` to the right when viewed from the street, `+y` up and `+z` towards the gate. The origin is the plot centre on the ground. `init()` reads half-width, half-depth and gate width from `ctx.plot()`, so no plot edge is hard-coded in the geometry.

```text
                         -z / BACK
       -x                                      +x
        +---------------------------------------+
        |===== rear cross road (z=-46) =========|
        |   T4                          T5      |
        | |   tree          tree              | |
        |===== cross road (z=-24) ==============|
        |   T2                          T3      |
        |        tree   T1   tree               |
        |              landmark                 |
        |===== cross road (z=-2) ===============|
        | | GARAGE      ||     SUBSTATION     | |
        | | tanks       ||     solar exhibit    |
        |===== cross road (z=20) ===============|
        | | OPERATIONS  ||     VISITORS       | |
        | | sculpture   ||     blade exhibit    |
        |===== front cross road (z=42) =========|
        |                ||                     |
        +----------------  ---------------------+
                     clear 10 m gate
                       +z / STREET

        || entrance axis;  | outer service roads
        paved spurs connect every structure
```

![Overhead view of EN-2 with the gate at the bottom, four support structures in front and five turbines behind](report/overhead.png)

![Oblique aerial view of the wind farm at night](report/aerial.jpg)

Standard 80 x 100 m plot, positions of the roots (they are the results of layout rules in `init()`, not numbers baked into geometry):

| Object | Root position (x, y, z) |
|---|---|
| Operations building | (-22.4, 0, 31) |
| Visitor centre | (22.4, 0, 31) |
| Maintenance garage | (-22.4, 0, 6) |
| Substation | (22.4, 0, 6) |
| Landmark turbine T1 | (0, 0, -12) |
| Turbines T2, T3 | (+/-24.8, 0, -18) |
| Turbines T4, T5 | (+/-24.8, 0, -37) |
| Blade exhibit | (12, 0, 31) |
| Wind sculpture (bonus) | (-12, 0, 31) |
| Solar demonstrator | (12, 1.4, 9) |
| Energy tanks (bonus) | (-11, 0, 4) and (-11, 0, 11.5) |
| Recursive trees (bonus) | (+/-12, 0, -12) and (+/-12, 0, -35) |

Five cross roads, 4 m wide and 22 m apart, leave grass bands only 18 m deep, so no empty patch of 20 x 20 m can exist, even on a double-width plot. Two outer roads run along the sides and the entrance axis (10 m, as wide as the gate) runs from the gate to the landmark. Building spurs are 3 m wide, turbine spurs 2 m. Doors are about 2.2 m high and each control-building storey is 3.5 m. All main facades face `+z`.

Grass, roads and paving have different colours and heights (0.01, 0.025 and 0.035 m) to avoid z-fighting. Boxes are lifted by half their height; cylinders start at their base.

Colliders are registered in `registerColliders()` for pads, bodies, columns, turbine bases, tanks, tree trunks and the sculpture, so a visitor can walk up to the closed doors without an invisible porch-sized obstacle.

## Requirements and evidence

A component is one `shapes::` call or one custom-shape call. Triangles inside a custom shape are faces, not components. No `props::` object is counted.

| Requirement | Value in this plot | File and function |
|---|---|---|
| Full ground and connected paths | Full ground; 5 cross roads, 2 outer roads, entrance axis, 4 building spurs, 4 turbine spurs | `src/MyZone.cpp`: `buildGroundLayout()`, `buildSites()`, `buildTurbineLayout()`, `drawGroundAndPaths()` |
| At least 3 main structures | 4 support structures: operations, garage, visitor centre, substation | `src/Structures.h`: `drawControlBuilding()`, `drawMaintenanceGarage()`, `drawVisitorCenter()`, `drawSubstation()` |
| At least 8 components each | Structures: 62 / 31 / 29 / 76; each turbine: 30 | same functions; `src/Turbine.h`: `drawTurbine()` |
| Two floors or taller than 8 m | Operations has two 3.5 m storeys; turbine hubs are 18-24 m high | `drawControlBuilding()`; `buildTurbineLayout()` |
| Landmark: 5+ components, 4 m+, visible from the street | Central turbine: 30 components before the beacon, 24 m hub, 8 m blades and about 33.3 m including the beacon, on the entrance axis | `src/Turbine.h`: `drawTurbine()`, `prepareTurbine()`, `aviationBeaconLocal()` |
| Translate, rotate, scale in many places | Data-driven roots (`Placement`), turbine yaw and rotor angles, leaf dimensions | `applyPlacement()`, `buildFurnitureLayout()`; `drawTurbine()`, `drawRotor()` |
| Non-uniform scale in 3+ parts | Blade sections, structure boxes, roofs, solar panel, ground patches | `drawRotor()`; `structureBox()`, `structureRoof()`; `drawSurface()` |
| Rotation about an axis other than y | Rotor, blades and hatch about z; solar panel and shafts about x | `drawRotor()`, `drawNacelleHatch()`; `applySolarPivot()` |
| 2+ pivot rotations | Solar panel about its lower edge; five nacelle hatches about their hinges. `T(p)`, `R`, `T(-p)` are commented | `src/Mechanisms.h`: `applySolarPivot()`; `src/Turbine.h`: `drawNacelleHatch()` |
| 3 composite geometries x 5 instances | Trees 10 (3 parts), lamps 10 (4 parts), windows 24 (3 parts); also 5 turbines and about 60 fence posts | `src/Furniture.h`: `drawTree()`, `drawLampBody()`, `drawLampHead()`; `src/Structures.h`: `structureWindow()`; `buildFurnitureLayout()` |
| 2 custom closed shapes, one with 10+ faces | Blade section: 28 triangles. Shed roof: 6 quads. Both used in the scene | `src/CustomGeometry.h`: `drawBladeSection()`, `drawShedRoof()` |
| Winding and normal | Counter-clockwise faces seen from outside; one `glNormal3f(0,1,0)` before each `glBegin` | `src/CustomGeometry.h` |
| 3 nested levels, 12 leaves | Farm -> turbine -> rotor -> blade -> segment; 3 blades x 4 segments = 12 leaves per rotor | `drawFarm()`; `drawTurbine()`, `drawRotor()` |
| Moving only the root moves everything | `farmRoot_` moves all turbines; `turbine.position` / `yaw` moves one. Colliders use the same roots | `farmRoot_`, `drawFarm()`, `registerColliders()` |
| `draw()` only draws | Layout, derived sizes, colliders, bonus meshes and the display list are prepared in `init()`; `draw()` is `const` | `WindFarmZone::init()`, `draw()`; `prepareTurbine()` |
| City compatibility | C++17, SDK shapes, balanced matrices, no camera/projection/fog changes, no models | all `src/` files; `check` and `lint` below |
| Human-scale details | 10 lamps, 10 trees, canopies over entrances, perimeter fence with an open gate, road markings, two exhibits | `src/Furniture.h`; `buildSiteDetails()`, `drawSiteDetails()`, `drawLearningExhibits()` |

## Geometry and counts

The blade is a tapered, bevelled octagonal prism. Eight side patches become 16 triangles and each closed end uses 6 triangles, so the mesh has 28 triangles (10 surface patches). Four sections form a blade; each section scales width by `0.72` and thickness by `2/3` to match the previous end. The mesh appears 60 times in the five rotors and once in the blade exhibit.

The roof is a closed wedge: bottom, sloping top, front, back, left and right. Its footprint is `[-0.5, 0.5]` in x and z, the bottom is at y = 0 and the top is at y = 0.25 (front) and 0.75 (back). It is used for the garage roof, the visitor-centre roof and the solar panel.

Component arithmetic:

- Operations: `1 pad + 2 x 26 floor parts + 1 roof slab + 2 corner columns + 3 door parts + 3 canopy parts = 62`.
- Garage: `3 pad/body/roof + 2 x 10 door parts + 2 lamps + 6 window parts = 31`.
- Visitor centre: `3 pad/body/roof + 12 front-window parts + 6 side-window parts + 3 door parts + 3 canopy parts + 2 strips = 29`.
- Substation: `1 pad + 2 x 24 transformer parts + 3 gantry parts + 12 terminal parts + 3 cabinet parts + 3 rails + 6 posts = 76`.
- Turbine: `5 tower + 6 nacelle (casing, band, 3 vents, shaft) + 3 hatch + 2 antenna + 2 rotor (hub, nose) + 12 blade sections = 30`. The blinking beacon sphere is drawn by the zone.

Fence: 60 three-part posts and 118 rails on the standard plot, placed by `addFenceRun()` from the plot size; the fence leaves the whole gate open.

## Math in code: solar panel about an edge

Code: `drawLearningExhibits()` gives the root transform, `applySolarPivot()` gives `T(p) * R * T(-p)`, `drawSolarSurface()` gives the leaf scale and the custom roof mesh.

Column vectors, homogeneous coordinates `(x, y, z, 1)`:

```text
q = (gateWidth/2 + 7, 1.4, 9) = (12, 1.4, 9)
p = (0, 0, 2)             lower/front edge of the panel, in metres
S = S(2, 0.1, 4)
M = T(q) * T(p) * Rx(30 deg) * T(-p) * S
```

`S` sizes the unit mesh, `T(-p)` moves the hinge to the origin, `Rx(30)` tilts the panel, `T(p)` moves the hinge back and `T(q)` places the exhibit in the plot. The unit-mesh bottom-front edge `(0, 0, 0.5)` becomes `p = (0, 0, 2)` after `S`.

OpenGL post-multiplies the current matrix, so the code reads the product left to right while a vertex meets it right to left. With `c = cos 30 = 0.866025404` and `s = 0.5`:

```text
Rx(30) = [ 1   0   0   0 ]
         [ 0   c  -s   0 ]
         [ 0   s   c   0 ]
         [ 0   0   0   1 ]

M = [ 2      0            0            12          ]
    [ 0      0.086602540 -2             2.4        ]
    [ 0      0.05         3.464101615   9.267949192 ]
    [ 0      0            0             1          ]
```

### Hand calculation of one vertex

Vertex 5 of `kRoofVertices`, `v = (0.5, 0.75, -0.5, 1)`:

```text
S*v                = (1,  0.075, -2,  1)
T(-p)*S*v          = (1,  0.075, -4,  1)
Rx(30)*...         = (1,  0.075*c + 4*s,  0.075*s - 4*c,  1)
                   = (1,  2.064951906, -3.426601615,  1)
T(p)*...           = (1,  2.064951906, -1.426601615,  1)
T(q)*...           = (13, 3.464951906,  7.573398385,  1)
```

Verification: with `kShowVertexMarker = true` in `src/Mechanisms.h` a small pink sphere is drawn at this point. `vertexMarker_` is computed in `init()` by applying the root transform of the exhibit to the hand-calculated local point `kHandCalculatedVertex = (1, 2.064951906, -1.426601615)`. The marker is drawn outside the panel's matrix scope, because applying that matrix again would transform the point twice.

![Vertex marker on the calculated roof corner](report/vertex_verification.png)

## Order experiment

In `src/Mechanisms.h`, `kSwapSolarOrder = true` exchanges the first local translation and the rotation:

```text
Normal:  T(q) * T(p) * Rx(30) * T(-p) * S
Swapped: T(q) * Rx(30) * T(p) * T(-p) * S  =  T(q) * Rx(30) * S
```

The two translations now cancel, so the panel turns about its own origin instead of its edge. Translation and rotation do not commute. The same vertex becomes:

```text
Rx*S*v   = (1, 1.064951906, -1.694550808)
T(q)*... = (13, 2.464951906, 7.305449192)
swapped - normal = (0, -1, -0.267949193)
```

The hinge stays at `(12, 1.4, 11)` in the normal order and moves to `(12, 0.4, 10.732)` in the swapped one, so the panel separates from its supports. Use the same camera for both pictures.

![Normal order](report/order_before.png)

![Swapped order](report/order_after.png)

The second pivot is the nacelle hatch: `p = (-0.6, 0, 0)` in the cover's own frame and a fixed `Rz(35 deg)`:
`T(p) * Rz(35) * T(-p) * S(1.2, 0.08, 1.4)`. Its parent frame belongs to the nacelle, so moving or yawing the turbine moves the hatch and its hinge with it.

## Coordinate tree and root-change demonstration

```text
plot frame (set by the city)
|
+-- farmRoot_ : T(farm.position) * Ry(farm.yaw) * S(uniform)
    +-- turbine : T(turbine.position) * Ry(turbine.yaw)
        +-- tower leaves : T * S where needed
        +-- nacelle : T(0, towerHeight, 0)
        |   +-- casing, band, vents, shaft, antenna
        |   +-- hatch frame : T(0, 0.75, -0.8)
        |       +-- cover : T(p) * Rz(35) * T(-p) * S(1.2, 0.08, 1.4)
        +-- rotor : T(0, towerHeight, 2.7) * Rz(rotorAngle)
            +-- blade : Rz(0 / 120 / 240) * T(0, 0.55, 0)
                +-- segment : T(segment.position) * S(segment.size)
                    +-- drawBladeSection()

3 blades x 4 segments = 12 final leaves per rotor

Mleaf = Tfarm * Ryfarm * Sfarm * Tturbine * Ryturbine
      * Trotor * Rzrotor * Rzblade * Tblade * Tsegment * Ssegment
```

Non-uniform scale lives only in the leaves. A non-uniform parent would distort rotated children, because the parent's scale is applied after the child's rotation. `Placement` therefore holds a single uniform scale.

Live demonstration: change `farmRoot_.position` or `farmRoot_.yaw` in `src/MyZone.cpp`; all five turbines and their colliders move together. To move one turbine, change its data in `buildTurbineLayout()`. Roads are not children of the turbines. Restore the root afterwards.

## Bonus (claimed)

Each item is implemented and used in the scene. This plot meets all minimums of Table 1.

**1. Display list for static parts (3).** `WindFarmZone::init()` records `drawStaticScene()` once with `glNewList` / `glEndList` into `staticList_`; `draw()` calls `glCallList(staticList_)`. Ground, furniture, exhibits, bonus objects, turbines, buildings, fence are in the list. The night-lamp heads, light pools and blinking beacons depend on time and the camera and are drawn outside it. There is no nested `glNewList`. The constant `kUseDisplayList` in `src/MyZone.cpp` switches back to direct drawing for the comparison.

| | draw() average | draw() maximum |
|---|---|---|
| Without display list (`kUseDisplayList = false`) | 6.16 ms | 105.78 ms |
| With display list (`kUseDisplayList = true`) | 5.76 ms | 104.85 ms |

Each row covers 90 frames from the CityLab checker on the same offscreen Mesa software renderer. Both configurations produced 61,668 vertices in the checker’s geometry sample. With the display list, average `draw()` time fell by about 6.5% in this run.

**2. Custom matrix with `glMultMatrixf` (2).** `src/Bonus.h`: `multiplyShearX(k)` and `drawWindSculpture()`. A stack of six slabs, authored as straight boxes, is sheared by one matrix so that the tower leans downwind. OpenGL reads the 16 floats column by column (`m[column*4 + row]`), so the shear factor `k` sits in column 1, row 0, which is `m[4]`:

```text
        | 1  k  0  0 |
   H =  | 0  1  0  0 |      array: {1,0,0,0,  k,1,0,0,  0,0,1,0,  0,0,0,1}
        | 0  0  1  0 |      m[4] = k
        | 0  0  0  1 |
```

`x' = x + k*y` with `k = -0.30`: the top (y about 7.15 m) moves 2.15 m in the -x direction. The colliders of the six slabs are boxed over the x range that the shear sweeps (`registerColliders()`).

**3. Recursive tree (3).** `src/Bonus.h`: `drawBranch(level)`. Each branch is a cylinder in its own frame and draws three children inside it:
`T(0, 0.92*L, 0) * Ry(120*i + 25*level) * Rz(38 deg) * S(0.72)`.
Depth is 4 levels (trunk, 2 middle levels, tips). Each tree has 1 + 3 + 9 + 27 = 40 branches and 27 leaf cones. The SDK emits 30 vertices per capped 6-slice cylinder and 22 per capped 5-slice cone, for `40 × 30 + 27 × 22 = 1,794` vertices per tree and `7,176` across the four trees. [Recursive tree close-up](report/bonus-tree.png).

**4. Surface of revolution (2).** `src/Bonus.h`: `buildRevolvedSurface()` in `init()`. A 2D profile (flat bottom, rounded edge, straight wall, elliptical dome; 11 points) is turned into 11 rings of 24 vertices by `v = Ry(2*pi*i/24) * (r, y, 0)`, with `Ry` written by hand in `rotationY()`:

```text
        |  cos  0  sin |
 Ry  =  |   0   1   0  |
        | -sin  0  cos |
```

`drawRevolvedSurface()` draws 10 `GL_QUAD_STRIP`s with 50 vertices each (the last pair closes the seam), 500 vertices per tank, for two tanks.

## Validation and limitations

| Item | Result |
|---|---|
| CityLab checker | PASS, 0 failures and 0 warnings, in the offscreen run with the display list |
| `lint` | Passed, 7 source files and zero rule violations |
| Vertices per frame | 61,668 of 100,000 in the sampled frame |
| Colliders | 37 |
| `draw()` time in the final check | 5.69 ms average, 105.36 ms maximum |

The checker ran with CityLab’s renderer on a temporary offscreen EGL window backend using Mesa llvmpipe. It verified the plot bounds, the open gate and balanced OpenGL usage. It also reported moving geometry as informational. Outside the display list, the lamp and beacon halos face the camera and can change the rendered vertex positions and count between frames. [Night lamp close-up](report/light.png).

All authored source stays inside this team folder. Original SDK and engine files are unchanged. No models, external textures or external graphics libraries are used.


## Scene screenshots

| ![Gate view at dusk, showing the entrance axis and landmark turbine](report/front.png) | ![Landmark turbine rotor and blades at dusk](report/turbine.png) |
| :---: | :---: |
| *Gate view at dusk, showing the entrance axis and landmark turbine* | *Landmark turbine rotor and blades at dusk* |

| ![Nacelle and beacon from above](report/turbine-up.png) | ![Two-storey operations building](report/building1.png) |
| :---: | :---: |
| *Nacelle and beacon from above* | *Two-storey operations building* |

| ![Maintenance garage and energy tanks](report/building2.png) | ![Substation and solar demonstrator](report/building3.png) |
| :---: | :---: |
| *Maintenance garage and energy tanks* | *Substation and solar demonstrator* |

| ![Visitor centre and blade exhibit](report/building4.png) | |
| :---: | :---: |
| *Visitor centre and blade exhibit* | |

## Running and submission

From the repository root containing `tools/citylab.py`:

```bash
python tools/citylab.py run team26
python tools/citylab.py check team26
python tools/citylab.py lint team26
python tools/citylab.py pack team26 --phase 1
```

Host keys: `F9` camera mode, `F11` collision, `F12` screenshot, `F3` statistics. The marker and order experiments are compile-time switches in `src/Mechanisms.h`; both must be `false` in the delivered version.

## Sources

- [CityLab Phase 1 assignment](../../docs/phases/phase1-build-the-plot.pdf).
- [CityLab repository](https://github.com/MajidNami/Computer-Graphics-Fall-2026): SDK shapes, zone interface and verification tools.
- Geometry, layout, custom blade/roof meshes and bonus items were written for this project. No downloaded models or external textures.
