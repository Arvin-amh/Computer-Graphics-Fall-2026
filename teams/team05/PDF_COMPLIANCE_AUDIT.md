> Historical pre-fix audit only. The audio extension described below has since been removed at the course owner’s request; see COMPLIANCE_CHECKLIST.md and README.md for current status.

# Initial audit (historical snapshot)

See [COMPLIANCE_CHECKLIST.md](COMPLIANCE_CHECKLIST.md) for the updated post-fix status. The findings below describe the pre-fix snapshot and are retained as an audit trail.

# Phase 1 PDF compliance audit

Audit date: 2026-12-11. Specification: `CG_Project_Phase1_BuildThePlot.pdf`, all 10 pages, including Tables 1–4, reporting instructions and bonuses.

**Conclusion: full compliance has not been achieved.** Passing CityLab's checker verifies runtime constraints, not all modelling, report, submission or team requirements. No grade of 100/100 or 10/10 bonus is justified by the present evidence.

## Scope and evidence

- Local audited commit: `9a5599003d8d7b20de4dc0c3b395149d75baac3c`, branch `feature/spatial-concert-audio`.
- Separate geometry submission branch: `team05`, commit `5a3398a26f2031ebfb503d8597d0c92330327d43`.
- Existing ZIP: `dist/CG_PROJ_P1_team05.zip`, COMMIT.txt identifies `5a3398a`; archive integrity passed. This is the geometry submission, not the current audio branch.
- During the audit, the tracked remote audio branch advanced to `0426595f5bced08def327e7de6c5263b96d0ebd6` by merging upstream `df2d67c410a65e4bdded3cc0dfd0f7eb6e3b839c`. Its team05 files are identical to the audited local ones. Fresh runtime measurements below cover local `9a55990`, not a full build of that newer merge.
- PR #31 was checked: OPEN, not draft, not merged, with no submitted reviews. Ready for review is not staff approval of PDF exceptions.
- Local registry is empty and causes the checker warning. The newer remote registry assigns team05 to concert-hall, but its GitHub list is empty. Thus the local registration warning and remote assignment status differ.
- Fresh official command: `python3 tools/citylab.py check team05 --no-build`: **PASS**, 0 failures, 1 registration warning; **77,772** vertices; **4.07 ms** average / **10.58 ms** maximum draw; open gate; all vertices within 80 × 100 m / height limit; no moving geometry; balanced OpenGL usage. Saved as `report/pdf-audit-check.json`.
- Fresh lint: no errors, missing-member warning. Team directory was approximately 4.8 MiB before this audit, well below 15 MiB.
- A C++17 syntax check against the actual upstream SDK at `df2d67c` passed for the `team05` source, but failed for the current audio-branch source (`AudioPlaylist`, `AudioPlaylistOptions`, `Context::createAudioPlaylist` absent upstream). This is a syntax compatibility check, not a full stock-engine runtime test.

Legend: **PASS** = verified by source/artifact/test; **PARTIAL** = feature present but instruction/evidence incomplete; **FAIL** = explicit conflict or missing required artifact; **UNVERIFIED** = evidence/user/staff action unavailable; **N/A** = conditional requirement does not apply. Checked boxes indicate PASS only. Source line references below refer to the unchanged audited `src/MyZone.cpp`.

## A. Tools, integration and plot contract — PDF pp. 1–3, 6–7

