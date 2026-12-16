# team15 · Railway Station

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Elena Hedayatshode | 40231054 | elenahedayat |
| Mobina Kavusi | 40231046 | Mobinaamk |

## Place

- Plot: TR-1, 160 × 100 m. Topic: Railway Station (`railway-station`).
- A pedestrian axis leads from the street through the central glazed terminal to a raised side platform. A compact tower sits beside the east wing, and the train is reached from the platform without crossing the track. Quiet lawn panels, flush paths and four trees frame the plaza. Perimeter walls connect to both terminal wings and enclose the platform side; the public walking route passes through the central hall.
- The four main modeled structures are the terminal, platform, control tower and passenger train.

## Phases

| Phase | Scope | Status |
|---|---|---|
| 1 | Four static railway structures and supporting site geometry | Native arm64 build and lint passed. Native OpenGL review pending. |
| 2–3 | — | Pending |

## Keys

Click to look around, use W/A/S/D or arrow keys to walk, F9 to switch camera mode, Q/E to descend/ascend in fly mode, F4 for the map, F10 to hide the HUD and F12 to save a PNG in `screenshots/`.

## Layout

```text
                              REAR (-Z)
    buffer =========== locomotive + 3 cars =========== buffer
              platform / boarding step / canopy
                            stairs  ramp
                     rear pedestrian apron
        lawns          MAIN TERMINAL        CONTROL TOWER
        lawns            entrance plaza         lawns
                              GATE
                             STREET (+Z)
```

| Position on TR-1 | Plot-local dimensions or coordinates |
|---|---|
| Entrance and circulation | 10 m gate at Z=50. Centre line X=0 passes through the concourse at Z=6. |
| Terminal | 116 × 22.4 m base, two storeys, about 9.25 m high, front facing +Z. |
| Control tower | Centre (69.2, 14) in XZ; 8 m lower shaft, 12.77 m to antenna top. |
| Platform | 132 × 11 m deck, centre Z=-28, deck height 0.95 m, 112 m canopy. |
| Train and rails | Axis Z=-35.3. Rail head Y=0.35. Nominal gap from the 3 m body to the platform edge is 0.30 m; the footboard reduces the gap at the open door. |

## Assignment coverage

| Requirement | Evidence |
|---|---|
| Whole plot, gate and circulation | `Ground.cpp`, `Layout.h`, `MyZone.cpp` cover the site and connect the entrance, terminal, tower, platform and first boarding vestibule. Verify appearance and open areas overhead in the native viewer. |
| Four main models with at least eight components each | Terminal has 424 window leaf boxes alone. Tower has 52 window leaf boxes. Platform has 16 canopy columns in addition to its roof, deck, access and fixtures. Train has 32 wheels, 16 axles and eight bogie frames before counting the body, nose, doors and windows. |
| Landmark | Facade clock backplate 4.27 m high, clock case diameter 4.14 m. 20 components include the backplate, side trim, housing, face, twelve hour marks, hands and hub. The housing independently exceeds 4 m in diameter. The assembly is mounted to the entrance facade and its backplate spans approximately Y=4.62–8.89 m. The existing official street screenshot shows the assembled design before the final contact fixes. |
| Basic transformations | `place` translates and rotates. `box` scales unit boxes. The deck, canopy crossbeam and facade clock backplate each use three unequal scale factors. Wheels and platform braces rotate about X. |
| Off-centre rotations | Terminal door uses Y rotation at 32 degrees and train door uses Y rotation at 78 degrees. Each uses `T(p) R T(-p)` and remains static. |
| Reusable composites | 169 CustomWindow instances (106 terminal, 13 tower, 50 train), six CustomLamp instances and six CustomBench instances. Windows vary in size and yaw, while lamps and benches vary in yaw. |
| Closed meshes | `Railway.cpp::canopy` has 16 sections and 66 closed-shell faces with inner and outer skins, end faces and eave closures. `nose` has 12 outward triangles across six panels. |
| Hierarchy | Terminal root → floor → window assembly → four rendered leaves. Train root → vehicle → bogie → wheel and axle assemblies. |
| Code and host | C++17, fixed-function drawing, balanced matrix stack, plot-relative placement, colliders registered in init, const draw. |

## Math in Code

### Architectural placement and scale

The two wings and central hall span 116 m, or 72.5% of the 160 m plot. The terminal takes its plot-space root from `drawStation`: `T(0,0.02,6) S(1,1,0.8)` on TR-1. The clock centre at terminal-local `(0,6.73,14.48)` therefore lies at plot coordinates `(0,6.75,17.584)`. CityLab supplies the plot-to-city transform. The clock cylinders rotate 90 degrees about X to face the forecourt along positive Z. The clock backplate scales a unit box by `(4.45,4.27,0.28)` before terminal depth scaling.

### Terminal entrance door

In `Station.cpp::terminalDoor`, the inner transform is `T(p) Ry(32°) T(-p)` where `p=(-0.95,0,0)` in the leaf frame. With column vectors the rightmost translation acts first. In homogeneous coordinates, the rotation rows are `[c,0,s,0]`, `[0,1,0,0]`, `[-s,0,c,0]`, and `[0,0,0,1]` where `c=cos(32°)` and `s=sin(32°)`. The terminal applies an architectural depth scale of 0.8 before the local door placement. These transforms give the leaf frame a plot-space origin of `(-2.97,1.59,17.176)`. The train's leaf has its own hinge at `(-0.65,0,0)`, with `Ry(78°)`.

