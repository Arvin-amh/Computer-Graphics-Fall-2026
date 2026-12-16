# Updated Phase 1 compliance checklist

The course owner required the audio engine changes to be removed. A07/A08 are now mandatory again; all shared files match upstream and the venue uses the original SDK. See README for evidence, source functions and remaining user obligations. This supersedes the historical PDF_COMPLIANCE_AUDIT snapshot.

| Check | PDF requirement | Current result |
|---|---|---|
| [x] A01 | C++17 | **PASS** — PASS — repository CMake sets C++17; sources compile locally. |
| [x] A02 | Classic OpenGL | **PASS** — PASS — team geometry uses fixed-function immediate drawing, matrices and lists. |
| [x] A03 | No shaders, VBOs, VAOs or framebuffers | **PASS** — PASS — team source inspection and official lint. |
| [x] A04 | No imported OBJ/FBX/other ready-made 3D models or other graphics library | **PASS** — PASS — original procedural geometry plus SDK shapes; raster photos are not imported models. |
| [x] A05 | Use CityLab SDK/GLM and standard C++ for the zone | **PASS** — Only stock CityLab SDK, GLM and standard C++ used by zone. |
| [x] A06 | Zone source under `teams/team05/src/`, team classes in `namespace team05` | **PASS** — PASS — `src/MyZone.cpp:6,102`. |
| [x] A07 | Modify no files outside the team directory | **PASS** — All net PR changes are confined to teams/team05/. Shared engine/build/SDK/CI files restored exactly to upstream. |
| [x] A08 | Integrate with the supplied city rather than requiring shared-engine replacement | **PASS** — Custom audio API, dependency and controls removed; build against stock SDK verified. |
| [x] A09 | Preserve city modelview/camera/projection/viewport/fog and no glClear/glLoadIdentity in zone | **PASS** — Zone preserves city state; all shared camera/input changes have been reverted to upstream. |
| [x] A10 | Local metre coordinates; +Z street orientation | **PASS** — PASS — scene and pavilions face +Z; layout matches the assigned plot. |
| [x] A11 | Read dimensions from ctx.plot(), support changed bounds | **PASS** — Dimension dependence preserved using uniform fit=min(width/80,depth/100) and full actual-plot tiling; wider ground has no unscaled reference boundary. |
| [x] A12 | Draw the plot's own ground | **PASS** — PASS — full-footprint base and paving, corresponding function in src/MyZone.cpp. |
| [x] A13 | Every vertex inside plot volume, including permitted basement range | **PASS** — PASS — final checker; base extends only 0.24 m below ground, within the permitted 5 m. |
| [x] A14 | Keep the centred 10 m gate unobstructed | **PASS** — PASS — fresh gate-walking test. |
| [x] A15 | All default visual components static in Phase 1 | **PASS** — PASS — no geometric animation; controls change report demonstrations manually. Music is a separate extension, not evidence that the PDF permits it. |
| [x] A16 | Balanced matrix stack / begin-end / display-list operations | **PASS** — PASS — final checker and source scopes. |
| [x] A17 | Fewer than 100,000 vertices per draw/frame | **PASS** — PASS — 77,808 triangle-corner vertices in the normal scene. |
| [x] A18 | check PASS with no FAIL; lint without errors; address warnings where possible | **PASS** — Final checker has zero failures/warnings; lint has no errors. Membership completeness is separately tracked in D02. |
| [x] B01 | Design the whole plot, no undesigned uniform empty area >20×20 m | **PASS** — PASS for coverage — full ground, 80 alternating 10 m paving cells, 10 garden islands and a promenade. Overall design quality remains a human judgement (section C). |
| [x] B02 | At least three topic-appropriate main structures | **PASS** — PASS — main concert stage, ticket pavilion and merchandise pavilion, plus substantial audience banks. |
| [x] B03 | Each main structure has at least eight qualifying components | **PASS** — PASS — stage has at least 16 solid components; each pavilion has 12 solid components plus its sign surface. Excludes props. See corresponding function in src/MyZone.cpp and corresponding function in src/MyZone.cpp. |
| [x] B04 | At least one structure >8 m or at least two floors | **PASS** — PASS — 15 m backdrop; main header/rig reaches about 17.3 m. |
| [ ] B05 | Four main structures for a double plot | **N/A** — N/A — assigned CU-5 is a single 80×100 m plot. |
| [x] B06 | Landmark >=4 m tall, >=5 components, visible from street | **PASS** — PASS — bracelet: base + 2 supports + torus + 16 beads = 20 components, top 8.42 m; visible in street screenshot. corresponding function in src/MyZone.cpp. |
| [x] B07 | Meaningful translation, rotation and scaling in several places | **PASS** — PASS — local composites, banks, screens, stage and fixture tilts. |
| [x] B08 | At least three components with three unequal scale factors | **PASS** — PASS — six separate screen boxes have S(4.5,10,0.15), corresponding function in src/MyZone.cpp. |
| [x] B09 | At least one meaningful non-Y rotation | **PASS** — PASS — X-axis fixture tilt and Z-axis structural bracing. |
| [x] B10 | At least two meaningful off-centre T(p) R T(-p) rotations, fixed angles | **PASS** — PASS for mathematics/instances — two pavilion doors rotate around p=(-1,0,0) at +55/-55 degrees. corresponding function in src/MyZone.cpp. |
| [x] B11 | Write pivot in the local frame and label the three calls T(p), R, T(-p) in comments | **PASS** — Each T(p), R, T(-p) call is labelled separately in pavilion(). |
| [x] B12 | At least three original reusable composites, each >=5 instances | **PASS** — PASS — seat 192; bench 10; spectator 64. Each contains several SDK primitives and is genuinely reused. Fixtures also have 24 instances. |
| [x] B13 | Instances vary by more than translation; include differing rotation/scale | **PASS** — Seats/spectators inherit +/-12 degree bank rotations; benches use +/-90 degree rotations. Strong reusable examples named in report. |
| [x] B14 | Repetition placement uses arrays/data or rules/loops, not copied vertex definitions | **PASS** — PASS — bank/row/seat, fixture, bench, bead and garden loops. |
| [x] B15 | At least two closed, manually emitted shapes used in the actual plot | **PASS** — PASS for presence/closure — four-sided diamond prism, eight-sided stage prism and additional closed revolved urn. Both prism variants have side faces and two complete caps. Primitive-mode conflict is B17. |
| [x] B16 | At least one manually constructed shape >=10 faces | **PASS** — PASS for geometric count — octagonal stage prism has eight sides + two caps = ten faces. |
| [x] B17 | Custom shapes use the PDF-listed triangles/quads/strip/fan modes | **PASS** — Prism caps use GL_TRIANGLE_FAN; no GL_POLYGON remains. |
| [x] B18 | Sensible local origin, closed visible surfaces and outward counterclockwise winding | **PASS** — PASS by analytical source inspection of prism rings/caps and the revolved profile. No dedicated back-face-culling screenshot test was performed. |
| [x] B19 | Prescribed normal initialization before glBegin | **PASS** — All custom begin sequences have a pre-begin normal initialization. |
| [x] B20 | A theme-appropriate main structure with >=3 nested coordinate frames | **PASS** — PASS — audience bank -> row -> seat -> primitive scopes, corresponding function in src/MyZone.cpp. |
| [x] B21 | At least 12 components at deepest required level | **PASS** — PASS — 12 seat composites / 48 seat primitives per row, eight rows in each of two banks. |
| [x] B22 | Children defined relative to parent; changing parent moves descendants | **PASS** — PASS by source nesting and transformation algebra. A bank transform encloses all its rows and 96 seats. |
| [x] B23 | Demonstrate the parent transformation test during delivery | **PASS** — Actual parent-before/after images show the left bank shifted +3 m. Oral defence remains F07. |
| [x] C01 | Clear concert identity, relevant elements and entrance composition | **PASS** — PASS for identifiable features — stage, runway, seating, pavilions, bracelet and media; front/street pictures provide evidence. Full quality marks are not objectively certifiable. |
| [x] C02 | Functional arrangement and routes from gate to all main structures | **PASS** — 346 real colliders; CollisionWorld route probe passes gate/stages, both pavilions and seating side aisle. |
| [x] C03 | Human proportions; no floating or unintended intersections | **PASS** — Exhibit rests on plinth; LEDs follow actual polygon edges; stage gap bridged; fin and head attachments aligned. Multi-view images inspected. |
| [x] C04 | Human-scale detail beside routes/entrances | **PASS** — PASS — benches, railings, urns, signs, kiosks and pavilions. |
| [x] C05 | City coherence, overall layout quality, no visual z-fighting | **PASS** — Current eye-level, overhead, landmark, exhibit and bank renders inspected. Subjective design marks remain the assessor’s decision. |
| [x] C06 | Local geometry separated from placement data | **PASS** — Structure assembly functions and loop/placement data separate from local primitives; media uses a centred unit quad and transforms; pavilion poses use a placement struct. |
| [x] C07 | Each structure has its own function; repeated numbers use named constants | **PASS** — Named design dimensions, row parameters, counts, palette and dedicated structure functions; positions generated by loops and pavilion placement data. |
| [x] C08 | draw() const, drawing only, lifecycle init/draw respected | **PASS** — PASS — draw() is const; initialization loads media, compiles scenery and registers collision. No audio service is used. |
| [x] C09 | Calculations needed only once are performed in init | **PASS** — All eight static report variants compiled once in init. Normal draw calls a single list; immediate path exists specifically for benchmark. |
| [x] C10 | For topics absent from Table 2, map reuse/custom shape/hierarchy/pivot concepts to the topic | **PASS** — Concert mapping table added to report. |
| [x] C11 | Prefer non-uniform scale at leaves rather than rotated parents | **PASS** — Uniform fit preserves rotated children; actual plot ground is tiled independently. |
| [x] D01 | Report in team README.md using the official template as the starting point | **PASS** — PASS — Members, Place, Phases, Controls and Sources sections plus detailed report. |
| [ ] D02 | Both members' names and student IDs | **PARTIAL** — One confirmed member: Amir Kalaki / 40131038 / KLX1899. Student declares solo work; course approval of solo exception is still needed. No invented second member. |
| [x] D03 | Topic, plot number and a concept paragraph | **PASS** — PASS — README Place/concept; CU_5 in supplied brief is CU-5 in actual layout. |
| [x] D04 | Labelled top-down plan, aerial image or hand-drawn map | **PASS** — Labelled bitmap plan: report/site-plan-labeled.png. |
| [x] D05 | Minimum-requirement table with quantities and source file/functions | **PASS** — PASS — README identifies src/MyZone.cpp and relevant functions/quantities. Some stronger examples/current heights should be updated as noted in B13/B04. |
| [x] D06 | Real source transform as matrix product, factor roles and source location | **PASS** — PASS — draw() comment and README explain Splot T(12,2,20) Ry(90) S(2,1,3), plus the door pivot composite. |
| [x] D07 | Step-by-step manual transform of a custom vertex using that matrix | **PASS** — PASS — (1,0,0) -> (2,0,0) -> (0,0,-2) -> (12,2,18), correct at the assigned plot size. |
| [x] D08 | Small sphere at calculated result AND image proving coincidence | **PASS** — Actual vertex-before.png shows the red calculated marker coincident with the custom corner. |
| [x] D09 | Swap two transforms, provide before/after images and explain difference | **PASS** — Actual same-camera vertex-before/after.png plus algebra in README; fixed old coordinate becomes occluded inside the reordered solid. |
| [x] D10 | Coordinate-system tree including transform at each level | **PASS** — PASS — README venue/bank/row/seat/primitive tree with transforms. |
| [x] D11 | >=3 actual F12 screenshots: gate at eye level, overhead, landmark close-up | **PASS** — Real F12 handler captures saved at 22:30:08, 22:30:16 and 22:30:24; files and provenance in README. |
| [x] D12 | Actual contribution of each member | **PASS** — Sole student role and Codex assistance are explicitly described in README; no empty contribution placeholder. |
| [x] D13 | External references and AI tools/type of use disclosed | **PASS** — PASS — Sources and licences plus photo attribution/metadata; Codex role described. |
| [x] D14 | Report images in report/ as PNG or JPG | **PASS** — PASS — all five report images are PNGs under report/. |
| [x] D15 | Total team folder <=15 MB | **PASS** — Current team directory is under 15 MB, including all report evidence. Personal recordings remain outside teams/. |
| [x] D16 | Report accurately describes the audited implementation | **PASS** — Report rewritten for current geometry, measured benchmarks, capture provenance, removal of audio and remaining human tasks. |
| [x] E01 | Display list: all static geometry compiled once; draw only calls list; measured before/after timings (3 points) | **PASS** — Each draw calls one complete static variant list. Actual paired results: immediate 5.58 ms average, list 3.39 ms; raw logs retained. |
| [x] E02 | Custom matrix via glMultMatrixf, mathematical explanation and column-major array (2 points) | **PASS** — PASS — shear x'=x+0.25y, complete 16-element column-major array in code/report, corresponding function in src/MyZone.cpp. |
| [x] E03 | Recursive tree: >=2 children per branch; document depth and vertices (3 points) | **PASS** — PASS — tree(2,2), two rotated children each level, 7 cylinders + 4 leaf spheres per tree; 1,080 triangle-corner vertices/tree, 10 trees =10,800; report explains counts. |
| [x] E04 | Mathematical surface of revolution about Y; explain construction/source (2 points) | **PASS** — PASS — urn() revolves six-point profile with 12 segments, formula in code/report, six instances. The +sin convention is equivalent to choosing the opposite angle direction; it traces the same complete surface. |
| [x] F01 | Use official run/check/pack tooling during development | **PASS** — PASS — commands were run; current check rerun for audit; official ZIP and its COMMIT.txt verified. |
| [x] F02 | GitHub submission exists | **PASS** — PR #31 exists and is ready for staff review. The revised PR changes only the team folder; solo status still requires staff approval. |
| [x] F03 | Same submitted revision and self-contained team package | **PASS** — Official package regenerated for the cleaned team-only revision; no extended SDK required. |
| [ ] F04 | Upload ZIP to Courses | **PENDING** — Courses upload/receipt requires user access/action. |
| [ ] F05 | Meet the stated submission deadline | **UNVERIFIED** — Deadline/extension and actual submission time need user/staff evidence. |
| [ ] F06 | Two-person team; both members attend delivery | **UNVERIFIED** — Student declares solo work. Approval of a solo exception and attendance must be confirmed by course staff. |
| [ ] F07 | Both members can explain all geometry, matrix mathematics and code | **PENDING** — Human oral defence cannot be completed by the agent. Parent experiment is ready to demonstrate. |
| [x] F08 | Genuine member participation / commit history | **PASS** — Sole student’s requirements/review role and AI implementation/testing assistance are explicitly disclosed; no fabricated individual commits. |

## Remaining inputs/actions

- Staff approval of the student’s declared solo arrangement.
- Confirm the recorded solo/AI-assisted contribution disclosure with the instructor.
- Courses submission and deadline/extension confirmation.
- Attendance and oral defence by the required members.

Implemented evidence: labelled plan; source fixes; vertex/order pair; parent-movement pair; actual paired benchmark logs; walking verification against actual registered colliders. Separate actual F12 captures were subsequently completed; scripted images remain correctly identified.
