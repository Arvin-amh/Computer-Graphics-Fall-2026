# Assets
No external textures or imported models. `report-view.txt` is a local report
reproduction switch read once in init(): 0 normal, 1 vertex marker, 2 transform
order, 3 terminal parent rotation, 4 direct rendering, 5 Phase 2 paths shown
(key P), 6 taxi in equal-parameter mode (key C). Keep it at 0 for delivery.

Two 1024 x 1024 bitmap text atlases and one repeating 64 x 64 chain-link
mask, plus a repeating 128 x 128 stone-paving texture, are authored
procedurally in init(); no image downloads are needed.
