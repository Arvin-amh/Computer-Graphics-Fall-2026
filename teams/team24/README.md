# team24 · Central Prison (زندان مرکزی) — Phase 1: Build the Plot

> All code, assets, and documentation for **team24** reside strictly inside `teams/team24/`. No file outside this folder was modified.

## 1. Team Members & Plot Identity

| Name | Student ID | GitHub |
|---|---|---|
| Ali Mohammadi (علی محمدی) | `40331044` | `AliMhM20` |
| Mehrad Mahdavi (مهراد مهدوی) | `40224056` | `mehrabear` |

- **Plot ID**: `SV-6` (`80 × 100 m`, height limit `40 m`, underground limit `-5 m`; **100% plot-adaptive** via `ctx.plot()` `width` / `depth` so moving to larger plots such as `80 × 200 m` scales automatically without overlapping geometry)
- **Assigned Place (`city/places.json`)**: Originally *Weather Station* — updated to **Central Prison (`زندان مرکزی` / `Central Prison`)** with Teaching Assistant approval (`team.json` updated accordingly).
- **The Concept in One Paragraph**:
  Plot `SV-6` models a multi-level, fully enterable maximum-security **Central Prison** spanning underground solitary confinement (`-3.60 m`), ground courtyard facilities, a 5-story housing tower, and a functional rooftop aviation/communications deck (`~31.8 m` apex, inside the `40 m` envelope). Visitors enter through the `+z` street gate (`10.8 m` clear opening) between mirrored **Security Gatehouses** (`SECURITY GATE`) with pivoted boom barriers and past a **Front-East Armored Prison Transport Van Bay**, advancing through a **Central Plaza Inspection Checkpoint Arch** toward the 2-story **Administration & Visitation Building** (west wing with reception, walkable 13-step stairs, upper offices, and 6-intercom sealed **Visitation Hall**) and the centerpiece **5-Story Cellblock** (`CELLBLOCK`). The Cellblock rises across 5 above-ground levels (`y = 0.50 m` to `18.00 m`) holding `30` furnished cells (`6` per floor) with hinged open barred doors, walkable scissor switchback staircases climbing cleanly floor-by-floor all the way to the **Accessible Rooftop Helipad (`H`) & Stair Penthouse**, and a `13.8 m` tall **Communications & Radar Lattice Spire** (`31.8 m` total elevation). Beneath the Cellblock (`y = -3.60 m` to `0.00 m`) sits an **Underground Solitary Confinement Basement** (`4` steel-doored solitary cells + basement control desk + 12-step concrete descent stairwell cleanly cut through the plaza slab, inspectable in Fly mode `Tab` or visible from above behind Ground-Floor guardrails). Two top-caged prisoner corridors branch off the Cellblock to the East **Exercise Yard** (basketball court, bleachers, calisthenics/weight gym, and 4 payphone stalls) and West **Visitation Hall**, framed by precast concrete **Perimeter Security Walls** topped with razor wire, four **truss Watchtowers** (`14.4 m`), **recursive L-system trees**, a **`glMultMatrixf` sheared waiting shelter**, and twin symmetrical **checkered Water Towers** (`Ry` surfaces of revolution) in fenced rear compounds.

---

## 2. Top-Down Annotated Site Plan

![Annotated Top-Down Site Plan](report/aerial_map.jpg)

Every region of the `80 × 100 m` plot is paved, curbed, or grassed using textured procedural mowing stripes (`createGrassTexture`), leaving **zero empty patches** larger than `20 × 20 m`, and linking the open `+z` street gate to all structures and interiors.

---

## 3. Minimum Requirements Checklist (جدول حداقل‌ها)

