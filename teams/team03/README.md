# team03 - Public Library

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Amirhasan Rezaei | 40131016 | amirhasanrezaei |
| Mohammadhosein Hasanpour | 40131009 | mmdhosi |

## Place

- Plot: CU-3
- Place: Public Library
- Category: Culture & Education
- Plot dimensions: 80 x 100 meters
- Language: C++17
- Graphics API: Classic OpenGL

Our project is a modern public library complex consisting of a two-story
main library, a children's library, and a semi-open reading pavilion.
The buildings are connected through pedestrian paths and landscaped
green spaces. An open-book sculpture near the entrance acts as the
main landmark of the complex. Each building has a different architectural
identity based on its purpose. The project focuses on geometric
transformations, reusable geometry, hierarchical modeling, and custom
geometry while maintaining a functional and visually consistent environment.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Static geometry, buildings, interiors, landscaping, transformations and bonus features | Completed |
| 2 | - | Not started |
| 3 | - | Not started |

## 1. Master Plan

The plot is divided into three main functional areas:

- Main Library: a two-story building at the rear of the plot.
- Children's Library: a colorful building on the right side.
- Reading Pavilion: a semi-open wooden structure on the left side.

A central pedestrian path connects the entrance to the main library.
The landmark plaza connects the paths leading to the three buildings.

The remaining areas contain gardens, trees, benches, decorative objects,
and information stands.

![Master Plan](report/master-plan.png)

The plot dimensions are obtained from the CityLab context rather than
assuming a fixed plot size.

All scene positions are defined in the local coordinate system of
the plot, with the entrance located toward the positive Z direction.

## 2. Main Structures

### 2.1 Main Library

The main library is the largest building in the complex.

It has two floors, each with a floor height of 4.5 meters.
The total building height is approximately 10 meters.

The ground floor contains:

- Reception desk and computer equipment.
- Six study tables.
- Twenty-four chairs.
- Eleven tall bookshelves.
- A staircase leading to the upper floor.

The upper floor contains:

- Four study tables.
- Sixteen chairs.
- Nine tall bookshelves.
- A quiet study area.
- Railings around the staircase opening.

The building also features a sawtooth-style roof constructed using
five custom triangular prisms.

The exterior uses large window sections, wooden accents, horizontal
facade bands, entrance columns, and a geometric PUBLIC LIBRARY sign.

The interior includes wooden flooring, carpets, decorative wall panels,
ceiling fixtures, and information signs.

![Main Library Exterior](report/main-exterior.png)

![Main Library Ground Floor](report/main-ground-floor.png)

![Main Library Upper Floor](report/main-upper-floor.png)

### 2.2 Children's Library

The children's library has a different visual identity from the main
library. Its design uses warmer colors, smaller furniture, colorful
bookshelves, and child-friendly decorations.

The interior includes:

- Eight low bookshelves.
- Two activity tables.
- Eight stools.
- Reading cushions.
- Colorful rugs.
- A reception desk.
- Toy storage boxes.
- Reading benches.

The exterior includes a KIDS LIBRARY sign, open-book symbols, colorful
roof panels, pencil-shaped entrance columns, and decorative book murals.

The scale of the furniture and books was refined during development
to make the interior more realistic.

