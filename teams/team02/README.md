# team02 · Science Museum

This folder belongs to your team alone. Do not change anything outside
`teams/team02/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Delaraam Roohani | | delaraamroohani |
| Mahdieh Tahami | | TahamiMahdieh |

## Place

- Plot: CU-2
- Place from `city/places.json`: `science-museum`
- The idea in one paragraph:

  Science Museum is a science-themed environment designed to provide visitors with an engaging and educational experience. The area includes a main museum building, a planetarium, a café and resting area, and a distinctive molecular structure as its landmark. The buildings and structures are connected through pathways, creating an organized and welcoming space for visitors to explore.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Designed the museum environment, including the ground layout, pavements, planetarium, café and resting area, and the molecular landmark structure. | In Progress |
| 2 | | Not started |
| 3 | | Not started |

## Keys

| Key | What it does |
|---|---|

## Phase 1 report

All code is in `MyZone.cpp`. Coordinates and sizes below are for an 80 m × 100 m plot.

### Plot map

![Top view drawn from the code constants](report/plan.png)

1 gate, 2 atom sculpture (landmark), 3 planetarium, 4 café, 5 science museum.

The plot size is read once in `init()` from `ctx.plot()`; `makeLayout` places the structures as fractions of the half-width and half-depth.

### Minimum requirements

| Requirement | In our plot | Implemented in |
|---|---|---|
| Ground and paths | Grass, main axis, cross walkway, plazas, 35 trees, 13 benches | `drawGround`, `drawTrees`, `drawBenches` |
| Main structures | Planetarium, café and museum, each with more than 8 parts; the museum has two storeys and is about 19 m tall | `drawPlanetarium`, `drawCafe`, `drawMuseum` |
| Landmark | Atom sculpture, 9 parts, about 10 m tall | `drawAtomLandmark`, `drawOrbit` |
| Basic transforms | Translate, rotate and scale. Non-uniform scale: wall panels, windows, wedge canopies, trilobite head. Rotation about x or z: bench back, atom orbits, projector arm, leaves | `drawWallBay`, `drawTrilobite`, `drawBench`, `drawProjector` |
| Rotation about a point | Leaves of three doors, 57 seat backs | `drawDoorLeaves`, `drawSeat` |
| Reuse | Tree 35, bench 13, seat 57, wall bay 11, café table 9, café chair 18, display case 30, window 8, painting 7 | `kTrees`, `makeBenches`, `kSeatRows`, `kCafeTables`, `museumCaseSlots`, `kPaintings` |
| Hand-made shapes | Wedge (5 faces), crystal (18), stair tread (6), dome shell (192 quads per shell), leaf (8 triangles), glass vault | `drawWedge`, `drawCrystal`, `drawTread`, `drawDomeShell`, `drawLeaf`, `drawVaultGlass` |
| Hierarchy | 3 levels, 44 parts in the last level | `drawWallRing`, `drawWallBay` |

The wedge, crystal and stair tread are closed solids. The leaf and glass vault are deliberately open surfaces.

### Rotation about a point

`rotateAboutPoint` applies $T(p)\,R\,T(-p)$, with each call commented in the code.

- **Door leaf:** $p = (\pm w/2, 0, 0)$ in the leaf's frame ($w$ = leaf width) is the hinge on its outer edge. The leaf turns about y by 75° (planetarium), 65° (café) or 80° (museum).
- **Seat back:** $p = (0, -h/2, 0)$ with $h = 0.85$ is its bottom edge. It reclines 18° about x.

### Hierarchy

```text
Level 1: planetarium            T(planX, 0, 0)
 |-- Level 2: wall bay k=1..11  Ry(30k) * T(0, yMid, R)
 |    |-- Level 3: panel        S(bayW, H, t)
 |    |-- Level 3: left window  T(-0.21 bayW, 0, zw) * S(...)
 |    |-- Level 3: right window T(+0.21 bayW, 0, zw) * S(...)
 |    `-- Level 3: fin          T(+0.5 bayW, 0, 0)
 |-- entrance
 |-- dome                       T(0, wallTop, 0)
 `-- interior