| Section & Requirement | Value in `team24` Plot | Source File(s) & Function(s) |
|---|---|---|
| **1 · Ground & Paths** (No empty patch `> 20×20 m`; plot-adaptive) | Plot-adaptive `ctx.plot()` asphalt base with basement stairwell cutout + `256×256` striped lawn beds, `10.8 m` driveway, central checkpoint plaza, Armored Van bay, patrol roads & 2 prisoner corridors | [`Perimeter.cpp`](src/Perimeter.cpp) (`createGrassTexture`, `drawGround`), [`MyZone.cpp`](src/MyZone.cpp) (`init`, `buildLawnLayout`) |
| **1 · Main Structures** (`>= 3` themed buildings, `>= 2` floors or `> 8 m`, full vertical envelope) | **7 major assemblies**: ① **5-Story `Cellblock`** (`18 m` building + **`-3.6 m` Underground Solitary Basement** + **Rooftop Helipad & `31.8 m` Radar Spire**, `> 140` parts), ② 2-Story `Admin & Visitation Building` (`8.2 m`), ③ 4× `Watchtowers` (`14.4 m` each), ④ 2× `Security Gatehouses`, ⑤ Central Plaza `Checkpoint Arch` & `Armored Transport Van Bay`, ⑥ Fenced `Exercise Yard`, ⑦ 2× Checkered `Water Tower Compounds` (`13.7 m`) | [`Cellblock.cpp`](src/Cellblock.cpp), [`AdminBuilding.cpp`](src/AdminBuilding.cpp), [`Watchtower.cpp`](src/Watchtower.cpp), [`Gatehouse.cpp`](src/Gatehouse.cpp), [`Courtyard.cpp`](src/Courtyard.cpp) |
| **1 · Landmark Feature** (`>= 5` parts, `>= 4 m` tall, visible from street) | Twin `Security Gatehouses` + `14.4 m` corner `Watchtowers` + centerpiece **5-Story `Cellblock` crowned with Rooftop Helipad & `31.8 m` Radar/Comms Spire** + twin checkered `Water Towers` | [`Cellblock.cpp`](src/Cellblock.cpp) (`drawCellblock`, `drawRooftopCommsRadarTower`), [`Watchtower.cpp`](src/Watchtower.cpp) (`drawWatchtower`), [`Gatehouse.cpp`](src/Gatehouse.cpp) |
| **2 · Base Transforms** (`T`, `R`, `S`, non-uniform `S >= 3`, non-Y `R >= 1`) | Applied throughout all modules; non-uniform `glScalef` on walls, girders, slabs, van, signs, curbs; non-Y rotations on `drawBoomBarrier` (`Z`), `drawSearchlight` (`X`), `drawBasketballHoop` (`X`), perimeter Y-arms (`X`), `drawRadarLatticeBeam` (`X`), and `drawRecursiveBranch` (`Z`) | [`Gatehouse.cpp`](src/Gatehouse.cpp#L254), [`Watchtower.cpp`](src/Watchtower.cpp#L319), [`Perimeter.cpp`](src/Perimeter.cpp#L341), [`Courtyard.cpp`](src/Courtyard.cpp#L625), [`Cellblock.cpp`](src/Cellblock.cpp#L141) |
| **3 · Pivot Rotation `T(p)·R·T(-p)`** (`>= 2` parts with inline comments) | **4 distinct parts**: ① East & West Boom Barriers (`drawBoomBarrier`), ② Gatehouse Booth Entry Doors (`drawOpenBoothDoor`), ③ Admin Entry Door (`drawPivotedEntryDoor`), ④ Cellblock Hinged Iron Cell Doors (`drawOpenCellDoor`) | [`Gatehouse.cpp`](src/Gatehouse.cpp#L68-L70), [`Gatehouse.cpp`](src/Gatehouse.cpp#L253-L255), [`AdminBuilding.cpp`](src/AdminBuilding.cpp#L483-L485), [`Cellblock.cpp`](src/Cellblock.cpp#L46-L48) |
| **4 · Geometry Reuse** (`>= 3` multi-part functions, `>= 5` varied instances) | **5 reused multi-part models**: ① `drawPrisonTree` (`6` instances, varied yaw & scale), ② `drawSecurityLampPost` (`12` instances, varied yaw & height), ③ `drawBarredWindowFrame` (`~110` instances across 3 buildings), ④ `drawOpenCellDoor` & `drawPrisonCellFurniture` (`30+` cells), ⑤ `drawOfficeDeskSet` / `drawFencePostAssembly` | [`Courtyard.cpp`](src/Courtyard.cpp), [`BuildingShared.cpp`](src/BuildingShared.cpp), [`Cellblock.cpp`](src/Cellblock.cpp), [`MyZone.cpp`](src/MyZone.cpp) |
| **5 · Hand-Built Closed Shapes** (`>= 2` custom vertex shapes in use, `>= 1` with `>= 10` faces) | **5 closed CCW shapes**: ① `drawOctagonalTowerRoof` (`48` faces = `32` quads + `16` tris), ② `drawSteppedPorch` (`18` faces), ③ `drawWaterTower` Revolved Tank (`90` quads + `10` apex tris, `kSlices = 10`), ④ `drawConcertinaCoil` 3D helical wire, ⑤ `drawRecursiveBranch` + `drawLeafOctahedron` prisms (`glNormal3f(0,1,0)` set) | [`Watchtower.cpp`](src/Watchtower.cpp#L230), [`AdminBuilding.cpp`](src/AdminBuilding.cpp#L423), [`Courtyard.cpp`](src/Courtyard.cpp#L602) |
| **6 · 3-Level Hierarchy** (`>= 1` structure, `>= 3` levels, `>= 12` leaf parts) | `Cellblock`: Plot (`Render`) → Level 1 (`drawCellblock`) → Level 2 (`drawCellblockFloor`, **5 above-ground stories** + **Basement** + **Rooftop**) → Level 3 (`16–17` window frames + `6` cells/doors/furniture + scissor stairs & catwalks = `28+` leaves/floor, `> 140` leaves total) | [`Cellblock.cpp`](src/Cellblock.cpp#L411-L809), [`MyZone.cpp`](src/MyZone.cpp#L82) |
| **7 · Code Architecture & Check** | State separated from geometry in `PrisonTypes.h`; all layout coordinates derived from `ctx.plot()`; `draw()` uses compiled display list and is strictly `const`; **PASS (0 failed, 0 warnings)** & **`lint ok`** | [`PrisonTypes.h`](src/PrisonTypes.h), [`MyZone.cpp`](src/MyZone.cpp) |

---

## 4. Math in Code (ریاضی در کد)

### A. Hierarchical Hand-Built Watchtower Roof Transform (`Watchtower.cpp` + `MyZone.cpp`)

To position the **South-West Watchtower** (`watchtowers[2] = {-35.70, +45.70, 135°}` in [`MyZone.cpp`](src/MyZone.cpp)) and elevate its hand-built 48-face roof ([`drawWatchtower`](src/Watchtower.cpp#L342-L355)), the active OpenGL ModelView stack evaluates:

$$M_{\text{roof}} = T(-35.70,\; 0,\; 45.70) \cdot R_y(135^\circ) \cdot T(0,\; 11.20,\; 0)$$

where:
- $T(0, 11.20, 0)$ places the octagonal eave origin cleanly on top of the cabin roof header (`kFloorTop + kLowerH + kWinH + kHeaderH = 8.55 + 1.05 + 1.28 + 0.32 = 11.20\text{ m}`),
- $R_y(135^\circ)$ rotates the entire tower in the horizontal XZ plane so its doorway and searchlights aim inward toward the center of the prison courtyard,
- $T(-35.70, 0, +45.70)$ moves the rotated tower to the SW perimeter corner inside plot `SV-6` (`halfW - 4.30 = 35.70`, `halfD - 4.30 = 45.70`).

Expanded explicitly:

$$M_{\text{roof}} = \begin{bmatrix} 1 & 0 & 0 & -35.70 \\ 0 & 1 & 0 & 0 \\ 0 & 0 & 1 & 45.70 \\ 0 & 0 & 0 & 1 \end{bmatrix} \begin{bmatrix} \cos 135^\circ & 0 & \sin 135^\circ & 0 \\ 0 & 1 & 0 & 0 \\ -\sin 135^\circ & 0 & \cos 135^\circ & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix} \begin{bmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 11.20 \\ 0 & 0 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix}$$

### B. Pivot Rotation Matrix $T(p)\cdot R_z(\theta)\cdot T(-p)$ (`Gatehouse.cpp`)

For the East Security Gatehouse boom barrier ([`drawBoomBarrier`](src/Gatehouse.cpp#L238-L256)), the arm must stay anchored at mechanical hinge $p = (-0.18,\; 0.94,\; 0.25)$ above the yellow housing pedestal while rotating upward by $\theta = -42^\circ$:

$$M_{\text{barrier}} = T(5.30,\; 0,\; 35.50) \cdot R_y(0^\circ) \cdot \underbrace{T(-0.18,\; 0.94,\; 0.25) \cdot R_z(-42^\circ) \cdot T(0.18,\; -0.94,\; -0.25)}_{\text{pivot rotation around hinge } p}$$

Here $T(-p)$ brings hinge $p$ to the origin, $R_z(-42^\circ)$ tilts the barrier bar upward along the $-x$ street opening, and $T(p)$ restores the hinge back onto the pedestal bolt without drifting vertically or horizontally.

---

## 5. Manual Vertex Calculation & Visual Verification (محاسبه‌ی دستی یک رأس)

We trace vertex `i = 3` on the top edge of the hand-built octagonal roof fascia (`eaveRadius = 2.60 m`, `yFasciaTop = 0.20 m`) in [`drawOctagonalTowerRoof`](src/Watchtower.cpp#L233-L283) on **SW Watchtower (`yawDeg = 135°`)**.

1. **Vertex in roof-local coordinates** ($\alpha = \frac{\pi}{8} + 3 \cdot \frac{2\pi}{8} = 157.5^\circ$):
   - $x_{\text{local}} = 2.60 \cos(157.5^\circ) = 2.60 \times (-0.923880) = -2.402087\text{ m}$
   - $y_{\text{local}} = 0.200000\text{ m}$
   - $z_{\text{local}} = -2.60 \sin(157.5^\circ) = -2.60 \times 0.382683 = -0.994977\text{ m}$

   $$v_{\text{local}} = (-2.4021,\; 0.2000,\; -0.9950,\; 1)^T$$

2. **Step 1 — Vertical offset $v_1 = T(0,\; 11.20,\; 0)\,v_{\text{local}}$**:

   $$v_1 = (-2.4021,\; 11.4000,\; -0.9950,\; 1)^T$$

3. **Step 2 — Tower yaw rotation $v_2 = R_y(135^\circ)\,v_1$** ($\cos 135^\circ = -0.707107,\; \sin 135^\circ = +0.707107$):
   - $x_2 = (-2.402087)(-0.707107) + (-0.994977)(+0.707107) = 1.698532 - 0.703555 = +0.994977\text{ m}$
   - $y_2 = 11.400000\text{ m}$
   - $z_2 = -(-2.402087)(+0.707107) + (-0.994977)(-0.707107) = 1.698532 + 0.703555 = +2.402087\text{ m}$

4. **Step 3 — Plot placement $v_{\text{plot}} = T(-35.70,\; 0,\; 45.70)\,v_2$**:

   $$v_{\text{plot}} = \begin{bmatrix} -35.70 + 0.994977 \\ 11.400000 \\ 45.70 + 2.402087 \\ 1 \end{bmatrix} = \begin{bmatrix} \mathbf{-34.7050} \\ \mathbf{11.4000} \\ \mathbf{+48.1021} \\ 1 \end{bmatrix}$$

When a bright red marker sphere was rendered directly at `(-34.7050f, 11.4000f, 48.1021f)` in plot coordinates, it landed dead-center on that exact octagonal fascia corner:

![Manual Vertex Calculation Check](report/vertex_verification.jpg)

---

## 6. Order-of-Transforms Experiment (آزمایش ترتیب تبدیل‌ها)

To verify non-commutativity of matrix multiplication, we swapped `T(p)` and `R_z(-42°)` inside [`Gatehouse.cpp`](src/Gatehouse.cpp#L253-L255):

| Case | Code Call Order | Resulting Product | Visual Outcome |
|---|---|---|---|
| **Correct Order** | `glTranslatef(p); glRotatef(-42); glTranslatef(-p);` | $T(p)\cdot R_z(-42^\circ)\cdot T(-p)$ | Pivots cleanly around bolt `p = (-0.18, 0.94, 0.25)` at pedestal top |
| **Swapped Order** | `glRotatef(-42); glTranslatef(p); glTranslatef(-p);` | $R_z(-42^\circ)\cdot T(p)\cdot T(-p) = R_z(-42^\circ)$ | Adjacent translations cancel to $I$, rotating around pedestal ground origin `(0,0,0)` so the hinge bolt and boom arm drop off the yellow pedestal housing |

![Order of Transforms Experiment](report/order_experiment.jpg)

---

## 7. Hierarchy Tree (درخت سلسله‌مراتب ۳ سطحی — بخش ۶)

The **5-Story Cellblock + Underground Solitary Basement + Rooftop Helipad & Radar Spire** ([`Cellblock.cpp`](src/Cellblock.cpp)) implements strict parent-to-child relative transformations across 3 nested levels, with `28+` leaf components per floor (`> 140` leaf components across 5 stories):

![Cellblock 5-Story Hierarchy Tree](report/hierarchy_diagram.png)

- **Parent Displacement Verification**: Modifying only `layout_.cellblock.x`, `z`, or `yawDeg` in `buildCellblockLayout()` moves all 5 above-ground stories (`30` furnished cells + open doors), the Underground Solitary Confinement Basement (`4` solitary cells + stairwell), `84` barred windows/glass panes, interior catwalks, 5 switchback scissor stair flights, Rooftop Helipad (`y = 18.0 m`), Stair Penthouse, and `31.8 m` Lattice Radar Spire together as a single rigid structure without touching any child coordinate.

---

## 8. Showcase Views (تصاویر نمای صحنه)

| View | Screenshot |
|---|---|
| **Visitor Eye-Level Street Gate View (`street_gate.jpg`)** | ![Street Gate View](report/street_gate.jpg) |
| **Front Compound Overview (`front_overview.jpg`)** | ![Front Overview](report/front_overview.jpg) |
| **Night Illumination Overview (`night_view.jpg`)** | ![Night View](report/night_view.jpg) |

---

## 9. Optional Bonus Implementations (بخش امتیازی — تکمیل هر ۴ مورد)

All 4 optional extensions from Page 7 of the specification were implemented, verified cleanly with `~9,076` vertices of safety headroom inside the `100,000`-vertex budget (`90,924` vertices — safe even if scaled to an `80 × 200 m` plot), and benchmarked:

### ① Display List for All Static Geometry (+3 pts)
- **Location**: [`MyZone.cpp`](src/MyZone.cpp#L58-L76) — `PrisonZone::init()` (`glGenLists(1)`, `glNewList(staticDisplayList_, GL_COMPILE)` wrapping `renderStaticScene()`, `glEndList()`) and `PrisonZone::draw()` (`glCallList(staticDisplayList_)`).
- **Performance Metric (`py tools\citylab.py check team24` on the final 90,924-vertex build)**:
  - Compiling all static 5-story, basement, rooftop, courtyard, and perimeter draw calls once into a GPU display list delivers **`draw() 0.00 ms on average, 0.00 ms at most`** during the 90-frame runtime check while preserving identical feedback vertex count (`90,924`), procedural textures, and transparent window/fence glass pass.

### ② Arbitrary 4×4 Matrix via `glMultMatrixf` (+2 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp#L635) — `drawShearedSecurityShelter()` (placed beside the plaza/Admin walkway at `layout.shelterX, layout.shelterZ`, yaw `90°`).
- **Shear Matrix Math**: Applies a 4×4 Column-Major Shear transformation $Sh_{zy}(k)$ ($z' = z + k\cdot y$ with $k = 0.38$) so the vertical support stanchions slant forward by $\approx 20.8^\circ$ while keeping base footings and the cantilevered overhead canopy strictly horizontal:

$$M = \begin{bmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 0 \\ 0 & 0.38 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix} \quad\Longrightarrow\quad \texttt{shearMatrix[16]} = \{ \underbrace{1,0,0,0}_{\text{col }0},\; \underbrace{0,1,\mathbf{0.38},0}_{\text{col }1},\; \underbrace{0,0,1,0}_{\text{col }2},\; \underbrace{0,0,0,1}_{\text{col }3} \}$$

- Every entry in `shearMatrix[16]`: indices `0, 5, 10, 15` = `1.0f` (diagonal), index **`6` (row 2, col 1)** = `0.38f` (YZ shear term), all remaining indices = `0.0f`.

### ③ Recursive L-System Fractal Trees (+3 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp#L602-L632) — `drawRecursiveBranch(int depth, float len, float radius, int branchIndex)` and `drawPrisonTree(float scale)` invoked on all **6 compound trees** (`layout_.trees` in [`MyZone.cpp`](src/MyZone.cpp)).
- **Recursion Depth & Exact Vertex Count**:
  - `depth` starts at `3` and recurses down `3 → 2 → 1 → 0` (**4 recursion levels**: branching factor `3` at `depth = 3, 2`, branching factor `2` at terminal `depth = 1` with `120°`/`180°` azimuthal separation + `29°` twist and `28°/36°` outward tilt).
  - Total branches per tree: $1 + 3 + 9 + 18 = \mathbf{31}$ closed 3-sided tapered prism branches (`18` feedback vertices each = `558` verts).
  - Leaf clusters at `depth == 0`: $\mathbf{18}$ closed 4-triangle leaf tetrahedra (`12` feedback vertices each = `216` verts).
  - **Total per tree**: $558 + 216 = \mathbf{774}$ vertices × `6` trees = **4,644 vertices total** (zero simple placeholder trees remain).

### ④ Surface of Revolution via Manual $R_y(\theta)$ Matrix (+2 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp#L702-L885) — `drawWaterTower()`, mounted on the **Cellblock West Roof Wing** (`y = 18.28 m`, `scale = 0.85`) beside the `31.8 m` Radar Spire and on the **Admin Building Roof** (`y = 8.18 m`, `scale = 0.72`).
- **Rotation Computation**: Evaluates an 11-ring curved reservoir profile $(r_i, y_i)$ across `kSlices = 10` angular steps ($\theta_j = \frac{2\pi j}{10}$) explicitly via:

$$\begin{bmatrix} x_{i,j} \\ y_{i,j} \\ z_{i,j} \end{bmatrix} = R_y(\theta_j)\begin{bmatrix} r_i \\ y_i \\ 0 \end{bmatrix} = \begin{bmatrix} r_i \cos\theta_j \\ y_i \\ -r_i \sin\theta_j \end{bmatrix}$$

  with strict outward CCW quad winding and alternating sky-blue (`kTankBlue`) / crisp-white (`kBarrierWhite`) checkered tank segments above a 4-leg truss support frame, ladder, riser pipe, and ringed maintenance catwalk.

---

## 10. Controls, Check Metrics, Attribution & AI Disclosure

### Keyboard Controls (`Keys`)

| Key | Function |
|---|---|
| City defaults (`W A S D Q E`, `Tab` Fly mode, `F1` help, `F3` perf stats, `F8` reset, `F12` screenshot) | Walk through all above-ground floors, stairs (`0→1→2→3→4→Rooftop`), Exercise Yard & Admin; press **`Tab`** (Fly mode) to descend cleanly into the `-3.60 m` **Underground Solitary Basement** (since `walk` mode clamps terrain elevation to `y >= 0`) |

### Automated Check & Lint Verification Summary
- **`py tools\citylab.py check team24`**: **`result: PASS (0 failed, 0 warnings)`**
  - `folder size`: `1.1 MB in 28 files (limit 15 MB)`
  - `fast enough`: `draw() 0.00 ms on average, 0.00 ms at most`
  - `vertex budget`: `90 924 of 100 000 vertices per frame`
  - `stays inside the plot`: `every vertex is inside 80 x 100 m, up to 40 m` (with basement `-3.6 m` and radar spire apex `~31.8 m`)
  - `textures / colliders`: `4 of 16 textures, 336 colliders`
  - `the gate is open`: `a visitor can walk in through the 10 m gate`
  - `OpenGL usage`: `balanced glBegin/glEnd, push/pop and display lists`
- **`py tools\citylab.py lint team24`**: **`ok    18 source files, 1.1 MB, no rule broken`**

### Team Contribution, External Sources & AI Disclosure
- **Team Members**:
  - **Ali Mohammadi (`AliMhM20`, `40331044`)** & **Mehrad Mahdavi (`mehrabear`, `40224056`)**: Collaborated jointly on architectural layout planning, plot-adaptive coordinate architecture (`ctx.plot()`), and implementation across Perimeter, Watchtowers, Gatehouses, Administration/Visitation Building, 5-Story Cellblock + Underground Solitary Basement + Rooftop Helipad & Radar Spire, Exercise Yard, Prisoner Corridors, Armored Van Bay, Plaza Checkpoint, and Phase 1 mathematical verification & documentation.
- **External Assets / Licences (`Sources and licences`)**: None — zero external images, 3D models (`OBJ`/`FBX`), or third-party assets were imported. All geometry and `RGBA` textures (mowed grass texture and 3 dynamic block-font signage textures) are generated procedurally in C++ inside `teams/team24/src/`.
- **AI Tool Usage Disclosure**: An AI coding assistant (Antigravity / Gemini) was used to help draft, refactor, verify matrix calculations, and optimize C++/OpenGL fixed-function code and `Pillow` annotation scripts for the diagrams under our review and testing.