| Check | Requirement | Status and evidence |
|---|---|---|
| [x] A01 | C++17 | PASS — repository CMake sets C++17; sources compile locally. |
| [x] A02 | Classic OpenGL | PASS — team geometry uses fixed-function immediate drawing, matrices and lists. |
| [x] A03 | No shaders, VBOs, VAOs or framebuffers | PASS — team source inspection and official lint. |
| [x] A04 | No imported OBJ/FBX/other ready-made 3D models or other graphics library | PASS — original procedural geometry plus SDK shapes; raster photos are not imported models. |
| [x] A05 | Use CityLab SDK/GLM and standard C++ for the zone | PASS for team-facing includes; the audio feature additionally requires the proposed SDK described in A08. |
| [x] A06 | Zone source under `teams/team05/src/`, team classes in `namespace team05` | PASS — `src/MyZone.cpp:6,102`. |
| [ ] A07 | Modify no files outside the team directory | FAIL for the audio branch/PR — changes include core/, sdk/, CMakeLists.txt, tools/, tests/ and a workflow. PASS for the separate `team05` branch relative to its original base. The later upstream merge does not remove this issue. |
| [ ] A08 | Integrate with the supplied city rather than requiring shared-engine replacement | FAIL for current team source against upstream SDK: audio types/method are missing. Turning CITYLAB_AUDIO OFF still leaves the new SDK dependency. The geometry branch passes the upstream-header syntax check. Staff adoption/exception is required for audio; miniaudio is outside the PDF's enumerated SDK/standard-library toolset, though it is an audio library, not the specifically prohibited alternative graphics library. |
| [x] A09 | Preserve city modelview/camera/projection/viewport/fog and no glClear/glLoadIdentity in zone | PASS for team code. The optional camera-start change in shared engine is already covered by A07, not a zone-state escape. |
| [x] A10 | Local metre coordinates; +Z street orientation | PASS — scene and pavilions face +Z; layout matches the assigned plot. |
| [x] A11 | Read dimensions from ctx.plot(), support changed bounds | PASS for dimension dependence: init saves ctx.plot(), scene maps the 80×100 design by width/80 and depth/100. Literal reference-grid dimensions are scaled, not used as unscaled world boundaries. A doubled-plot visual test has not been performed. |
| [x] A12 | Draw the plot's own ground | PASS — full-footprint base and paving, scene():142–145. |
| [x] A13 | Every vertex inside plot volume, including permitted basement range | PASS — fresh checker; base extends only 0.24 m below ground, within the permitted 5 m. |
| [x] A14 | Keep the centred 10 m gate unobstructed | PASS — fresh gate-walking test. |
| [x] A15 | All default visual components static in Phase 1 | PASS — no geometric animation; controls change report demonstrations manually. Music is a separate extension, not evidence that the PDF permits it. |
| [x] A16 | Balanced matrix stack / begin-end / display-list operations | PASS — fresh checker and source scopes. |
| [x] A17 | Fewer than 100,000 vertices per draw/frame | PASS — 77,772 triangle-corner vertices in the normal scene. |
| [x] A18 | check PASS with no FAIL; lint without errors; address warnings where possible | PASS for no FAIL/no lint errors. Local registration and missing-member warnings remain; see F/G. |

## B. Mandatory modelling minimums — PDF Table 1 and sections 1–6, pp. 3–6

