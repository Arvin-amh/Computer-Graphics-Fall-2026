# Team 21 · City Hall and Clock Tower

| Member | Student ID | GitHub |
|---|---|---|
| Amirreza Daneshvar | 40231017 | AmirrezaDaneshvar |
| Amin Rezaeeyan | 40231023 | AminRezaeeyan |

## Phase 1 · Build the Plot

On CityLab plot **SV-3** (`city-hall`, 80 × 100 m), the tram boulevard opens onto a paved civic square. The main axis leads to Tabriz Municipality Palace, whose straight wings turn at distinct corners to frame the forecourt. The roof silhouettes break at low connecting sections, with raised sheet-metal seams, ridge caps, and rooftop vents. Four clock faces under curved brows, a tall arched window gallery, corner urns, a balustrade, and an octagonal lantern identify the landmark. The two-storey museum pavilion and citizen services office frame the entry with the palace’s stone cornices, arched window bays, and standing-seam roofs. The museum has a copper-roofed lantern and an outdoor exhibit. The services office has a raised entrance pediment. A two-tier fountain, bronze sundial, mature trees, and paved seating bays make up the forecourt. Visitors explore the grounds and approach each building from outside.

```sh
python3 tools/citylab.py run team21
python3 tools/citylab.py lint team21
python3 tools/citylab.py check team21
python3 tools/citylab.py pack team21 --phase 1
```

All geometry is static and the clocks show 10:10. The optional night presentation switches on automatically with the city clock. Three plot-local floods and an overhead fill use one warm-white tint on the tower, palace wings, and grounds. The pavilion eaves, clock details, bollards, and path lamp lenses use that same tint. Soft ground pools show where the path fixtures and fountain lights reach the paving. The night presentation uses classic OpenGL and stays within CityLab’s four team-light slots.

![Labeled site plan from directly above](report/site.png)

## Phase 1 requirements

| Requirement | Measured or modeled result | Code |
|---|---|---|
| Ground and paths | Designed the whole 80 × 100 m plot with paving, lawn, garden loops, and planted courts. The 10 m street gate joins the 8 m central approach. The transverse walk reaches the museum and services office, and the central path continues to the palace steps. A quarter-metre plan audit found a largest plain lawn square of 8.00 m and paved square of 9.75 m per side, within the 20 × 20 m limit. | `drawSquare` in [MyZone.cpp](src/MyZone.cpp) and `drawSquareGarden` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Three main structures with eight or more drawn parts each | **Palace** has three levels, two wings, a central entrance, and the tower. **Museum** and **services office** each have two levels and have the common wall, plinth, belt course, cornice, roof, entry bay, and 16 flank and rear window assemblies before their roof and doorway details. All three entries face plot +z. | `drawPalace` in [Palace.cpp](src/Palace.cpp) and `pavilion` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Street-visible landmark | Sa’at Tower has over five parts, including its shaft, four dials, window gallery, cornices, lantern, corner urns, and flag. Its roof is 34.95 m above grade. Its flagpole brings the total height to 39.60 m. | `tower`, `clockFace`, and `roofFlag` in [Palace.cpp](src/Palace.cpp) |
| Translation, rotation, and nonuniform scale | The placements use local translation and rotation. Three examples with unequal scale factors are the pavilion wall (14, 6.46, 9), the services pediment cap (4.27, 0.19, 2.61), and the exhibit pedestal (1.55, 0.8, 0.78). The display lid and clock disks rotate about x. | `scaledBox` in [Geometry.h](src/Geometry.h), `pavilion`, `servicesPediment`, and `outdoorDisplay` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Two off-center pivots | The display lid tilts 30° at its front hinge. One services door leaf is fixed at 35° about its side hinge. Each pivot has explicit `T(p)`, `R`, and `T(−p)` calls. | `outdoorDisplay` and `serviceDoor` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Three reused geometries with at least five instances each | 169 arched window assemblies, 10 pilasters, and 6 custom lamps. The windows are scaled for different bays and turned to face their parent walls. Lamps rotate toward the path and the inner pair is shorter. | `wing` and `drawStoneOpening` in [Palace.cpp](src/Palace.cpp), `pavilion` in [CivicBuildings.cpp](src/CivicBuildings.cpp), and `plazaLamp` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Two closed hand-built meshes, one with at least ten faces | Each clock brow arch trim has 66 quads. The museum exhibit lid has six closed faces. The fountain basin is a further closed mesh generated from a 2D section. | `archCap` in [Palace.cpp](src/Palace.cpp), `museumLid` in [CivicBuildings.cpp](src/CivicBuildings.cpp), and `revolvedBasin` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Hierarchy with three nested levels and at least 12 leaves | Palace → tower → dial → hour numeral or minute mark. Each dial has 12 numerals and 60 minute marks, with the hands and hub as additional leaves. | `drawPalace`, `tower`, `clockFace`, and `dialMarks` in [Palace.cpp](src/Palace.cpp) |

### Plot limits

