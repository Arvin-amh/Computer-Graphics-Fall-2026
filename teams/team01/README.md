# team01 · Observatory & Planetarium

| Name | Student ID | GitHub login |
| --- | --- | --- |
| ali mohammadi | 40231048 | 0alimo0 |
| elnaz baharvand | 40231009 | blep555 |

**Plot CU-1 · Culture & Education · 80 × 100 m.** From the street gate, the promenade passes between a solar system garden and a constellation court. The pale observatory and dark blue planetarium anchor the campus. The path between them leads to an open stargazing pavilion, and the rear loop connects two outdoor telescopes. Bronze, blue and stone repeat throughout the site, from the sundial and plaza furniture to the two domes.

![Labeled plan of the astronomy campus](report/campus-map.png)

## Phase 1 requirements

| Brief requirement | What to inspect |
| --- | --- |
| Entire plot designed, with paths to the main structures and no uniform empty 20 × 20 m lawn | The central walk, cross paths and perimeter loop divide the grounds. The two courtyards, three structures, two pads and 20 planted islands occupy the spaces between the paths. See `Site.cpp` → `drawCampusPaths` and `Grounds.cpp` → `drawPlantings`. |
| Three themed structures with at least eight parts each, including one over 8 m | The observatory has two 12-window rings, a dome and a telescope. The planetarium has six distinct shell and foyer elements before counting its fascia, windows, dome or theater. The pavilion has a plinth, folded roof, six column assemblies, two beams and a marked meridian. See `drawBuilding`, `drawPlanetarium` and `drawMeridianPavilion`. |
| Street-visible landmark, at least 4 m tall and five parts | The solar system sculpture reaches approximately 4.2 m above its terrace and has a stepped pedestal, a Sun, eight planets, eight orbit rings and three support spokes. The observatory's taller telescope is a second silhouette visible from the street. See `Site.cpp` → `drawSolarSystemSculpture`. |
| Translation, rotation and nonuniform scaling in at least three components | The seat banks translate each seat to a tier, vary its heading by position and vary its width by row. All 40 seats use nonuniform scale. Further examples are the tree silhouettes, Earth exhibit and observatory tube. The planetarium shade and telescope tilt about X. |
| Two off-center pivots | `Observatory.cpp` → `drawEntrance` turns the door about the hinge at `(-0.84, 0, 0)` in door-local coordinates. `Planetarium.cpp` → `drawLobby` tilts the shade about its upper edge at `(0, 0.55, 0)`. Both mark `T(p)`, `R` and `T(-p)` in code. |
| Three original reusable assemblies with at least five instances each | 24 observatory window assemblies in two rotated rings, 40 multi-part theater seats with varied rotation and scale, and 30+ multi-part trees with varied scale and heading. Each assembly is defined in one function. |
| Two closed hand-built meshes, at least one with ten faces | The chamfered shade has ten faces. The planetarium dome is a closed two-surface shell with its base annulus joining the two skins. The pavilion also has a closed folded roof with upper panels, soffit, fascia and end caps. See `drawShadePanel`, `drawDome` and `drawPavilionRoof`. |
| Three nested coordinate frames and at least 12 leaves | The observatory → window ring → individual window hierarchy has 12 independently placed windows per ring. Every window contains a frame, glazing and mullion. The dome and telescope also inherit the parent placement. |

### Observatory coordinate tree

```text
Plot
└── Observatory     T(observatoryX, 0, observatoryZ)
    ├── Lower ring  T(0, 4.45, 0)
    │   └── Window i, i = 0…11  Ry(15° + 30°i) · T(0, 0, 15.63)
    │       ├── Frame    I
    │       ├── Glazing  T(0, 0, 0.23)
    │       └── Mullion  T(0, 0, 0.28)
    ├── Upper ring  T(0, 10.90, 0), same leaves with headings 30°i
    └── Telescope assembly  Ry(-35°), then local mount, pivot, tube tilt and scale
```

