# Team 19 · Hospital campus

Phase 1 — Build the Plot

| Name | Student ID | GitHub login |
|---|---|---|
| Mustafa Sadiqi | 40131436 | itsmustafa119 |
| Mustafa Qasimi | 40231449 | mustafaqasimi |

## Idea and site plan

We designed plot `SV-1` as an 80 × 100 m hospital campus. The gate frames the three-floor main hospital and leads directly into a pedestrian promenade. A coral emergency department and ambulance forecourt sit to the visitor's left. A teal outpatient clinic sits on the opposite side, reached by the same crosswalk. The medical-cross beacon identifies the campus from the street. Small gardens, shelters, benches, ramps, and marked parking bays make the grounds legible at walking scale.

```text
              BACK OF PLOT (−z)
 ┌────────────────────────────────────────────┐
 │             Tree-lined rear edge           │
 │   Garden     A. Main hospital     Garden   │
 │                    │                       │
 │ B. Emergency      walk      C. Outpatient  │
 │    department      │           clinic      │
 │ ─ Ambulance bay ─ Crosswalk ─ Clinic plaza │
 │   Parking          │      D. Beacon / bays │
 │   Garden           │            Garden    │
 └─────────────────  GATE  ──────────────────┘
               STREET / TRAM (+z)
```

![Aerial view locating the three buildings and pedestrian crosswalk](report/aerial.png)

## Table 1 coverage

All functions listed below are in [src/MyZone.cpp](src/MyZone.cpp).

| Requirement | Campus implementation | Where to look |
|---|---|---|
| Designed ground and routes | Full plot surface, central promenade, crosswalk, three approach ramps, parking, garden pockets and perimeter planting. The ground is broken up by walks, beds, building footprints, and rows of trees. | `drawGround`, `drawGardens`, `entrance` |
| Three main structures, eight pieces each, one at least two floors or over 8 m | Main hospital with three floors and an 11.1 m shell, plus the emergency department and outpatient clinic. For each annex, the shell supplies six shapes, the entry supplies more than eight, and the four windows supply 16 more. | `mainHospital`, `annex`, `shell`, `entrance` |
| Street-visible object at least 4 m tall, five pieces | 5.08 m medical beacon with eight pieces: plinth, pedestal, column, sign panel, two cross arms, cap, and chamfered badge. | `beacon`, `medicalCross`, `badge` |
| Translation, rotation, nonuniform scaling and non-Y rotation | `box` translates and sizes every box from unit geometry. Example three-axis scales include the main hospital shell (38.4, 11.1, 25), its façade band (36.9, 0.38, 0.48), and the lamp head (0.49, 0.18, 0.25). The emergency canopy turns about X, and the ambulance wheels turn about Z. | `box`, `annex`, `ambulance` |
| Two off-centre rotations | The clinic door turns −32° about its left hinge at (−0.62, 0, 0). The raised parking barrier turns 57° about its pin at (−1.30, 1.4, 0). Both explicitly use `T(p) R T(−p)`, with fixed angles. | `fixedDoorLeaf`, `raisedBarrier` |
| Three own geometries, five or more instances each | 40 four-piece window modules (including rotated hospital side windows), 20 multi-piece planter modules, and 10 five-piece lamp modules. The planter and lamp instances vary in yaw and scale. | `windowModule`, `planterModule`, `lampModule`, `drawGardens`, `drawForecourt` |
| Two closed handmade shapes, one with ten or more faces | The chamfered prism has eight side faces and two caps (20 rendered primitives: eight quads and 12 cap triangles). The entry ramp is a five-face closed wedge. Both use explicit vertices, outward winding, and face normals. | `chamferedPrism`, `rampMesh` |
| Hierarchy of at least three levels and 12 leaf components | The main hospital's three floor frames contain 24 façade window modules, each with four leaf shapes. Moving its building frame moves the floors and their windows together. | `drawBuildings`, `hospitalFloor`, `windowModule` |