| Constraint | Result |
|---|---|
| Plot extent | x = −40 to +40 m, z = −50 to +50 m. The ground dimensions and frontage come from `ctx.plot()`. |
| Building heights | Palace flagpole 39.60 m, museum lantern finial 11.20 m, services pediment 9.26 m. Every building stays below 40 m. |
| Vertex limit | Full checks with culling disabled counted 94,692 triangle corners by day and 94,980 at night, both below 100,000. The final normal daytime view reported 37,641 with back-face culling. |
| Gate and access | CityLab’s gate walks passed at all three sample positions. The central and transverse paths reach the three entrances. |
| Static geometry and OpenGL | All object positions and clock hands are fixed. The built-in lights and appearance respond to the city clock. `lint` and the OpenGL usage check passed. Only `teams/team21/` is part of the change. |

## Math in code

In `outdoorDisplay`, the lid’s pivot is `p = (0, 0, 0.5)` in its own frame. For column vectors, the plot-space transform is

```text
M = T(-17, 0, 35.5) · T(0, 1.13, 0) · T(p) · Rx(30°) · T(-p)
```

From right to left, `T(-p)` brings the hinge to the origin, `Rx(30°)` rotates the lid, and `T(p)` returns the hinge to its original position. The next translation raises the lid and the final one places the exhibit in the plot. OpenGL builds the product in the order shown. The vertex experiences the factors from right to left.

The table traces the upper back corner `v = (-1, 0.1, -0.5, 1)` of `museumLid` through the transform.

| Operation | Position (m) |
|---|---|
| `T(-p)v` | `(-1, 0.1, -1)` |
| `Rx(30°) T(-p) v` | `(-1, 0.1 cos 30° + sin 30°, 0.1 sin 30° − cos 30°) = (-1, 0.58660, -0.81603)` |
| Translate back from the origin | `(-1, 0.58660, -0.31603)` |
| Raise to the pedestal and place the display | `(-18, 1.71660, 35.18397)` |

The red sphere in [the vertex check](report/vertex-check.png) is centered at that calculated point independently of the lid transform. It overlaps the upper back corner. For the order experiment, swap `Rx(30°)` and `T(-p)`. The pivot translations then cancel, so the lid tilts about its origin and drops past the original hinge, and the rear supports protrude. The same corner moves to `(-18, 1.46660, 35.11699)`. The report images use identical camera parameters. The marker and swapped transform were temporary and the final build uses the hinge sequence above.

| Correct hinge order | Swapped order |
|---|---|
| ![Lid tilts about the front hinge and meets its supports](report/order-before.png) | ![Lid shifts when the transform order is swapped](report/order-after.png) |

### Tower hierarchy and parent-frame test

```text
Plot
└── Palace · translate (0, 0, -13)
    ├── Wings · paired cross-sections in palace coordinates
    │   └── Window bays and pilasters · translate to bay midpoint, then rotate to facade normal
    └── Tower · translate (0, 0, 2.25)
        └── Dial i · rotate Y by 90° × i, then local translations to the face and dial at (0, 27.1, 3.615)
            ├── Rim · T(0, 0, -0.115) · Rx(90°)
            ├── Disk · T(0, 0, 0.03) · Rx(90°)
            ├── Numeral i · upright at (1.19 sin(30° × i), 1.19 cos(30° × i))
            ├── Minute mark j · radial stroke oriented at 6° × j
            ├── Hands · rotate Z about the dial center
            └── Hub · T(0, 0, 0.095) · Rx(90°)
```

For the parent-frame test, I changed only the palace root translation from `(0, 0, -13)` to `(3, 0, -13)`. Both wings, the tower, and all dial details moved together while the square and pavilions stayed in place. The normal root transform and collision geometry were restored after capture.

![Palace parent transform test](report/hierarchy.png)

## Bonus work · 10 available points

### Static geometry display list · 3 points

`CivicSquareZone::init` in [MyZone.cpp](src/MyZone.cpp) compiles the full static scene into a daytime list and a nighttime list. Both use the same modeling functions. Each frame calls one complete list, with the time of day selecting which one. The daytime list contains no lighting sublist calls. The night list records the emissive trim and ground-light effects, and the four night lights are set in `draw()` in the current camera frame.

Each arched opening now draws its arch glazing in one triangle fan and its lower glazing, trim, sill, and mullions in one quad batch. That reduces the number of primitive batches per opening from six to two while preserving the modeled surfaces. See `archedOpening` in [Palace.cpp](src/Palace.cpp).

Both 90-frame measurements used Mesa llvmpipe with two worker threads (`LP_NUM_THREADS=2`) at the same CityLab check settings.

| Rendering mode | Average draw | Maximum draw | Daytime triangle corners with culling |
|---|---:|---:|---:|
| Direct geometry calls | 7.35 ms | 16.66 ms | 37,641 |
| Static geometry list | 6.70 ms | 15.16 ms | 37,641 |

The original display list reduced submission time and left the geometry count unchanged. The F3 overlay shows an individual frame, so the 90-frame checker is used for the timing comparison. [F3 with direct calls](report/stats-direct.png) · [F3 with the original display list](report/stats-compiled.png)

