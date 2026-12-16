# Planting review — team22

## Geometry and visual acceptance

- Inspect the three round crowns in a walkway bed, an entry bed and a terrace bed.
- Confirm each crown is closed, no pointed leaf triangles remain and the grass is visible.
- Verify the crowns do not overlap one another or extend beyond the bed.
- Check daytime and nighttime appearances, and that adjacent surfaces are unaffected by crown lighting.
- Capture updated F12 screenshots after review; replace previous planting report images only with actual captures.

## Commands (from the CityLab root)

```sh
python3 tools/citylab.py lint team22
python3 tools/citylab.py check team22
python3 tools/citylab.py run team22
```

The compile-time checks in `src/PlantingLayout.h` cover the three current planter footprints. They validate horizontal clearance, not vehicle path simulation. The planter footprints and road geometry are unchanged. Record the actual vertex count and check result after running the official checker; do not assume a result from a previous revision.