| Check | Requirement | Status and evidence |
|---|---|---|
| [x] B01 | Design the whole plot, no undesigned uniform empty area >20×20 m | PASS for coverage — full ground, 80 alternating 10 m paving cells, 10 garden islands and a promenade. Overall design quality remains a human judgement (section C). |
| [x] B02 | At least three topic-appropriate main structures | PASS — main concert stage, ticket pavilion and merchandise pavilion, plus substantial audience banks. |
| [x] B03 | Each main structure has at least eight qualifying components | PASS — stage has at least 16 solid components; each pavilion has 12 solid components plus its sign surface. Excludes props. See scene():147–177 and pavilion():107–120. |
| [x] B04 | At least one structure >8 m or at least two floors | PASS — 15 m backdrop; main header/rig reaches about 17.3 m. |
| — B05 | Four main structures for a double plot | N/A — assigned CU-5 is a single 80×100 m plot. |
| [x] B06 | Landmark >=4 m tall, >=5 components, visible from street | PASS — bracelet: base + 2 supports + torus + 16 beads = 20 components, top 8.42 m; visible in street screenshot. scene():217–225. |
| [x] B07 | Meaningful translation, rotation and scaling in several places | PASS — local composites, banks, screens, stage and fixture tilts. |
| [x] B08 | At least three components with three unequal scale factors | PASS — six separate screen boxes have S(4.5,10,0.15), scene():148–153. |
| [x] B09 | At least one meaningful non-Y rotation | PASS — X-axis fixture tilt and Z-axis structural bracing. |
| [x] B10 | At least two meaningful off-centre T(p) R T(-p) rotations, fixed angles | PASS for mathematics/instances — two pavilion doors rotate around p=(-1,0,0) at +55/-55 degrees. pavilion():114–117. |
| [ ] B11 | Write pivot in the local frame and label the three calls T(p), R, T(-p) in comments | PARTIAL — local pivot and composite are in one combined comment; the individual calls lack the PDF's requested per-call labels. |
| [x] B12 | At least three original reusable composites, each >=5 instances | PASS — seat 192; bench 10; spectator 64. Each contains several SDK primitives and is genuinely reused. Fixtures also have 24 instances. |
| [x] B13 | Instances vary by more than translation; include differing rotation/scale | PASS using seats/spectators in banks at +/-12 degrees and benches at +/-90 degrees. Report currently highlights fixtures as its third example; their instance orientation is constant, so seats/benches/spectators are stronger evidence. |
| [x] B14 | Repetition placement uses arrays/data or rules/loops, not copied vertex definitions | PASS — bank/row/seat, fixture, bench, bead and garden loops. |
| [x] B15 | At least two closed, manually emitted shapes used in the actual plot | PASS for presence/closure — four-sided diamond prism, eight-sided stage prism and additional closed revolved urn. Both prism variants have side faces and two complete caps. Primitive-mode conflict is B17. |
| [x] B16 | At least one manually constructed shape >=10 faces | PASS for geometric count — octagonal stage prism has eight sides + two caps = ten faces. |
| [ ] B17 | Custom shapes use the PDF-listed triangles/quads/strip/fan modes | FAIL — prism():30 uses GL_POLYGON for caps. GL_POLYGON is legal classic OpenGL and passes lint, but it is absent from the PDF's enumerated modes. Triangulate/fan the caps to satisfy the literal instruction. |
| [x] B18 | Sensible local origin, closed visible surfaces and outward counterclockwise winding | PASS by analytical source inspection of prism rings/caps and the revolved profile. No dedicated back-face-culling screenshot test was performed. |
| [ ] B19 | Prescribed normal initialization before glBegin | PARTIAL — normals are supplied correctly before vertices, but inside glBegin/end. The requested pre-begin glNormal3f(0,1,0) call is absent. This is a literal instruction gap, not evidence of uninitialized vertex normals. |
| [x] B20 | A theme-appropriate main structure with >=3 nested coordinate frames | PASS — audience bank -> row -> seat -> primitive scopes, scene():187–197. |
| [x] B21 | At least 12 components at deepest required level | PASS — 12 seat composites / 48 seat primitives per row, eight rows in each of two banks. |
| [x] B22 | Children defined relative to parent; changing parent moves descendants | PASS by source nesting and transformation algebra. A bank transform encloses all its rows and 96 seats. |
| [ ] B23 | Demonstrate the parent transformation test during delivery | UNVERIFIED — code supports it, but no performed displacement experiment/defence evidence is recorded. The PDF requires the TA to be able to request this at delivery; an extra screenshot is useful evidence, not an additional explicit screenshot requirement. |

## C. Design quality and maintainability — PDF pp. 4, 6–9

These contribute to the design/code marks; meeting numerical minimums does not automatically earn them.