In two matched follow-up runs on Mesa llvmpipe, the original list averaged 4.64 ms and the revised lists averaged 4.23 ms. The revised runs both passed without warnings, each counted 37,641 daytime triangle corners, and all four checker screenshots matched pixel for pixel.

### Custom matrix for the rain canopies · 2 points

`entranceCanopy` in [CivicBuildings.cpp](src/CivicBuildings.cpp) calls `glMultMatrixf` to shear y as a function of local z. The support at the wall stays high and the leading drip edge falls toward the square. For column vectors, the matrix is

```text
S = | 1    0    0     0 |
    | 0    1   -0.31  0 |
    | 0    0    1     0 |
    | 0    0    0     1 |

OpenGL array, in column order
  [0..3]   = {1, 0, 0, 0}
  [4..7]   = {0, 1, 0, 0}
  [8..11]  = {0, -0.31, 1, 0}
  [12..15] = {0, 0, 0, 1}
```

The embedded coefficient is array index 9, row y and column z. The resulting local height is `y′ = y − 0.31z`. The 1.82 m canopy falls about 0.56 m from its back edge to its front edge. Each face keeps its intended x and z position. [Museum canopy](report/museum.png)

### Recursive plane trees · 3 points

`recursiveBranch` in [SquareGarden.cpp](src/SquareGarden.cpp) draws each of the two trees flanking the forecourt. The recursion depth is **2 below the trunk**. Each internal branch translates to its tip, forks in two local directions, and calls the same function for its children. Each child has 0.57 times its parent’s length and 0.62 times its radius. Leaves appear at the four terminal tips.

A tree draws 7 uncapped six-sided branch strips and four leaf lobes. Each seven-sided lobe has two latitude bands of quads and two triangular caps. The total is `7 × 6 × 6 + 4 × 7 × (2 × 6 + 2 × 3) = 756` triangle corners per tree, or 1,512 for the pair before back-face culling. [Recursive trees](report/trees.png)

### Fountain surface of revolution · 2 points

`revolvedBasin` in [SquareGarden.cpp](src/SquareGarden.cpp) defines 15 points `(r, y)` from the underside axis through the foot, rim, inner wall, and back to the axis. For each of 24 angular samples, it explicitly multiplies `(r, y, 0)` by the y-axis rotation matrix

```text
Ry(θ) = |  cos θ   0   sin θ |
        |    0     1     0   |
        | −sin θ   0   cos θ |

Ry(θ) · (r, y, 0) = (r cos θ, y, −r sin θ)
```

Adjacent rotated profiles form 14 × 24 quads. The surface closes at both axis endpoints, and each normal comes from the perpendicular to the corresponding profile segment, rotated by the same matrix. [Revolved basin](report/fountain.png)

## Site views

| At the gate, from visitor height | Close to the landmark |
|---|---|
| ![Main axis, plaza and palace from just inside the gate](report/gate.png) | ![Two clock faces, the tower crown and the arched facade](report/landmark.png) |

| Museum pavilion | Citizen services office |
|---|---|
| ![Museum pavilion with stacked stone bays and a copper roof lantern](report/museum.png) | ![Services office with a zinc pediment and open door leaf](report/services.png) |

| Civic square at night | Clock tower crown at night |
|---|---|
| ![Matching warm-white lighting on the tower and palace wings](report/night.png) | ![Illuminated clock brow, arched window gallery, and roof lantern](report/crown.png) |

The [oblique aerial view](report/wings.png) shows the roof seams and the turn in each wing. The [dial close-up](report/dial.png) shows the Roman numerals and carved surround. The [courtyard day view](report/yard.png) shows the sundial and flower islands. The [courtyard night view](report/courtyard.png) shows the illuminated route through the square. The gate, overhead, and landmark views were captured with F12 from fixed camera poses. The overhead view was cropped and labeled after capture. The other views show details under day and night lighting.

## Team contributions

- **Amin Rezaeeyan** modeled the Sa’at Tower, municipal palace, and civic pavilions, developed the square’s lighting, and assembled the Phase 1 report and screenshots.
- **Amirreza Daneshvar** refined the side paths, roof seams, and clock numeral spacing, reorganized the flower, tree, and fountain geometry, and updated the palace and garden collision bounds.

## AI tools

We used OpenAI Codex to interpret the project brief, assist with writing and refactoring the C++ and OpenGL modeling code, run CityLab verification and investigate draw performance, and help prepare the README.

## Sources

- [Tabriz Municipality Palace, Contemporary Architecture of Iran](https://www.caoi.ir/en/projects/item/940) supplied the architectural reference and historical tower height. Its site plan helped establish the wing layout. The team’s overhead photo informed the planting and flag proportions.
- [Sa’at Tower photograph by Milad Farshbaf](https://commons.wikimedia.org/wiki/File:Sa%27at_Tower_also_known_as_Tabriz_Municipality_Palace.jpg), CC BY-SA 4.0, supplied a façade reference.
- The team supplied a separate nighttime reference photograph marked “hatif azimi ©”. It informed the tower crown and the placement of facade lighting.
- All submitted images are renders of our CityLab scene. The geometry is hand-built or drawn with the course SDK primitives and bench prop.