## Math in code

### Calculating a vertex by hand

The beacon is placed at plot-local `(9.2, 0, 32.5)`, and the badge uses the following transform in `badge()`. Coordinates are metres and column vectors multiply on the right:

```text
M = T(9.2, 0, 32.5) · T(0.88, 4.30, 0.46) · Ry(90°) · S(0.46, 0.90, 1.30)

v      = (0.50, 0.50, 0.30, 1)       top corner of the prism
S v    = (0.23, 0.45, 0.39, 1)       size the badge
Ry S v = (0.39, 0.45, −0.23, 1)      turn it in the XZ plane
T Ry S = (1.27, 4.75, 0.23, 1)       offset it in the beacon frame
M v    = (10.47, 4.75, 32.73, 1)     place it in the plot frame
```

The report build draws a small magenta sphere at the independently calculated position. The sphere sits on the badge's top corner in the original transform order.

![Original order with the magenta sphere on the badge corner](report/transform-before.png)

### Swapping rotation and translation

Swapping the badge translation and rotation gives `T(beacon) · Ry(90°) · T(offset) · S`. The rotation now also acts on the offset. The same vertex moves to plot-local `(10.05, 4.75, 31.39)` while the magenta reference stays at `(10.47, 4.75, 32.73)`. The camera and all other geometry are held fixed across the two captures. `kReportMode` selects the before (1) and after (2) views. The submitted default (0) uses the original transform and hides the marker.

![Swapped order with the magenta sphere still at the original position](report/transform-after.png)

### Main hospital model hierarchy

```text
Plot-local frame
└─ Main hospital: T(structure.x, 0, structure.z)
   ├─ Ground floor: T(0, 1.97, front + 0.14)  [6 window bays]
   ├─ Middle floor: T(0, 5.70, front + 0.14)  [9 window bays]
   └─ Upper floor:  T(0, 9.34, front + 0.14)  [9 window bays]
      └─ Window bay: T(bay × 3.75, 0, 0)
         ├─ Frame:      T(0, 0, 0)           · S(2.65, 1.90, 0.14)
         ├─ Left pane:  T(−0.64, 0, 0.085)  · S(1.15, 1.64, 0.06)
         ├─ Right pane: T( 0.64, 0, 0.085)  · S(1.15, 1.64, 0.06)
         └─ Sill:       T(0, −1.0, 0.12)    · S(2.85, 0.11, 0.37)
```

## Walkthrough views

![Visitor-eye view from the street gate](report/gate.png)

![Close-up of the medical-cross beacon](report/beacon.png)

The aerial view is under **Idea and site plan**. The gate, aerial, and beacon images were captured in CityLab with F12. The transform comparison images use CityLab's scripted screenshot option.

To reproduce the comparison, select report mode 1 or 2 and run the following command. Change the filename for the second capture, then restore mode 0.

```powershell
rtk python tools\citylab.py run team19 --camera "-93.5,5.8,101,146,-13" --time 14 --time-scale 0 --frames 3 --screenshot teams/team19/report/transform-before.png
```

## Verification

From the repository root:

```powershell
rtk python tools\citylab.py run team19
rtk python tools\citylab.py check team19
```

The checker verified the entrance, plot boundaries, static geometry, and balanced OpenGL calls. The scene uses four collision boxes and no texture files or zone-owned lights. The modeled campus covers exterior routes and building façades.

## Contributions and sources

- Mustafa Sadiqi confirmed the team assignment, supplied the course brief and team registration details, and directed the Phase 1 hospital implementation and report.
- Mustafa Qasimi reviewed the hospital site layout.
- OpenAI Codex assisted with the Phase 1 design, C++ implementation, report, and CityLab verification. Both members should review the code and be prepared to explain the transforms during the course demonstration.
- CityLab supplied its SDK, shared city scenery, and the plot gate. The team's geometry is procedural and uses no external models, images, or textures.