Changing the observatory placement in `PlotLayout` moves the drawing and its colliders together. The parent placement does not change the local window offsets. Use the same position data for the corresponding entrance path.

## Math in code

The planetarium shade is a solid chamfered panel. At plot CU-1, `drawPlanetarium` begins at **B = (20, 0, −18)**. In `drawLobby` the local shade anchor is **A = (4.72, 3.03, 16.37)**, and its hinge point is **p = (0, 0.55, 0)**. For column vectors, the OpenGL call sequence yields

```text
M = T(B) · T(A) · T(p) · Rx(−30°) · T(−p)
```

The rightmost translation first takes the hinge to the local origin. The rotation tilts the panel around that origin, the next translation restores the hinge, and the two outer translations place it on the building and plot.

Take the visible lower corner **v = (1.31, −0.55, 0.065)** from the hand-built outline. Multiply one step at a time:

```text
v − p                      = (1.31, −1.10, 0.065)
Rx(−30°)(v − p)            = (1.31, −0.92012794, 0.60629165)
p + Rx(−30°)(v − p)        = (1.31, −0.37012794, 0.60629165)
A + p + Rx(−30°)(v − p)    = (6.03, 2.65987206, 16.97629165)
Mv                         = (26.03, 2.65987206, −1.02370835)
```

The orange marker is drawn from the hand-computed coordinates while the panel follows the transform sequence independently. Swapping `T(p)` and `R` puts both hinge translations next to each other, so they cancel. The alternate panel turns about its own origin instead of its upper edge. Its lower corner moves to approximately **(26.03, 2.58619, −1.29871)**. The marker stays on the intended hinge-correct position.

| Correct hinge order | Swapped order |
| --- | --- |
| ![Lower shade corner touching the orange marker](report/transform-pivot.png) | ![Lower shade corner displaced from the same marker](report/transform-swapped.png) |

| Key | Action |
| --- | --- |
| **M** | Show or hide the calculated vertex marker while focused on the plot. |
| **O** | Switch the planetarium shade between the correct and swapped transform orders. |
| **F8** | Reset the demonstration to the static Phase 1 view. |

## Campus views

| View | Capture |
| --- | --- |
| Visitor eye level at the main gate | [Gate](report/gate.png) |
| Plot and circulation from above | [Aerial](report/aerial.png) |
| Close-up of the solar system landmark and fountain | [Solar garden](report/solar-garden.png) |
| Star map and outdoor exhibit panels | [Constellation court](report/constellation-court.png) |
| Observatory interior | [Exhibit gallery](report/observatory-gallery.png) |
| Planetarium interior | [Theater seating](report/planetarium-theater.png) · [Constellation ceiling](report/planetarium-ceiling.png) |
| Rear covered stargazing area | [Meridian pavilion](report/meridian-pavilion.png) |

## Checks and next phases

The default scene is static. Run `python3 tools/citylab.py check team01` for current budget and bounds results. The submitted scene records **87,153 of 100,000 vertices** with the demonstration marker hidden. The static campus is compiled into one OpenGL display list in `MyZone.cpp`. On this machine the measured draw average dropped from 6.38 ms in the pre-cache check to 2.57 ms after caching, with the same vertex count. Route checks using CityLab's collision engine cover the gate and gallery, the theater stairs and center aisle, the solar garden and sundial, the constellation court, and the full rear loop.

Phase 2 will add time-based motion. Phase 3 will add lighting, materials and textures once their course briefs are published.

## Team contributions, sources and tools

- The team's starting repository contained the observatory exterior, telescope, boundary, paved approaches and solar garden.
- Codex assisted with the Phase 1 geometry, site layout, runtime checks, screenshots and this report. Confirm each member's individual contributions before submitting.
- The pale observatory dome uses the [Keck Maunakea Summit gallery](https://keckobservatory.org/maunakea-summit/) as a visual reference. The mesh was written in C++ and the report reproduces no Keck image.
- The constellations are schematic geometry drawn in the project. All photographs of the scene are original CityLab captures.