| Check | Requirement | Status and evidence |
|---|---|---|
| [x] C01 | Clear concert identity, relevant elements and entrance composition | PASS for identifiable features — stage, runway, seating, pavilions, bracelet and media; front/street pictures provide evidence. Full quality marks are not objectively certifiable. |
| [ ] C02 | Functional arrangement and routes from gate to all main structures | PARTIAL — promenade and paving connect the venue, but physical navigation uses only one main-stage collider. Seats, stairs and pavilion walls lack their corresponding walk/collision geometry. Secondary stage and diamond also have a 1.5 m geometric gap between them. |
| [ ] C03 | Human proportions; no floating or unintended intersections | PARTIAL — most doors/seats/benches are human scale, but the always-visible diagnostic prism has its bottom at y=2 with no support (draw():280–283). Front LED segments at fixed z=-25.1 also extend beyond the octagonal stage footprint and lack supports (scene():174). These should not have been treated as fully verified architecture. |
| [x] C04 | Human-scale detail beside routes/entrances | PASS — benches, railings, urns, signs, kiosks and pavilions. |
| [ ] C05 | City coherence, overall layout quality, no visual z-fighting | UNVERIFIED in full — prior pictures exist and surfaces generally have deliberate offsets; a systematic current multi-view walk-through has not certified all intersections or subjective quality. |
| [ ] C06 | Local geometry separated from placement data | PARTIAL — seat/bench/fixture/prism definitions are local and instances use loops. However mediaPanel():78–86 directly emits placed x/y/z vertices, and scene() mixes many structures' placements with geometry rather than a clear placement-data layout. |
| [ ] C07 | Each structure has its own function; repeated numbers use named constants | PARTIAL — pavilion() is separate, but stage, banks, bracelet, landscape and rigging remain inline in scene(); many repeated dimensions/positions are unnamed literals. English names/comments are present. |
| [x] C08 | draw() const, drawing only, lifecycle init/draw respected | PASS — draw() is const; initialization loads media, compiles scenery and registers collision. Audio updates belong to the proposed host service. |
| [ ] C09 | Calculations needed only once are performed in init | PARTIAL — main scenery/list is compiled once, but the fixed diagnostic prism recalculates/emits its vertices in every default draw call. |
| [ ] C10 | For topics absent from Table 2, map reuse/custom shape/hierarchy/pivot concepts to the topic | PARTIAL as presentation — the compliance table explains these individually, but there is no explicit four-concept concert-hall table like the PDF's suggested starting exercise. This is design guidance, not an additional independently scored mandatory feature. |
| [ ] C11 | Prefer non-uniform scale at leaves rather than rotated parents | PARTIAL guidance — required six screen scales are leaves, but the entire venue also has a potentially non-uniform parent S(width/80,1,depth/100). It is identity at assigned dimensions; a wider plot stretches rotated children and human proportions. |

## D. Required report — PDF section 7, pp. 9–10

| Check | Requirement | Status and evidence |
|---|---|---|
| [x] D01 | Report in team README.md using the official template as the starting point | PASS — Members, Place, Phases, Controls and Sources sections plus detailed report. |
| [ ] D02 | Both members' names and student IDs | FAIL — README contains TODOs; team.json names/IDs/logins are blank. No identities have been invented. |
| [x] D03 | Topic, plot number and a concept paragraph | PASS — README Place/concept; CU_5 in supplied brief is CU-5 in actual layout. |
| [ ] D04 | Labelled top-down plan, aerial image or hand-drawn map | PARTIAL — labelled ASCII schematic exists, but aerial PNG has no structure labels. An annotated image/clear diagram would satisfy the requested illustrated plan more conclusively. |
| [x] D05 | Minimum-requirement table with quantities and source file/functions | PASS — README identifies src/MyZone.cpp and relevant functions/quantities. Some stronger examples/current heights should be updated as noted in B13/B04. |
| [x] D06 | Real source transform as matrix product, factor roles and source location | PASS — draw() comment and README explain Splot T(12,2,20) Ry(90) S(2,1,3), plus the door pivot composite. |
| [x] D07 | Step-by-step manual transform of a custom vertex using that matrix | PASS — (1,0,0) -> (2,0,0) -> (0,0,-2) -> (12,2,18), correct at the assigned plot size. |
| [ ] D08 | Small sphere at calculated result AND image proving coincidence | PARTIAL — M toggles sphere at (12,2,18); required verification image is absent. |
| [ ] D09 | Swap two transforms, provide before/after images and explain difference | PARTIAL — O exchanges R/S; report correctly predicts z=18 versus z=17. Both required pictures are absent. |
| [x] D10 | Coordinate-system tree including transform at each level | PASS — README venue/bank/row/seat/primitive tree with transforms. |
| [ ] D11 | >=3 actual F12 screenshots: gate at eye level, overhead, landmark close-up | FAIL — report has four checker pictures and one scripted stage close-up. None is documented as successful F12 capture; bracelet close-up is missing. Other capture mechanisms do not prove this literal requirement. |
| [ ] D12 | Actual contribution of each member | FAIL — placeholders only. AI generation is disclosed, but that cannot establish human contributions. |
| [x] D13 | External references and AI tools/type of use disclosed | PASS — Sources and licences plus photo attribution/metadata; Codex role described. |
| [x] D14 | Report images in report/ as PNG or JPG | PASS — all five report images are PNGs under report/. |
| [x] D15 | Total team folder <=15 MB | PASS — approximately 4.8 MiB before this audit; small audit files keep it below the limit. Root local recordings are outside the team folder. |
| [ ] D16 | Report accurately describes the audited implementation | PARTIAL — old Optional audio feasibility paragraph says there is no API/no supplied recordings, while later sections describe implemented audio. It needs to be labelled as historical Phase 1 context. Old timings are historical, not the fresh 4.07 ms measurement. |