For the transformation-order experiment, the door was captured with `swapDoorTransforms=false` and then with `swapDoorTransforms=true`. The alternate local composition is `Ry(32°) T(p) T(-p)=Ry(32°)`. In the normal order, the door rotates around its hinge at `(-0.95,0,0)`. In the swapped order, the translations cancel and the door rotates around its local origin instead. The two captures are included in `report/door-normal.png` and `report/door-swapped.png`. The source toggle is restored to `false`.

For a worked vertex take the handle-side top-front corner of the door slab, `v=(0.95,1.225,0.065,1)`. The translation matrices use identity axes with last columns `(-0.95,0,0,1)` and `(0.95,0,0,1)` for `T(p)` and `T(-p)`. Multiplying with the rotation above gives the local vertex `(-0.95+1.9c+0.065s,1.225,-1.9s+0.065c,1)`. Apply `T(0,.02,6) S(1,1,.8) T(-2.97,1.57,13.97)` to obtain plot coordinates `(-2.274264,2.815000,16.414621)`. With the swapped order the observed vertex is `(-2.129910,2.815000,16.817360)`. The CPU probe executed both actual render paths using a temporary copy of Station.cpp for the alternate order and detected the corresponding vertex in each run.
### Locomotive vertex

Take the actual nose vertex `v=(2,-1,-1.25,1)` in `Railway.cpp::nose`. Its transform on TR-1 is `T(-9.6,0,-35.3) T(-31,0,0) T(-11,2.65,0) Ry(180°)`. From right to left:

1. Rotation yields `(-2,-1,1.25,1)`.
2. Nose placement yields `(-13,1.65,1.25,1)`.
3. Locomotive placement yields `(-44,1.65,1.25,1)`.
4. Train placement yields `(-53.6,1.65,-34.05,1)`.

The verification marker was enabled temporarily in `Railway.cpp::drawRailway` to confirm the calculated plot coordinate. The resulting capture is available at `report/vertex-marker.png`. The source toggle is restored to `false`.

### Hierarchy

```text
Plot
  Terminal T(0,.02,6) S(1,1,.8)
    Floor T(0,2+4*floor,0)
      Window T(window centre) Ry(facade yaw)
        Frame / glass / two mullions T(leaf centre) S(leaf dimensions)
  Train T(-9.6,0,-35.3)
    Vehicle T(vehicle offset,0,0)
      Bogie T(bogie offset,0,0)
        Wheel T(wheel centre) Rx(90 degrees)
```

The central terminal path has three nested parent-to-child steps from the terminal root to the window leaf and four nodes counting both ends. The central block contributes 50 windows × four leaves = 200 window parts. The wings add 56 windows × four leaves = 224, giving 424 terminal window parts. Four trees share the same landscape definition. The six lamps use the shared lamp definition across the forecourt and platform.

## Architectural construction review

The front canopy columns sit outside the entrance stair footprint and have their own concrete plinths. The columns meet the canopy underside. The control tower cap bears on the shaft, and the clock face and hub slightly overlap their supporting parts to avoid visible seams.

The hour marks now overlap the clock face by 2.5 mm in the clock frame. The face ends at Z = 0.342 m and the rear of each marker sits at Z = 0.3395 m.

## Static site circulation

The plaza, hall and rear apron are on the official entrance axis. Wall sections continue from both wings to the plot limits, with returns along the sides and rear. Matching SDK colliders block bypasses in the standard walking mode. The tower entrance remains in the public forecourt. Flush bands and pavement joints break up the forecourt, apron and open ground at intervals of less than 20 m; review their appearance in the overhead view.

## Validation and report images

- Local CityLab check and lint both pass. The project builds, runs for 90 frames without exceptions, and satisfies the local geometry, performance and structural checks.
- Independent CPU audit of real SDK shape calls: 61,578 triangle corners, zero out-of-bounds vertices, 44 colliders and balanced matrix stack. The SDK collision probe confirmed that approaches around both wings and from beyond the side and rear boundaries were blocked in walking mode. The SDK collision solver verified routes through the gate and terminal, up the platform stairs and ramp, into the tower and into the train vestibule.
- The `report/` directory contains the project views, terminal door transformation captures and locomotive vertex marker verification. The source toggles used for the experiments are restored to their normal settings.

## Sources and contributions

Elena Hedayatshode implemented the railway geometry in `Railway.cpp`, developed the railway details in `Details.cpp` and declared their interfaces in `Details.h`. She defined the project layout in `Layout.h`, documented the railway geometry in `README.md`, and added the initial project screenshots to `report/`.

Mobina Kavusi implemented the station and site components in `Station.cpp`, `Ground.cpp` and `MyZone.cpp`, and added the reusable lettering implementation in `Lettering.cpp`. She also added `team.json` and `assets/README.md`, and revised `README.md` to document the architectural calculations and project provenance.

The initial team archive and official CityLab SDK/assignment supplied the starting point. OpenAI ChatGPT assisted with the initial draft, and OpenAI Codex assisted with code development and revisions. The project uses procedural geometry and original block lettering.

## Archived official checker views

These four original CityLab checker captures document the shared initial version before the architecture contact fixes.

[Front](report/front.png) · [Aerial](report/aerial.png) · [Street](report/street.png) · [Night](report/night.png)