```

$R = 10$ m, $yMid = 2.45$ m. Each level is defined only relative to its parent. Colliders are computed separately from `layout_`, so to move the building together with its colliders, change `layout_.planX`.

### Code in math

The first crystal in the first display case on the museum's left wall (case index 12):

```math
M = T(0,0,-30)\; T(-16.98, 0.35, -6.8)\; R_y(90^\circ)\; T(-0.65, 1.10, 0)\; R_z(-8^\circ)\; S(0.20, 0.55, 0.20)
```

| Factor | Role | Function |
|---|---|---|
| $T(0,0,-30)$ | Places the museum on the plot | `drawMuseum` |
| $T(-16.98, 0.35, -6.8)$ | Places the case in the museum | `drawDisplayCases` |
| $R_y(90^\circ)$ | Turns the case to face the hall | `drawDisplayCases` |
| $T(-0.65, 1.10, 0)$ | Puts the crystal on the velvet riser | `drawCaseSolid` |
| $R_z(-8^\circ)$ | Leans the crystal | `drawCaseSolid` |
| $S(0.20, 0.55, 0.20)$ | Sets its width and height | `drawCaseSolid` |

### One vertex by hand

Vertex $v = (0.5, 0.7, 0)$, a top corner of a side face, multiplied from right to left:

| Step | Result (x, y, z) |
|---|---|
| Apply $S$ | (0.1000, 0.3850, 0) |
| Apply $R_z$ | (0.1526, 0.3673, 0) |
| Apply $T(-0.65, 1.10, 0)$ | (-0.4974, 1.4673, 0) |
| Apply $R_y$ | (0, 1.4673, 0.4974) |
| Apply the case translation | (-16.98, 1.8173, -6.3026) |
| Apply the museum translation | (-16.98, 1.8173, -36.3026) |

```cpp
glColor3f(1.0f, 0.0f, 0.0f);
glPushMatrix();
glTranslatef(-16.98f, 1.8173f, -36.3026f);
shapes::sphere(0.04f, 8, 6);
glPopMatrix();
```

![vertex](report/vertex.jpg)

### Order experiment

`drawWallRing` uses $R_y(30k)\,T(0,y,R)$: each panel moves out to radius $R$ and then turns about the building's centre, which forms a ring facing outwards.

Swapped, $T(0,y,R)\,R_y(30k)$ turns each panel about its own centre and then moves all of them to the same point. The ring disappears and 11 panels cross each other at the entrance, because matrix multiplication is not commutative.

![before](report/order_before.jpg)
![after](report/order_after.jpg)

### City compatibility

- Positions and sizes are kept in structs, arrays and named constants; drawing functions work in local frames.
- Textures, benches, the display list and colliders are set up in `init()`. `draw()` is `const`.
- Transparent glass is drawn after solid objects, without writing depth.
- Z-fighting: ground layers use different heights. In the museum, the upper slab was inset 5 cm into the walls, the case glass was shrunk by 5–10 mm, and alternate ammonite segments were given a different depth.

| Check | Result |
|---|---|
| `check` | _to fill_ |
| Warnings | _to fill_ |
| `lint` errors | _to fill_ |
| Vertex count (limit 100,000) | _to fill_ |

### Bonus items

**Display list.** All static geometry is compiled once in `init()`; `draw()` only calls `glCallList(scenery_)`. This speeds up submission but does not reduce the vertex count.

| Version | `draw()` time |
|---|---|
| Without display list | _to measure_ |
| With display list | _to measure_ |

**Surface of revolution.** The planetarium dome rotates a quarter-circle profile about y (`domePoint`, `drawDomeShell`). The code computes the expanded product directly:

```math
P(\phi,\theta) = R_y(-\theta)\,(r\sin\phi,\; r\cos\phi,\; 0)^T = (r\sin\phi\cos\theta,\; r\cos\phi,\; r\sin\phi\sin\theta)^T
```

### Screenshots

![gate](report/gate.jpg)
![top](report/top.jpg)
![atom](report/atom.jpg)
![museum](report/museum.jpg)

### Contributions and AI tools

| Item | Details |
|---|---|
| Delaraam Roohani | Museum's first story, atom, and cafe design |
| Mahdieh Tahami | Museum's second story, planetarium, and overall layout design |
| AI tools | Claude (Anthropic): coding and debugging, ChatGPT: coding |

## Sources and licences

- *The Starry Night* — Vincent van Gogh (1889), [Museum of Modern Art](https://www.moma.org/collection/works/79802). Public domain.
- *The Great Wave off Kanagawa* — Katsushika Hokusai (c. 1830–32), [The Metropolitan Museum of Art](https://www.metmuseum.org/art/collection/search/45434). Public domain.
- `info_botany_1` — [Diagram showing flower mature sporophyte](https://www.magnific.com/free-vector/diagram-showing-flower-mature-sporophyte_30159548.htm#fromView=keyword&page=1&position=8&uuid=8e4bed63-2ead-4eee-a7fb-0cb11a5f72a6&track=ais_hybrid&query=Botany+science?log-in=google).
- `info_botany_2`, `sign_carnivorous`, `sign_flower`, and `sign_cactus` — Screengrabs from Wikipedia.
- `info_botany_3`, `info_wildlife_1`, and `info_wildlife_2` — Wikimedia Commons.
- `sign_tropical` — [Tropical Plants Database](https://tropical.theferns.info/).