## E. Optional bonuses — PDF p. 7, maximum 10 additional points

Bonuses are only eligible once all Table 1 minima are satisfied. These statuses are implementation/evidence assessments, not awarded points.

| Check | Bonus | Status and evidence |
|---|---|---|
| [ ] E01 | Display list: all static geometry compiled once; draw only calls list; measured before/after timings (3 points) | PARTIAL — main scenery uses a list and B offers immediate drawing, but default draw also emits a fixed diagnostic prism. No measured immediate-versus-list comparison is in the report. One list-path timing alone is insufficient. No nested list compilation found. |
| [x] E02 | Custom matrix via glMultMatrixf, mathematical explanation and column-major array (2 points) | PASS — shear x'=x+0.25y, complete 16-element column-major array in code/report, scene():235–238. |
| [x] E03 | Recursive tree: >=2 children per branch; document depth and vertices (3 points) | PASS — tree(2,2), two rotated children each level, 7 cylinders + 4 leaf spheres per tree; 1,080 triangle-corner vertices/tree, 10 trees =10,800; report explains counts. |
| [x] E04 | Mathematical surface of revolution about Y; explain construction/source (2 points) | PASS — urn() revolves six-point profile with 12 segments, formula in code/report, six instances. The +sin convention is equivalent to choosing the opposite angle direction; it traces the same complete surface. |

## F. Submission and team obligations — PDF pp. 1–2, 9–10

| Check | Requirement | Status and evidence |
|---|---|---|
| [x] F01 | Use official run/check/pack tooling during development | PASS — commands were run; current check rerun for audit; official ZIP and its COMMIT.txt verified. |
| [x] F02 | GitHub submission exists | PASS for an open proposal — PR #31 exists. A shared-engine proposal is not evidence that staff accept it as a valid team-only Phase 1 submission. |
| [ ] F03 | Same submitted revision and self-contained team package | PARTIAL — ZIP accurately records geometry commit 5a3398a and matches the separate team05 branch. It does NOT contain current audio commit 9a55990 or merged remote 0426595, and current team-only source needs a modified SDK. Choose/document the actual grading revision before packaging anew. |
| [ ] F04 | Upload ZIP to Courses | UNVERIFIED — local package exists; no upload receipt/access evidence. |
| [ ] F05 | Meet the stated submission deadline | UNVERIFIED — PDF prints 12 Azar 1405. No submission timestamp or extension approval has been supplied. |
| [ ] F06 | Two-person team; both members attend delivery | UNVERIFIED — no member information/attendance evidence. This cannot be inferred from generated code or commits. |
| [ ] F07 | Both members can explain all geometry, matrix mathematics and code | UNVERIFIED — requires human defence, including parent-transformation request. |
| [ ] F08 | Genuine member participation / commit history | UNVERIFIED — automated commits exist, but real individual contributions are not recorded. Do not equate AI-generated work with either person's actual contribution. |

## Priority corrections before claiming full compliance

1. Select the grading branch/revision. Use the geometry-only branch or obtain explicit staff adoption/approval for the engine changes; current audio team source is not stock-SDK compatible.
2. Replace GL_POLYGON caps with a PDF-listed mode; add the prescribed pre-begin normal initialization and individual pivot-call comments.
3. Complete the report evidence: labelled visual plan, vertex/sphere picture, transformation-order pair, and all three required F12 views, including bracelet close-up.
4. Fill actual member identities/contributions and prepare both members for the defence/parent-transform demonstration.
5. Correct the floating diagnostic/LED geometry and validate functional circulation; separate structures/placement data and name repeated constants.
6. Finish the optional display-list path and measure both modes before claiming that bonus.
7. Refresh the report and official ZIP for the chosen final revision, resolve remaining registry/login details with staff, and record the Courses submission.

This audit creates a checklist and preserves a fresh checker report. It does not silently change the implementation, claim unperformed screenshots/timings, merge branches, or overwrite the existing ZIP.
