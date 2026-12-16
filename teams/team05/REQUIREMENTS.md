# Phase 1 implementation checklist

PDF is the specification; counts exclude props. Source: src/MyZone.cpp.

| Criterion | Planned implementation | Verification |
|---|---|---|
| Complete ground and routes (15 points including design) | 10 m paving grid, central promenade, gardens; stage, ticket and merchandise pavilions | aerial and gate views |
| Three structures, 8 components each; one >8 m | stage 15 m, two 12-component pavilions | source and check |
| Landmark >=4 m, >=5 parts | 8 m friendship bracelet, 16 beads and two supports | street view |
| Translation/rotation/scaling (10) | seating, towers, screens; three unequal screen scales | source |
| Two pivots (5) | pavilion doors T(p) R T(-p) | source |
| Three reusable composites >=5 instances (10) | seats, fixtures, benches | source |
| Two closed custom solids, one >=10 faces (10) | octagonal prism (10 faces), diamond prism (6 faces) | normals and winding |
| Three hierarchy levels, >=12 deepest parts (10) | venue / seating bank / row / 12 seats | parent translation experiment |
| Compatibility and code (30) | local geometry, placement loops, static lists, dynamic plot dimensions | lint/build/check |
| Report (10) | math, vertex marker, order comparison controls, tree, images, contributions placeholders | README |
| Bonuses | display lists, shear, recursive trees, surface of revolution | timings and explanation |
