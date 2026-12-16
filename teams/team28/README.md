# team28 · Car Factory

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| AmirHossein Motaghian | 40131043 | amirhossein2831 |
| Mobin Zaki | 40131017 | MobinZ16 |

## Place

- Plot: EN-4, Energy and Industry district, 80 × 100 m
- Place from `city/places.json`: `car-factory`
- The plot is an automobile production campus. The entrance drive leads from the street gate to the assembly hall. A marked crossing connects the paint shop and administration office, and outer service paths link back to the loading yards. Near the gate, visitors can see a finished car and a robot display beside the drive, across from a canopy and parking area.

## Site plan

![Labeled overhead map of the EN-4 car factory](report/plan.jpg)

The main drive meets the assembly hall's roll-up door at local `z = -8 m`. At `z = 20–24 m`, the crossing connects to the paint shop and office approaches, which end at their front façades (`z = 17.5 m` and `z = 14 m`). Separate spurs reach the display and the canopy. The loading pads repeat on a 10 m grid in the rear yards; marked parking, planted islands and the central drive break up the rest of the site.

For Table 1, row 1, a separate check of the footprints on a 0.5 m grid found a largest empty axis-aligned square of **12 × 12 m**. This treated plain grass and gravel as empty and counted only buildings, paths, parking, loading pads, display areas and planted beds as occupied. CityLab checks boundaries and gate access, not empty-area coverage.

## Phase 1 checklist

All functions below are in [`src/MyZone.cpp`](src/MyZone.cpp).

| Table 1 requirement | Implementation |
|---|---|
| Ground and paths | Full 80 × 100 m plot with connected approaches and distinct uses; see the site plan and `drawScene`, `pedestrianNetwork`, `logisticsYards`, `parking` and `landscape`. |
| Main structures | `assemblyHall`, `paintShop` and `office` each have at least eight modeled parts. Their main volumes stand 16 m, 10 m and 6 m high, respectively. |
| Landmark | `robotLandmark` has eight modeled parts above a pedestal and reaches 11.25 m above ground. It faces the gate. |
| Transformations | `box` uses translation, rotation and non-uniform scale for building walls, roofs and doors. `robotLandmark` turns the arms about Z and the lower strut about X. |
| Pivot rotation | `hingedDoor` rotates two doors by ±28° around their off-center hinge points. |
| Reuse | `tree` (16 instances), `lamp` (8) and `crate` (32) are placed by loops with varied positions, rotations and, for trees, scales. |
| Custom meshes | `carBody` is a closed 12-triangle mesh. `sawRoof` is a closed six-quad wedge used on the canopy. |
| Hierarchy | `assemblyHall` has three bays with 48 window pieces across the front and back, plus nine two-part machine assemblies. |

## Math in code

In `visitorDisplay`, the car body uses `M = T(12, 0.86, 35.65) · R_y(-12°)`. The rightmost factor acts first: the car turns about its own Y axis, then the translation positions it on the display. Each door adds `T(p) · R_y(side × 28°) · T(-p)` in car-local space, where `p = (0.85, 0.45, side × 0.87)` and `side` is `-1` or `+1`. The first operation on a vertex subtracts the hinge position; the last adds it back, so the hinge itself stays fixed.

### Manual vertex check

Take vertex `v[6] = (1.55, 1.00, 0.75)` from `carBody`. For `θ = -12°`, `cos θ ≈ 0.978148` and `sin θ ≈ -0.207912`:

1. Rotate: `x′ = 1.55 cos θ + 0.75 sin θ ≈ 1.360195`, `y′ = 1.00`, `z′ = -1.55 sin θ + 0.75 cos θ ≈ 1.055874`.
2. Translate: `(x′ + 12, y′ + 0.86, z′ + 35.65) ≈ (13.360195, 1.86, 36.705874)` in plot coordinates.

![Cyan debug sphere centered on the calculated car-body vertex](report/vertex.jpg)

The cyan sphere was drawn directly at the calculated plot coordinates, outside the car's transform. It was removed after the screenshot.

### Transform-order experiment

| Before: `T · R_y` (submitted) | After swapping: `R_y · T` (experiment only) |
|---|---|
| ![Car on its display platform](report/order-before.jpg) | ![Car displaced toward the drive after swapping the transforms](report/order-after.jpg) |

With `T · R_y`, the car rotates in place before it is moved onto the platform. With `R_y · T`, the translation is also rotated about the plot origin, bringing the car toward the drive while the pedestal and robot stay put. Both screenshots use the same camera. The submitted code keeps `T · R_y`.

### Assembly hall hierarchy

```text
Assembly hall root: T(0, 0, -22)
├── Shell, roof and roll-up door: hall-local transforms
└── Bay i = -1, 0, 1: T(9i, 0, 0)
    ├── Front/rear window pieces: T(xj, 9, ±14.15) · S(size)
    │   xj = (j - 1.5) × 2.15, j = 0…3; trim is offset 0.07 m in -Z
    └── Machine station k = -1, 0, 1: T(3k, 2, 3i)
        ├── Body: S(2.4, 4, 2)
        └── Trim: T(0, 2.1, 1.05) · S(1.4, 1.1, 0.08)
```

Moving the hall root carries all bay, window and machine transforms with it.

## Validation status

Staff registered `team28` for `car-factory`. `python3 tools/citylab.py check team28` now runs on **EN-4** and passes. The accompanying lint run reports no rule violations.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Car-factory campus, custom meshes, hierarchy and reusable parts | Implemented |
| 2 | | |
| 3 | | |

## Keys

No team-specific keys. The plot uses the standard CityLab controls.

## Sources and licences

No third-party models, textures or images are included in this team folder. The report images are captures of the factory running in the [course-provided CityLab project](https://github.com/MajidNami/Computer-Graphics-Fall-2026), which also provides the SDK and surrounding city. The [project README](../../README.md) lists the licences for its bundled dependencies. The course-provided `assets/README.md` is a template, not an imported asset.

## Contributions and AI tools

- **AmirHossein Motaghian (`amirhossein2831`):** Worked jointly with Mobin on the factory design, implementation, testing and review. AmirHossein handled the Git commits and PR submission through his GitHub account and coordinated the EN-4 registration with course staff.
- **Mobin Zaki (`MobinZ16`):** Worked jointly with AmirHossein on the factory design, implementation, testing and review. The work was collaborative rather than divided into separately owned components.
- **OpenCode (AI coding assistant):** Used to automate parts of the workflow, speed up implementation and testing, and help prepare screenshots and the report. Both teammates checked the implementation and reviewed the resulting scene and checker output.

## Verified screenshots

- [Front view](report/front.jpg)
- [Aerial view](report/aerial.jpg)
- [Street view at visitor eye height](report/street.jpg)
- [Night view](report/night.jpg)
- [Robot landmark close-up](report/landmark.jpg)

## Local checker result

On **EN-4**: **PASS (0 failures, 0 warnings)**. The plot drew 22,032 of the allowed 100,000 vertices per frame. All vertices stayed within bounds, the 10 m gate was open, and OpenGL state was balanced.
