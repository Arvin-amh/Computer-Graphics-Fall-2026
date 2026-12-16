# Fold Gallery · گالری هنر

Phase 1 · Build the Plot · `team06` · Culture & Education · `CU-6` · 80 × 100 m

| Member | Student ID | GitHub |
|---|---|---|
| Arian Kheirandish | 40231413 | `ArianKheir` |
| Sadra Shadmehry | 40231062 | `sadrashadmehry` |

Fold Gallery is a campus for art made by bending material and perception. From the street, *Unfolding* frames the Exhibition Hall entrance. Inside, a red-curtained lounge and an uncanny bare tree occupy the left side, while a warped checkerboard destabilizes the right side beneath a faceted copper-and-ivory ceiling. The west path leads past a walk-on star mosaic to the Print Room, with a roller press and proofs drying on a rack. The east side contains a Backrooms installation: an empty yellow maze with low tiled ceilings and fluorescent-looking panels. It replaces the pottery studio and ceramic basin. Copper and sage maples tie the outdoor spaces together.

![Current site plan showing the buildings, maze layout, paths, gate, and sculpture](report/site-plan.png)

The current plan includes the enlarged Backrooms footprint and its street-facing exterior entrance. No physical hallway connects it to the hall.

## Surreal Exhibition Hall

[`surrealInterior()`](src/MyZone.cpp) replaces the central paper sails and small indoor paintings while retaining the hall's entrance, roof hierarchy, and two reusable benches. All installations inherit the hall's local frame.

- **Far left:** closed pleated red curtains cover the full left wall and the lounge's rear wall. One upholstered chair backs onto the left curtain wall; two adjacent chairs back onto the rear curtain wall, with a small table in front and a faceted statue behind the pair.
- **Near left:** a closed, tapered bare tree has angular branches and an irregular fleshy head. Opposite the chairs, the near wall contains an actual circular opening and a 3.4 m-deep checkerboard funnel. The colored mesh twists, tapers, and darkens toward a closed black end; no image texture is used for the vortex. The wall and canopy are cut around the recess, and the former blue upper wall is replaced with neutral plaster.
- **Center rear:** the supplied David Lynch portrait is centered behind the two benches, replacing the small abstract paintings.
- **Above:** `facetedCeiling()` builds 60 closed panels with low, off-center apexes, creating copper, rust, gold, and ivory triangular facets. Six small turned downlight housings sit at selected apexes. These are luminous-looking surfaces, not additional scene lights. The original exterior roof and its hierarchy remain intact above the new ceiling.
- **Right:** a flat checkerboard uses nonlinear vertex spacing and a shaded trough to suggest a downward bend. A continuous black-and-ivory zigzag ceiling sags toward a small red door. The left striped lining tapers; the right lining reaches the building's right wall, making the room asymmetric. A separate straight black partition meets the near and rear walls, with a short return closing the lining's front edge and a side doorway retaining access. The floor remains level and walkable; overlapping colliders follow the walls and ceiling.
- **No portal:** the wall beside the red door is plain black. The Backrooms installation is accessed through its exterior entrance; no camera or core changes are made.

The geometry is implemented in [`SurrealInterior.cpp`](src/SurrealInterior.cpp) and [`MyZone.cpp`](src/MyZone.cpp) using classic OpenGL only. Curtains, furniture, sculpture, vortex, ceiling panels, and branches are original meshes. The David Lynch portrait is the only imported image, loaded once at 823 × 1024 pixels. Three original 128 × 128 textures for wallpaper, carpet, and ceiling tiles are generated in `makeBackroomsTexture()` and uploaded through `Context::createTexture()` during `init()`. Texture state is scoped. There are no imported models, new lights, or moving parts.

## Backrooms installation