![Children's Library Exterior](report/children-exterior.png)

![Children's Library Interior](report/children-interior.png)

### 2.3 Reading Pavilion

The reading pavilion provides a semi-open environment for studying.

Its architecture uses timber columns, a pergola-style roof, wooden
flooring, shade panels, and decorative timber screens.

The pavilion contains:

- Four circular study tables.
- Sixteen chairs.
- Four benches.
- Four decorative planters.
- Eight small books placed on the tables.

The circular tables are generated using cylindrical geometry with
16 angular segments.

The furniture is arranged on both sides of the pavilion, leaving
the central passage open for visitors.

![Reading Pavilion](report/reading-pavilion.png)

### 2.4 Open-Book Landmark

The main landmark is an open-book sculpture located in the central plaza.

Its main components are:

1. Lower circular platform.
2. Upper circular platform.
3. Main pedestal.
4. Book support.
5. Left book cover.
6. Right book cover.
7. Left curved page.
8. Right curved page.
9. Central book spine.

Decorative lines are drawn on the curved pages to represent writing.

The sculpture reaches a height of more than 4 meters and is visible
from the entrance of the plot.

![Open Book Landmark](report/landmark.png)

## 3. Minimum Requirements

| Requirement | Implementation | Source file and function |
|---|---|---|
| Complete ground design | Entire 80 x 100 m plot covered by grass, pedestrian paths, paving and gardens | `scene/Ground.cpp`: `createGroundPlan()`, `drawGround()` |
| Connected pedestrian paths | Entrance, central plaza and three main buildings connected through paths | `scene/Ground.cpp`: `createGroundPlan()` |
| At least three main structures | Main Library, Children's Library and Reading Pavilion | `buildings/MainLibrary.cpp`, `buildings/ChildrenLibrary.cpp`, `buildings/ReadingPavilion.cpp` |
| At least eight components per structure | 137 basic architectural parts in the main library, 111 modeled parts in the pavilion, and more than eight architectural components in the children's library | `createMainLibrary()`, `createReadingPavilion()`, `createChildrenLibrary()` |
| Multi-story or tall structure | Main library with two floors and approximately 10 m height | `buildings/MainLibrary.cpp`: `createMainLibrary()` |
| Landmark | Open-book sculpture with nine main components and height above 4 m | `objects/Landmark.cpp`: `drawLandmark()`, `drawOpenBook()` |
| Translation | Used for buildings, furniture, landscape objects and individual parts | `common/Drawing.cpp`: `applyTransform()` |
| Rotation | Used for furniture, book sculpture, hinged parts and recursive trees | `applyTransform()`, `drawOpenBook()`, `drawHingedPart()` |
| Non-uniform scaling | Used for book pages, book covers, roof prisms and architectural components | `drawBookHalf()`, `drawLibraryRoof()`, `drawBox()` |
| Rotation around an axis other than Y | Book sculpture rotated 55 degrees around X | `objects/Landmark.cpp`: `drawOpenBook()` |
| Rotation around a non-central pivot | Main entrance door and children's library window | `objects/HingedParts.cpp`: `drawHingedPart()` |
| Three reusable geometries with at least five instances each | 10 main-library study tables, 56 chairs across the main library and pavilion, and 20 tall bookshelves | `objects/Furniture.cpp`, `objects/Bookshelf.cpp`, `scene/Interior.cpp` |
| Two custom shapes | Curved book page and triangular roof prism | `objects/CustomShapes.cpp`: `drawCurvedPage()`, `drawRoofPrism()` |
| Custom shape with at least ten faces | Curved book page with 18 quadrilateral faces | `objects/CustomShapes.cpp`: `drawCurvedPage()` |
| Hierarchical modeling | Building, floor, furniture and bookshelf rows, with 80 rows in the main library | `drawMainLibrary()`, `drawFurniture()`, `drawBookRow()` |
| Vertex budget | 99,441 out of 100,000 vertices | CityLab check |
| OpenGL compatibility | Balanced matrix stack, primitive boundaries and display lists | CityLab check and lint |

### Main Library Architectural Component Count

| Component | Ground floor | Upper floor |
|---|---:|---:|
| Floor slabs | 1 | 4 |
| Side and rear walls | 3 | 3 |
| Front facade components | 44 | 49 |
| Stair steps | 25 | 0 |
| Railings | 0 | 3 |
| Total | 73 | 59 |

The roof contains five additional components:

- One main roof slab.
- Four parapets.

Therefore, the main library contains 137 basic architectural parts,
excluding furniture, facade decorations, interior details and
the five custom roof prisms.

## 4. Basic Transformations

The project uses translation, rotation and scaling throughout the scene.

The common transformation logic is implemented in
`src/common/Drawing.cpp`.

```cpp
glTranslatef(position.x, position.y, position.z);

glRotatef(rotationAngle,
          rotationAxis.x,
          rotationAxis.y,
          rotationAxis.z);

glScalef(scale.x, scale.y, scale.z);
```

The corresponding composite matrix is:

$$
M = T \cdot R \cdot S
$$

Since OpenGL uses column vectors, the transformations affect
the vertex from right to left.

A local vertex is first scaled, then rotated, and finally translated.

Each individual object is drawn between `glPushMatrix()` and
`glPopMatrix()` calls so that its transformations do not affect
other objects.

Non-uniform scaling is mainly applied to individual geometric
components instead of their parent coordinate systems.

## 5. Rotation Around a Pivot

Two components demonstrate rotation around a point other than
their geometric center:

- The main library entrance door.
- The children's library hinged window.

The door rotates around its side hinge, while the window rotates
around its upper hinge.

The general transformation is:

$$
M = T_b \cdot T_o \cdot T(p) \cdot R(\theta) \cdot T(-p)
$$

Where:

- \(T_b\) places the parent building.
- \(T_o\) places the object inside the building.
- \(p\) represents the local hinge position.
- \(R(\theta)\) rotates the object around the selected axis.

The pivot transformation is implemented in
`src/objects/HingedParts.cpp`:

```cpp
// Move the pivot into position.
glTranslatef(pivot.x, pivot.y, pivot.z);

// Rotate around the hinge.
glRotatef(angle, axisX, axisY, axisZ);

// Move the local geometry back.
glTranslatef(-pivot.x, -pivot.y, -pivot.z);
```

The main entrance door uses an 80-degree rotation around Y.
The children's window uses a -30-degree rotation around X.

Both are static geometric transformations in Phase 1.

## 6. Reusable Geometry

Reusable geometry functions reduce code duplication and provide
consistent object proportions.

Object positions, dimensions, rotations and colors are stored
separately from their drawing functions.

| Geometry | Number of instances |
|---|---:|
| Main library study tables | 10 |
| Main library chairs | 40 |
| Main library tall bookshelves | 20 |
| Children's low bookshelves | 8 |
| Children's activity tables | 2 |
| Children's stools | 8 |
| Pavilion circular tables | 4 |
| Pavilion chairs | 16 |
| Custom roof prisms | 5 |
| Recursive trees | 4 |
| Decorative vases | 2 |
| Sheared information stands | 2 |

Study tables, chairs and bookshelves are examples of composite
reusable geometry.

Each object consists of multiple smaller geometric components.

Instances are created using different positions, dimensions,
rotations and colors without duplicating their geometry code.

## 7. Custom Geometry

### 7.1 Curved Book Page

The curved book page is implemented in:

`src/objects/CustomShapes.cpp`

Function:

`drawCurvedPage()`

The page is generated from five sample points along the X axis.

```cpp
PageXs = {
    0.0, 0.25, 0.50, 0.75, 1.0
};

PageHeights = {
    0.12, 0.16, 0.28, 0.46, 0.66
};
```

The depth and thickness of the page are used to construct
a closed three-dimensional shape.

The page consists of four segments.

Each segment contains four quadrilateral faces, and two additional
faces close the ends.

Therefore:

$$
N_{\mathrm{faces}} = 4 \times 4 + 2 = 18
$$

The same geometry is reused for both pages and both book covers
using different transformations and colors.

### 7.2 Triangular Roof Prism

The second custom geometry is a triangular prism used to construct
the sawtooth-style roof of the main library.

Function:

`drawRoofPrism()`

The prism contains six distinct geometric vertices and five faces:

- Two triangular end faces.
- Three quadrilateral faces.

Five instances of this geometry are placed on the roof.

Different colors are used for the sloped, vertical and end faces.

Both custom geometries are closed and constructed directly from
vertices rather than imported 3D models.

## 8. Math in Code

For this section, we selected the right page of the open-book
sculpture.

The transformation sequence is implemented across three functions
in `src/objects/Landmark.cpp`:

- `drawLandmark()`
- `drawOpenBook()`
- `drawBookHalf()`

The curved page geometry itself is defined in
`src/objects/CustomShapes.cpp`.

### 8.1 Composite Transformation

The complete transformation matrix for the right page is:

$$
M =
T(0,0,31)
\cdot T(0,3.48,0)
\cdot R_x(55^\circ)
\cdot T(0,-0.03,0)
\cdot S(2.65,1,2.65)
$$

Each transformation has a specific purpose.

| Transformation | Purpose |
|---|---|
| \(S(2.65,1,2.65)\) | Set the dimensions of the page |
| \(T(0,-0.03,0)\) | Apply the local page offset |
| \(R_x(55^\circ)\) | Tilt the book toward the street |
| \(T(0,3.48,0)\) | Place the book above its pedestal |
| \(T(0,0,31)\) | Place the landmark inside the plot |

### 8.2 Manual Vertex Calculation

The selected vertex is an actual vertex of the custom curved page.

$$
v =
\begin{bmatrix}
1\\
0.66\\
-0.5\\
1
\end{bmatrix}
$$

The coordinates are calculated using homogeneous coordinates.

#### Step 1: Scaling

$$
S =
\begin{bmatrix}
2.65&0&0&0\\
0&1&0&0\\
0&0&2.65&0\\
0&0&0&1
\end{bmatrix}
$$

$$
v_1 = Sv =
\begin{bmatrix}
2.65\\
0.66\\
-1.325\\
1
\end{bmatrix}
$$

#### Step 2: Local Page Translation

$$
T_p =
\begin{bmatrix}
1&0&0&0\\
0&1&0&-0.03\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
$$

$$
v_2 =
\begin{bmatrix}
2.65\\
0.63\\
-1.325\\
1
\end{bmatrix}
$$

#### Step 3: Rotation Around X

$$
R_x(\theta)=
\begin{bmatrix}
1&0&0&0\\
0&\cos\theta&-\sin\theta&0\\
0&\sin\theta&\cos\theta&0\\
0&0&0&1
\end{bmatrix}
$$

For a rotation of 55 degrees:

$$
\cos(55^\circ)\approx0.573576
$$

$$
\sin(55^\circ)\approx0.819152
$$

Therefore:

$$
x_3=2.65
$$

$$
y_3=0.63(0.573576)+1.325(0.819152)
$$

$$
z_3=0.63(0.819152)-1.325(0.573576)
$$

The resulting vertex is:

$$
v_3\approx
\begin{bmatrix}
2.65\\
1.446730\\
-0.243923\\
1
\end{bmatrix}
$$

#### Step 4: Book Translation

$$
T_b =
\begin{bmatrix}
1&0&0&0\\
0&1&0&3.48\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
$$

$$
v_4\approx
\begin{bmatrix}
2.65\\
4.926730\\
-0.243923\\
1
\end{bmatrix}
$$

#### Step 5: Landmark Translation

$$
T_l =
\begin{bmatrix}
1&0&0&0\\
0&1&0&0\\
0&0&1&31\\
0&0&0&1
\end{bmatrix}
$$

The final vertex in the plot coordinate system is:

$$
v_{\mathrm{plot}}\approx
\begin{bmatrix}
2.65\\
4.926730\\
30.756077\\
1
\end{bmatrix}
$$

The final position is approximately:

**(2.6500, 4.9267, 30.7561) meters.**

### 8.3 Experimental Verification

To verify the manual calculation, we temporarily placed a small
magenta sphere directly at the calculated position in the plot
coordinate system.

```cpp
glPushMatrix();

glTranslatef(2.65f, 4.926730f, 30.756077f);

glColor3f(1.0f, 0.0f, 0.65f);

citylab::shapes::sphere(0.13f, 8, 4);

glPopMatrix();
```

The sphere was positioned independently from the transformation
chain of the book.

As shown in the following screenshot, the sphere aligns visually
with the selected upper corner of the right page.

![Manual Vertex Verification](report/vertex-verification.png)

The temporary verification sphere was removed after the experiment.

## 9. Transformation Order Experiment

To demonstrate the importance of transformation order, we exchanged
the translation and rotation calls inside `drawOpenBook()`.

### Original Transformation

```cpp
glTranslatef(BookPosition.x,
             BookPosition.y,
             BookPosition.z);

glRotatef(BookTilt, 1.0f, 0.0f, 0.0f);
```

The corresponding matrix is:

$$
M_1=T(0,3.48,0)\cdot R_x(55^\circ)
$$

The book is first rotated around its local origin and then
translated above the pedestal.

![Original Transformation Order](report/transform-before.png)

### Modified Transformation

```cpp
glRotatef(BookTilt, 1.0f, 0.0f, 0.0f);

glTranslatef(BookPosition.x,
             BookPosition.y,
             BookPosition.z);
```

The corresponding matrix is:

$$
M_2=R_x(55^\circ)\cdot T(0,3.48,0)
$$

In this case, the translation is applied first.
The translation vector is then affected by the rotation.

The original position of the local book origin is:

$$
p_1=(0,3.48,0)
$$

After reversing the transformation order:

$$
p_2=
(0,3.48\cos55^\circ,3.48\sin55^\circ)
$$

$$
p_2\approx(0,1.996,2.851)
$$

These positions are relative to the landmark origin.

The book moves downward and toward the positive Z direction,
causing it to become disconnected from its supporting pedestal.

![Modified Transformation Order](report/transform-after.png)

Although the screenshots were captured from different camera
angles, the displacement of the book relative to its pedestal
is clearly visible.

This experiment demonstrates that matrix multiplication is
not commutative:

$$
T\cdot R\neq R\cdot T
$$

The original transformation order was restored after the experiment.

## 10. Hierarchical Modeling

The main library uses nested coordinate systems.

The building has its own coordinate system, and each floor
is defined relative to that building.

Furniture and architectural parts are then positioned relative
to the corresponding floor.

Bookshelf rows introduce additional local coordinate systems.

### Coordinate System Tree

```text
Plot coordinate system
|
+-- Main Library
    |   T(buildingPosition)
    |
    +-- Ground Floor
    |   |   T(0, 0, 0)
    |   |
    |   +-- Architectural Parts (73)
    |   |       T(partPosition) * S(partDimensions)
    |   |
    |   +-- Study Tables (6)
    |   |       T(tablePosition) * Ry(angle)
    |   |
    |   +-- Chairs (24)
    |   |       T(chairPosition) * Ry(angle)
    |   |
    |   +-- Tall Bookshelves (11)
    |           T(shelfPosition) * Ry(angle)
    |           |
    |           +-- Shelf Panels
    |           |       T(panelPosition) * S(panelDimensions)
    |           |
    |           +-- Book Rows (4 per shelf)
    |                   T(0, rowHeight, 0)
    |                   |
    |                   +-- Book Groups
    |                           Local vertices
    |
    +-- Upper Floor
    |   |   T(0, floorHeight, 0)
    |   |
    |   +-- Architectural Parts (59)
    |   +-- Study Tables (4)
    |   +-- Chairs (16)
    |   +-- Tall Bookshelves (9)
    |           |
    |           +-- Shelf Panels
    |           +-- Book Rows (4 per shelf)
    |                   |
    |                   +-- Book Groups
    |
    +-- Roof
            T(0, 2 * floorHeight, 0)
            |
            +-- Roof Parts (5)
                    T(partPosition) * S(partDimensions)
```

The main library contains 20 tall bookshelves, each with four
book rows, resulting in 80 book rows.

For a book row on the upper floor, the composite transformation
is:

$$
M =
T_{\mathrm{building}}
\cdot T_{\mathrm{floor}}
\cdot T_{\mathrm{shelf}}
\cdot R_y(\theta)
\cdot T_{\mathrm{row}}
$$

Changing the building translation moves its floors, furniture
and architectural components together.

The matrix stack is used to isolate the transformations
of different branches of the hierarchy.

The main functions involved are:

| Function | Responsibility |
|---|---|
| `drawMainLibrary()` | Building, floor and roof coordinate systems |
| `drawParts()` | Architectural components |
| `drawFurniture()` | Furniture instances |
| `drawTallBookshelf()` | Bookshelf geometry |
| `drawBookRow()` | Local book row coordinate system |
| `drawBookGroup()` | Local book geometry |

The main library and furniture colliders also use the building
and floor positions when calculating their plot-space bounds.

## 11. Bonus Features

### 11.1 Display List

All static scene geometry is compiled into a display list once
during initialization.

The implementation is located in `src/MyZone.cpp`.

```cpp
void compileDisplayList() {
    displayList_ = glGenLists(1);

    if (displayList_ == 0) {
        throw std::runtime_error(
            "Failed to create scene display list"
        );
    }

    glNewList(displayList_, GL_COMPILE);

    drawScene();

    glEndList();
}
```

The draw function only executes the compiled display list.

```cpp
void draw(const Context&) const override {
    glCallList(displayList_);
}
```

This avoids rebuilding and submitting the static scene through
individual application-side drawing calls every frame.

The following results were recorded when the display list
was initially implemented.

| Metric | Before | After |
|---|---:|---:|
| Average draw time | 1.18 ms | 0.00 ms |
| Maximum draw time | 2.76 ms | 0.06 ms |
| Vertex count | 68,682 | 68,682 |
| Colliders | 300 | 300 |

Both measurements used the same geometry.

The maximum reported draw time decreased by approximately 97.83%.

The reported value of 0.00 ms is rounded and does not mean
that rendering takes exactly zero time.

Display lists improve the submission of static geometry,
but they do not reduce the number of vertices in the scene.

### 11.2 Custom Shear Matrix

Two information stands near the central plaza use a custom
shear transformation.

The implementation is located in
`src/objects/BonusGeometry.cpp`.

Function:

`applyShear()`

The transformation is:

$$
x'=x+ky
$$

$$
y'=y,\qquad z'=z
$$

The corresponding matrix is:

$$
H(k)=
\begin{bmatrix}
1&k&0&0\\
0&1&0&0\\
0&0&1&0\\
0&0&0&1
\end{bmatrix}
$$

OpenGL stores the matrix in column-major order.

```cpp
const float shearMatrix[16] = {
    1,      0, 0, 0,
    factor, 1, 0, 0,
    0,      0, 1, 0,
    0,      0, 0, 1
};

glMultMatrixf(shearMatrix);
```

The following table shows the corresponding array index
of every matrix entry.

| Row / Column | 0 | 1 | 2 | 3 |
|---|---:|---:|---:|---:|
| 0 | 0 | 4 | 8 | 12 |
| 1 | 1 | 5 | 9 | 13 |
| 2 | 2 | 6 | 10 | 14 |
| 3 | 3 | 7 | 11 | 15 |

The general index calculation is:

$$
index=4 \times column+row
$$

The shear factor is stored at index 4.

The left stand uses a factor of +0.45, while the right stand
uses -0.45. This makes both stands lean toward the center
of the plaza.

The foundation is drawn before applying the shear, so it
remains unchanged.

### 11.3 Recursive Trees

Four recursive trees are placed around the plaza.

The implementation is located in
`src/objects/BonusGeometry.cpp`.

Function:

`drawRecursiveBranch()`

Each recursive call draws a branch, moves to its endpoint,
and creates two smaller child branches.

| Parameter | Value |
|---|---:|
| Recursion depth | 3 |
| Initial trunk length | 1.45 m |
| Initial trunk width | 0.24 m |
| Child length ratio | 0.68 |
| Child width ratio | 0.65 |
| Branch rotation | +/-32 degrees |
| Branching plane rotation | 55 degrees |
| Number of trees | 4 |

The recursive structure contains four branch levels.

```text
Level 0: 1 branch
Level 1: 2 branches
Level 2: 4 branches
Level 3: 8 branches
         8 leaf clusters
```

The total number of branches per tree is:

$$
B=1+2+4+8=15
$$

Each branch contains six quadrilateral faces, requiring
24 submitted vertices.

Each leaf cluster contains eight triangles, also requiring
24 submitted vertices.

The number of directly submitted vertices per tree is:

$$
V=15(24)+8(24)=552
$$

For all four trees:

$$
V_{\mathrm{total}}=4(552)=2208
$$

When represented as triangles, the equivalent vertex count is:

$$
V_{\mathrm{triangles}}=
4(15(36)+8(24))=2928
$$

The recursive calls use separate matrix stack levels to keep
child transformations independent.

### 11.4 Surface of Revolution

Two decorative vases are generated by rotating a two-dimensional
profile around the Y axis.

The implementation is located in
`src/objects/BonusGeometry.cpp`.

Functions:

- `revolvePoint()`
- `drawVaseSurface()`

The profile contains eight points.

| Radius | Height |
|---:|---:|
| 0.42 | 0.00 |
| 0.48 | 0.12 |
| 0.65 | 0.42 |
| 0.60 | 0.72 |
| 0.40 | 1.05 |
| 0.44 | 1.20 |
| 0.54 | 1.35 |
| 0.52 | 1.45 |

The Y-axis rotation matrix is:

$$
R_y(\theta)=
\begin{bmatrix}
\cos\theta&0&\sin\theta\\
0&1&0\\
-\sin\theta&0&\cos\theta
\end{bmatrix}
$$

Applying the matrix to a profile point gives:

$$
R_y(\theta)
\begin{bmatrix}
r\\h\\0
\end{bmatrix}
=
\begin{bmatrix}
r\cos\theta\\
h\\
-r\sin\theta
\end{bmatrix}
$$

The implementation calculates these coordinates directly.

```cpp
return {
    point.radius * std::cos(angle),
    point.height,
    -point.radius * std::sin(angle)
};
```

The surface is divided into 16 angular segments.

The angular step is:

$$
\Delta\theta=\frac{360^\circ}{16}=22.5^\circ
$$

The number of lateral quadrilateral faces is:

$$
F=(8-1)\times16=112
$$

The top and bottom are closed using triangle fans.

The number of directly submitted vertices per vase is:

$$
V=112(4)+2(18)=484
$$

The two vases require a total of 968 directly submitted vertices.

The result is a closed decorative solid rather than a hollow
container.

## 12. Code Architecture

The project is divided into several modules.

```text
src/
|
+-- common/
|   +-- Types.h
|   +-- Colors.h
|   +-- Drawing.h
|   +-- Drawing.cpp
|
+-- scene/
|   +-- Layout
|   +-- Ground
|   +-- Landscaping
|   +-- LandscapeDetails
|   +-- Interior
|
+-- buildings/
|   +-- MainLibrary
|   +-- MainExterior
|   +-- MainInterior
|   +-- ChildrenLibrary
|   +-- ChildrenExterior
|   +-- ReadingPavilion
|   +-- LibraryRoof
|   +-- BuildingParts
|
+-- objects/
|   +-- Furniture
|   +-- Bookshelf
|   +-- CustomShapes
|   +-- Landmark
|   +-- HingedParts
|   +-- BonusGeometry
|
+-- MyZone.cpp
```

The main responsibilities are separated as follows:

- Common types and drawing utilities.
- Plot layout and placement.
- Building geometry.
- Interior furniture and decorations.
- Custom geometric shapes.
- Collider registration.
- Static scene rendering.

Object dimensions, positions, rotations and colors are stored
using structures and named constants.

Scene data is initialized in `init()`.

The draw function is const and only renders the existing
static scene.

## 13. Refinement and Optimization

During development, the initial buildings were refined to create
a more complete and realistic environment.

The main improvements included:

- More realistic furniture and book dimensions.
- Improved children's library interior and exterior.
- Redesigned reading pavilion.
- Improved main library facade and interior.
- Wooden flooring and decorative wall elements.
- Additional signage and reception equipment.
- Improved pedestrian paths and landscaping.
- Corrected furniture colliders.
- Clear staircase access.

The additional details initially caused the scene to exceed
the vertex budget.

To solve this problem, adjacent books were grouped together
while retaining their individual colored spines.

Instead of drawing every book as a complete independent box,
the optimized geometry shares several surfaces between books.

The bottom and rear faces of decorative book groups were also
omitted because they are normally hidden by the shelves.

This optimization does not affect the closed custom shapes
used for the book sculpture or roof.

The following vertex counts were recorded during development.

| Development stage | Vertex count |
|---|---:|
| Before visual refinement | 68,682 |
| After reading pavilion refinement | 119,436 |
| First bookshelf optimization and main facade refinement | 96,642 |
| Main library interior refinement | 101,082 |
| Second bookshelf optimization | 96,762 |
| Final landscaping refinement | 99,441 |

The second bookshelf optimization alone removed 4,320 vertices.

The final scene remains within the required limit of 100,000
vertices without removing the main buildings or their interiors.

## 14. Final Validation

The project was tested using the official CityLab tools.

```powershell
py tools\citylab.py lint team03

py tools\citylab.py check team03
```

### Final Check Results

| Test | Result |
|---|---|
| Folder size | PASS |
| Starts and runs | PASS |
| Rendering performance | PASS |
| Vertex budget | PASS |
| Plot boundaries | PASS |
| Lights | PASS |
| Textures | PASS |
| Gate accessibility | PASS |
| OpenGL usage | PASS |

### Recorded Metrics

| Metric | Value |
|---|---:|
| Vertex count | 99,441 |
| Vertex limit | 100,000 |
| Remaining vertex capacity | 559 |
| Colliders | 376 |
| Source files | 42 |
| Tested frames | 90 |
| Average draw time (reported) | 0.00 ms |
| Maximum draw time (reported) | 0.00 ms |
| Custom lights | 0 |
| Custom textures | 0 |
| Failed checks | 0 |
| Warnings | 0 |
| Lint violations | 0 |

The final numerical measurements above were recorded after
the landscaping refinement and before adding the report images.

The original scene was restored after the report experiments,
and the check was successfully repeated.

**Overall result: PASS**

The scene is static as required by Phase 1.

## 15. Screenshots

### Entrance View

![Entrance](report/entrance.png)

### Aerial View

![Aerial View](report/aerial.png)

### Landmark View

![Landmark](report/landmark.png)

### Landscaping

![Landscaping](report/landscaping.png)

## 16. Keys

Phase 1 does not introduce custom keyboard controls.

The project uses the standard CityLab navigation and
inspection controls.

| Key | Action |
|---|---|
| F1 | Display help |
| F3 | Display performance information |
| F9 | Switch between walk, fly and orbit modes |
| F12 | Capture a screenshot |
| Shift | Run in walk mode |
| Esc | Release the mouse |
| Tab | Navigate to the next place |

## 17. Sources and Licences

- CityLab course repository:
  https://github.com/MajidNami/Computer-Graphics-Fall-2026

- Computer Graphics course materials, Amirkabir University
  of Technology.

- CityLab SDK and its provided geometric primitives.

No external 3D models, textures or font assets were imported
into the project.

The signs were created using geometric character patterns
drawn directly with OpenGL.

The screenshots were captured from the running CityLab
application.

The CityLab framework remains subject to its own licensing
and course distribution terms.

## 18. AI Tools

ChatGPT was used as an AI-assisted development tool during
the project.

Its use included:

- Planning the scene architecture.
- Suggesting geometry implementations.
- Generating and refining code.
- Explaining geometric transformations.
- Assisting with debugging and optimization.
- Reviewing project requirements.
- Preparing mathematical calculations and documentation.

The project was built and tested locally using the CityLab
tools. Visual issues were identified during manual inspection
and addressed through further refinement.

## 19. Conclusion

In this phase, a complete public library complex was developed
using classic OpenGL and geometric transformations.

The project demonstrates reusable geometry, custom shapes,
pivot-based rotations, hierarchical coordinate systems,
recursive geometry and matrix-based transformations.

The final scene combines three functional buildings,
a central landmark and landscaped pedestrian areas.

Special attention was given to visual consistency, realistic
object proportions, collision handling and performance.

The static scene satisfies the official CityLab check
and remains within the specified vertex budget.
