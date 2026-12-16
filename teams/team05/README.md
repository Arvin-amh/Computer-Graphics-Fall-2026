# team05 · The Eras Concert Hall · Phase 1

## Members

| Name | Student ID | GitHub | Actual contribution |
|---|---|---|---|
| Amir Kalaki | 40131038 | KLX1899 | Sole student submitter: specified the concert concept and requirements, reviewed iterations and requested corrections; used Codex for implementation, debugging, validation and report drafting. |

Amir states that this is a solo submission. There is one real member and no empty second-member entry. Instructor approval for an exception to the two-person requirement has not been supplied; the student must obtain that approval. AI assistance is disclosed below.

## Place and concept

CU-5 (CU_5 in the brief), single 80 × 100 m plot, concert-hall. A static Eras Tour-inspired outdoor concert venue combines an octagonal main stage, a runway, diamond and secondary performance stage, terraced audience banks, ticket and merchandise pavilions, a street-visible friendship bracelet, gardens, signs and benches. Era colours unite the architecture. Static photo screens support the concert atmosphere. Following the course owner’s review, audio and all shared-engine changes were removed. The venue uses the unmodified course SDK and requires no audio library.

| Phase | Status |
|---|---|
| 1 | Geometry and report evidence updated; remaining human/F12 tasks listed below |
| 2 | Not started |
| 3 | No phase submission; static optional media used here |

## Labelled plan

![Labelled top-down plot plan](report/site-plan-labeled.png)

+Z is the street at the bottom. The gate/promenade is 10 m wide. The venue uses uniform fit=min(width/80,depth/100) to preserve proportions of rotated descendants; ground paving covers ctx.plot() independently, including a wider assigned plot. No non-uniform parent distortion is introduced. Main structure placement and local pavilion geometry are separate; structure functions include ground, stage, seating, entrance, bracelet and landscape.

## PDF minimums and source map

All source functions below are in `src/MyZone.cpp`. No props count toward minima.

| Criterion | Actual implementation | Source |
|---|---|---|
| Complete footprint; no uniform undesigned 20×20 m patch | Whole plot base, 10 m paving grid, 10 planted islands, public promenade | ground, landscape, scene |
| >=3 main structures, >=8 components each | Stage >=16 solid parts; two pavilions each 12 solid parts + sign surface | stage, pavilion, entrance |
| One >8 m or >=2 storeys | Backdrop 15 m, rig/header approximately 17.3 m | stage |
| Landmark >=4 m, >=5 parts | Bracelet 20 parts, top 8.42 m, visible from street | bracelet |
| All basic transforms | Local placement translation, bank rotations, fixture tilts and screen scales | scene, seating, fixture, stage |
| >=3 components with unequal X/Y/Z scales | Six screens use (4.5,10,0.15) | stage |
| Non-Y rotation | X fixture tilt; Z braces | fixture, entrance |
| Two T(p) R T(-p) pivots | Two door hinges p=(-1,0,0), angles +/-55°, each call labelled | pavilion |
| Three reusable composites >=5 times, with rotated instances | seat 192; bench 10; spectator 64; inherited bank angles +/-12°, benches +/-90° | seat, bench, spectator, seating, landscape |
| Two custom closed geometries, one >=10 faces | Octagonal stage prism 10 faces; diamond prism 6; additionally closed profile urn | prism, urn, stage |
| Allowed primitive modes and normals | Quads for sides, triangle-fan caps; normals initialized before begin | prism, urn, mediaPanel |
| >=3 nested frames and >=12 deepest parts | Bank -> row -> 12 seats -> 48 seat primitives per row, eight rows per bank | seating |
| Parent change moves descendants | P shifts left bank +3 m; child geometry unchanged; captured proof below | seating |
| Matrix stacks, gate, bounds, vertex limit | Official checker results below | init, draw |

| Concert concept mapping requested by PDF Table 2 | Reuse | Custom shape | Hierarchy | Pivot |
|---|---|---|---|---|
| Concert hall | Seats, benches, spectators | Octagonal and diamond platforms | Bank / row / seat | Fixed open pavilion doors |