`backrooms()` in [`MyZone.cpp`](src/MyZone.cpp) occupies x = 16.4…34.8 m and z = -4…39 m. A seeded depth-first traversal creates a connected 4 × 9 maze. Every partition is drawn and registered as a collider from the same data. The installation has yellow diamond-pattern wallpaper, worn carpet, skirting, a low tiled ceiling, and 33 fluorescent-looking panels; three positions are deliberately left dark. There is no furniture. The front entrance near x = 23.35 m, z = 39 m connects to the forecourt with paving. Collision-path testing reached all 36 maze cells from this entrance.

The pottery studio, kiln, wheels, shelves, and basin are removed. Trees, beds, and one bench that overlapped the enlarged footprint are also removed. No connecting hallway remains.

![Red-curtained lounge and chevron floor](report/red-room.png)
![Warped checkerboard and narrowing frames](report/optical-corridor.png)
![Uncanny tree near the entrance](report/uncanny-tree.png)
![David Lynch portrait behind the benches](report/lynch-portrait.png)
![Recessed checkerboard vortex in the near wall](report/wall-vortex.png)
![Straight partition and optical-room side doorway](report/corridor-entry.png)
![Faceted main-hall ceiling](report/faceted-ceiling.png)
![Yellow maze interior](report/backrooms.png)
![View through the maze's exterior entrance](report/backrooms-entry.png)

## Phase 1 coverage

| Brief requirement | Implementation |
|---|---|
| Complete ground and paths | [`grounds()` and `gardens()`](src/MyZone.cpp) cover the site with a 9 × 11 landscape grid, a paved forecourt, three connecting approaches, a rear loop, and planted beds. The gate approach uses the plot’s actual frontage and gate width. |
| Three main structures, eight parts each, one over 8 m | [`exhibitionHall()`](src/MyZone.cpp) rises to about 11.6 m and has 18 façade fins after clearing the vortex opening. `printRoom()` pairs 11 roof fins with an off-center entry and a wide window. `backrooms()` contains 24 internal maze partitions, exterior walls, skirting, a ceiling, and 33 panel fixtures. All three public entrances face the street. |
| Street-visible landmark with five parts and height ≥ 4 m | [`ribbonCourt()`](src/MyZone.cpp) assembles the 11 m-tall *Unfolding* from a closed ribbon, three plinth layers, two mounts, and a two-piece plaque. |
| Translation, rotation, nonuniform scale and a non-Y rotation | [`Placement::apply()` and `block()`](src/GalleryGeometry.cpp) place objects and scale the unit box. The mullions, façade fins, and canopy rafters each use three different scale factors. The relief folds, sign strokes, and branches rotate about Z. |
| Two rotations about an off-center point | [`openDoor()`](src/MyZone.cpp) swings the two door leaves by ±65° about their respective outer jambs. The three pivot calls are labeled in place. |
| Three reusable multi-part geometries, five placements each | [`artwork()`, `seat()`, and `bollard()`](src/GalleryGeometry.cpp) are reused 6, 11, and 14 times. Each object type has a distinct placement rule or table with varying yaw or scale. |
| Two closed handmade meshes with at least ten faces in one | [`ribbon()`](src/GalleryGeometry.cpp) emits 192 quads around a closed swept section. `galleryDoor()` and `foldedRoof()` use closed polygon extrusions. `ceramicVessel()` closes both the base and the interior bottom of the revolved profile. |
| Three nested local frames and twelve leaf-level parts | [`exhibitionHall() → hallRoof()`](src/MyZone.cpp) nests the hall, roof assembly, and individual roof bays. Each bay owns 14 separate mullions and a folded roof leaf. |
| City contract and static discipline | [`FoldGallery`](src/MyZone.cpp) loads the portrait and creates three procedural textures, compiles static geometry, and registers colliders during `init()`. Draw calls use classic OpenGL and the SDK. The plot uses zero additional lights and zero moving objects. No core or camera code is changed. |

## Math in code

The left door starts at `c = (−2, 0.18, 12.2)` in hall space. Its outer hinge is `p = (−1, 0, 0)` in leaf space. The hall origin is `h = (0, 0, −25)` in plot space. With homogeneous column vectors, the calls in `exhibitionHall()` and `openDoor()` give the following product.

```text
M = T(h) · T(c) · T(p) · Ry(−65°) · T(−p)
```

Read from right to left. Move the hinge to the origin, rotate the leaf about Y, restore the hinge in leaf coordinates, then place the leaf in the hall and the hall in the plot. As a check, applying the three pivot factors to `p` gives `p` back.

Use the front vertex at the upper-right chamfer in the mesh from `galleryDoor()`, where `v = (1, 2.50, 0.075, 1)`. For `Ry(θ)`, `x′ = cos(θ)x + sin(θ)z` and `z′ = −sin(θ)x + cos(θ)z`. Here `cos(−65°) ≈ 0.422618` and `sin(−65°) ≈ −0.906308`.

| Step | Position in metres, rounded to six decimals |
|---|---|
| `T(−p) · v` | `(2, 2.500000, 0.075000, 1)` |
| `Ry(−65°)` | `(0.777263, 2.500000, 1.844312, 1)` |
| `T(p)` | `(−0.222737, 2.500000, 1.844312, 1)` |
| `T(c)` | `(−2.222737, 2.680000, 14.044312, 1)` |
| `T(h)` | `(−2.222737, 2.680000, −10.955688, 1)` |

In an evidence build, a magenta sphere of radius 0.105 m was drawn directly in plot coordinates at the calculated position. It sits on the chamfer vertex. [Vertex verification image](report/door-vertex.jpg)

### Transform order experiment

The evidence build swapped `T(p)` and `Ry(−65°)` for the left leaf only. The faulty product becomes `Ry(−65°) · T(p) · T(−p) = Ry(−65°)` in leaf space. That rotates around the center of the bottom edge. The hinge shifts by approximately `(+0.5774, 0, −0.9063)` m and the leaf pulls away from its jamb. Both photographs use the same camera and time. The submitted scene uses the original order.

| Correct pivot | Swapped calls |
|---|---|
| ![The leaf is attached to the jamb](report/door-correct.jpg) | ![The leaf is displaced after the calls are swapped](report/door-swapped.jpg) |

### Hall hierarchy

```text
Plot coordinates
└─ Exhibition Hall       T(0, 0, −25)
   └─ Roof assembly       T(0, 8.35, −0.65)
      └─ Bay i (0–2)      T(18(i−1), 0, 0)
         ├─ Folded panel  S(17.7, 3.25, 24.8)
         ├─ Glazing, bronze ridge, end trim  T(local center) · S(part size)
         └─ Mullion j (0–13)
                          T(9.17, 1.42, 1.78(j−6.5)) · S(0.15, 2.48, 0.13)
```

All child placements use their immediate parent's coordinates. Change `kHall` to move the entire assembly, including furniture and colliders. Nonuniform scale occurs at the part level.

## Bonus techniques

### Static display list

`FoldGallery::init()` records the full site once using `GL_COMPILE`. `draw()` replays the list, with a direct-drawing fallback for allocation failure. For the performance experiment, the same scene was built with display-list allocation bypassed and the two builds were checked in alternation.

On the same Apple M5, the median of three 90-frame checker averages was 2.730 ms with direct submission and 2.604 ms with the display list, a reduction of about 5%. These timings were recorded before the foliage reduction; current checker measurements are listed below.

Before the final taped-frame removal, the Windows Release build with Ninja and g++ 13.2 passed `check team06` and lint on 2026-12-05. That Intel UHD Graphics run measured 73,956 vertices per frame, four textures, and 203 colliders, with an average `draw()` time of 5.28 ms and zero failures or warnings. The subsequent frame removal was not rebuilt or tested at the user's request; these measurements describe the preceding revision.

### Canopy shear

`pavilionCanopy()` applies a shear to the Print Room awning using `glMultMatrixf()`. With `k = +0.23`, a point at depth `z` slides by `+0.23z` along X. The two posts under the awning are placed using the same rule.

```text
    ⎡ 1  0  k  0 ⎤
A = ⎢ 0  1  0  0 ⎥
    ⎢ 0  0  1  0 ⎥
    ⎣ 0  0  0  1 ⎦

OpenGL column-major array
[ 1,0,0,0,   0,1,0,0,   k,0,1,0,   0,0,0,1 ]
  indices 0–3   4–7       8–11      12–15
```

The shear coefficient is at index 8. Only X uses Z; Y, Z and w pass through.

### Recursive plant

`gardenTree()` calls `branch()` at depth 3. Each nonterminal branch places two shorter branches on its curved centerline and rotates them about Y and Z. The result is seven tapered branches and four terminal sprays of nine folded leaves per tree. Leaves follow a golden-angle spiral and attach to the branch by stems. Each tree submits `56 + 6 × 44 + 36 × (24 + 2) = 1,256` immediate-mode vertices, or 1,728 triangle corners and line endpoints after expanding the bark strips and caps. The site contains eight recursive outdoor trees, plus the separate bare-tree sculpture inside the hall.

### Surface of revolution

`ceramicVessel()` uses nine `(radius, height)` samples and nine angular slices for the six small downlight housings in `facetedCeiling()`. Each is scaled and turned upside down to form a metallic reflector. The function computes `Ry(θ) · (r, y, 0) = (r cos θ, y, −r sin θ)` for every ring and joins successive rings with quads. The final samples roll inward across the rim and descend to the inside floor. The inner and outer bottoms are capped with triangles. Small white disks at the openings suggest lamps without adding OpenGL lights.

## CityLab views

The current interior PNGs above use CityLab's `--screenshot` command at fixed noon camera poses. Current gate and aerial PNGs come from the checker. Original F12 images remain as historical evidence for the unchanged door experiment, Print Room, ribbon, and mosaic.

- [Current gate at a visitor’s eye height](report/gate-current.png)
- [Current aerial view](report/aerial-current.png)
- [Close view of *Unfolding*](report/ribbon.jpg)
- [Red Room interior](report/red-room.png)
- [Optical corridor](report/optical-corridor.png)
- [Uncanny tree](report/uncanny-tree.png)
- [David Lynch portrait](report/lynch-portrait.png)
- [Print Room interior](report/print-room.jpg)
- [Faceted main-hall ceiling](report/faceted-ceiling.png)
- [Backrooms installation](report/backrooms.png)
- [Mosaic Terrace](report/mosaic-terrace.jpg)

## Contributions and sources

| Member | Confirmed contribution |
|---|---|
| Arian Kheirandish | Supplied the assignment and confirmed both member records. Individual implementation contributions are pending confirmation. |
| Sadra Shadmehry | Individual contributions are pending confirmation. |

The zone uses CityLab SDK primitives and original geometry, plus the user-supplied David Lynch portrait listed in [`assets/README.md`](assets/README.md). There are no imported 3D models.

For the surreal interior revision, the user supplied visual references to the Red Room and tree in David Lynch and Mark Frost's *Twin Peaks*, optical checkerboard-floor and vortex photographs, a striped room/ceiling photograph, a faceted metallic ceiling, and Backrooms-like yellow interiors. These guided the original geometry and are not bundled as textures. Only the David Lynch portrait is bundled and displayed unchanged; its photographer and license were not supplied. OpenAI Codex translated the user's art direction into C++ geometry, generated the three material textures, built the maze and ceiling, integrated the portrait, adjusted the foliage budget, updated this documentation, built with Ninja/g++, and ran CityLab checks and collision-path measurements. The statue and furniture are original simplified interpretations, not imported replicas. Confirm individual contributions above and disclose any tools used for the earlier work before submission.