## Math in code and vertex verification

The display exhibit is supported by a 6 × 2 × 6 m plinth. In `demonstration`, M = Sfit T(12,2,20) Ry(90°) S(2,1,3). Sfit is identity on CU-5. OpenGL postmultiplies, so scale acts first, then rotation, then placement. A separate door example is T(pavilion) T(0,1.3,4) T(-1,0,0) Ry(±55°) T(1,0,0), with local hinge p=(-1,0,0). The hinge remains fixed because T(-p) moves it to the origin before R.

For custom diamond vertex v=(1,0,0,1):

1. S v=(2,0,0,1).
2. Ry(90°) maps (x,y,z) to (z,y,-x), giving (0,0,-2,1).
3. T gives **(12,2,18,1)**.

M enables a red sphere independently placed at that calculated coordinate. The real rendered image below shows its exposed hemisphere exactly at the prism's lower corner; its lower half intersects the supporting plinth at y=2 as expected.

![Vertex verification and original transform order](report/vertex-before.png)

O exchanges R and S. R v=(0,0,-1), then S gives (0,0,-3), then T gives **(12,2,17,1)**. Non-uniform scale and rotation do not commute. The independent marker remains at the old coordinate, now inside the changed solid, so it is occluded. The outline changes and the corner moves by 1 m.

![Same view after exchanging scale and rotation](report/vertex-after.png)

## Hierarchy and parent test

```
venue S(fit,fit,fit)
  bank T(side*17,0,-4) Ry(side*12°)
    row T(0,row*0.24,row*1.8)
      seat T(-5.5+i,0.24,0), i=0..11
        cushion / back / two legs, each in its own local frame
```

P changes only the left bank parent translation by +3 m. All eight platforms, 96 seats and 32 spectators follow it. The right bank and other venue structures stay fixed. These report views use fly mode; the P experiment changes visual hierarchy, while the normal walking collision map remains the default layout.

![Parent before](report/parent-before.png)
![Parent after, left bank shifted 3 m](report/parent-after.png)

## Navigation and scale verification

346 collider boxes represent the stage using inscribed strips, connected runway/diamond/secondary platform, 0.35 m entrance steps, pavilion floors/walls/posts/counters, exhibit plinth, seat backs and segmented rotated seating terraces. The LED strips follow actual octagon edges and the secondary-stage link has no gap. Colliders are approximations, not a triangle-mesh collision system.

The actual registered colliders were passed through the city's CollisionWorld in a headless C++ probe: gate -> steps -> secondary -> diamond -> runway -> main stage reaches feet y=1.5; both pavilion approaches are reachable; the seating side aisle reaches feet y=1.92. Results: [walking-verification.txt](report/walking-verification.txt). Reproducible probe source: [walking-verification-source.txt](report/walking-verification-source.txt). This uses the real collision service and real zone init, not copied collider definitions.

## Optional bonuses

- Display lists (3 points requested): init precompiles eight report-state variants; each ordinary draw calls exactly one list, with no geometry generation or nested list compilation. M/O/P select precompiled variants; B intentionally draws the same geometry immediately for measurement. All static geometry, including the supported exhibit and optional marker, is compiled in the selected variant.
- Custom matrix (2): shear x'=x+0.25y on the pavilion fin in entrance(). Column-major array is `{1,0,0,0, .25,1,0,0, 0,0,1,0, 0,0,0,1}`: rows `[1,.25,0,0]`, `[0,1,0,0]`, `[0,0,1,0]`, `[0,0,0,1]`; offset 4 contains the shear entry.
- Recursive trees (3): tree(2,2), two children rotated ±32° per branch, lengths multiplied by 0.65. Seven six-sided capped cylinders and four 6×4 leaf spheres per tree = 1,080 triangle corners; ten trees =10,800. Parent-relative recursive scopes preserve branch attachment.
- Revolution (2): urn() revolves profile r={0,.5,.75,.6,.95,0}, y={0,0,.35,1.1,1.35,1.35} about Y in 12 angular segments. Vertex (r cosθ,y,r sinθ) is Ry(-θ)(r,y,0); the angle convention sweeps the same full surface. Normal is proportional to (dy cosθ,-dr,dy sinθ). Zero-radius endpoints close the surface. Five bands ×12 quads =360 triangle corners per urn; six urns.

Bonuses depend on meeting the PDF minima; no bonus grade is claimed as awarded.

### Measured display-list comparison

Same executable, same 1280×720 camera (-270,8,-200,0,-12), time 12, time-scale 0, no audio, --bench 300. Both official benchmark outputs contain 299 measured frames after warm-up and the same visible city-vertex/chunk counts. Immediate mode is capture-mode 8; display-list mode is 0. Measurements are CPU draw submission times, not a universal GPU speedup.

| Mode | Zone draw average | Maximum |
|---|---|---|
| Immediate | 5.58 ms | 25.85 ms |
| Display list | 3.39 ms | 5.87 ms |

Approximately 39% lower average submission time in this run. Raw official results: [immediate](report/benchmark-immediate.txt), [list](report/benchmark-list.txt). Display lists do not reduce the vertex count.

## Actual rendered views and capture provenance

![Gate at eye height](report/gate-scripted.png)
![Overhead](report/aerial-scripted.png)
![Bracelet close-up](report/bracelet-scripted.png)

These and the transformation/parent images are real CityLab `--screenshot` captures. Startup `report/capture-mode.txt` selects the exact same precompiled states as M/O/P (bits 1/2/4) and optional immediate benchmark (bit 8); committed value 0 gives the normal scene. This file is read once in init. Images are not fabricated or labelled as F12 captures.

### Required F12 evidence

All three following images were saved by CityLab's actual F12 event handler, then copied without image alteration. X11 key delivery initially failed; after targeting/raising the new client window, actual received F12 events and new saved files were verified. Temporary diagnostic logging was removed from the source and final build.

![F12 gate at visitor eye height](report/gate-f12.png)
![F12 overhead](report/aerial-f12.png)
![F12 bracelet close-up](report/bracelet-f12.png)

Provenance: gate = screenshots/citylab_2026-12-11_22-30-08.png, aerial = screenshots/citylab_2026-12-11_22-30-16.png, bracelet = screenshots/citylab_2026-12-11_22-30-24.png. Gate camera height is 1.7 m. The existing user screenshot from 19:55 is historical and was not substituted for these captures.

## Controls

| Key | Action |
|---|---|
| B | Immediate/list rendering comparison |
| M | Calculated vertex marker |
| O | Transform-order experiment |
| P | Parent displacement experiment |
| F1 / F12 | In-app help / actual keyboard screenshot |

Run `python3 tools/citylab.py run team05 --time 21`. City geometry stays static. Scene bounds use ctx.plot(); camera, fog, projection and keyboard help are owned by the unmodified city. Audio is not implemented in this team submission; any future shared audio service must be proposed to staff separately. Personal recordings remain untracked and are not required.

## Validation and submission

Official final checker: PASS, zero failures and zero checker warnings, 77,808 vertices, 346 colliders, four allowed lights, six textures, average draw 4.80 ms. The gate remains open and every vertex is inside the plot. The final package includes the latest checker JSON and captures. Folder is under 15 MB. Lint has no errors. The team source now compiles against the unmodified upstream SDK; no custom API or shared-file exception is required.

Remaining user/staff obligations: instructor approval of the student’s declared solo status, oral defence, Courses upload/receipt and any deadline extension. Only the single confirmed member is listed.

## Sources and licences

- Course PDF: CG_Project_Phase1_BuildThePlot.pdf, requirements and rubric supplied by user.
- Repository SDK, template and rules: course-provided CityLab sources. SDK shapes are used as supplied.
- Eras Tour/Taylor Swift: user-specified conceptual inspiration and era palette. Two Creative Commons concert photos are incorporated with attribution in [assets/README.md](assets/README.md). No recordings or third-party models are incorporated.
- AI: OpenAI Codex generated implementation, inspected SDK/PDF, built and checked it, and wrote this report. The sole student’s requirements and review role is recorded above; code generation and automated validation are AI-assisted, not represented as independently hand-written work.
