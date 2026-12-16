# 3D models

`.stl` files are ready to print. `.step` and `.FCStd` (FreeCAD) files are for editing.

Printed on Bambu Lab printers with a 0.4 mm nozzle, 0.2 mm layers, 2 walls and automatic tree supports.

## Hand

| File | Print | Material | Infill | What it is |
|---|---|---|---|---|
| `hand/grip_main_body` | 1 | PLA | 15 % | the handle |
| `hand/nut_holder` | 2 | PLA | 15 % | holds an M3 nut at the end of the threaded rod |
| `hand/sensor_case_top` | 1 | PLA | 15 % | upper half of the load cell case, towards the handle |
| `hand/sensor_case_bottom` | 1 | PLA | 15 % | lower half of the load cell case |
| `hand/load_cell_strap` | 1 | TPU | 50 % | flexible strap with a pocket for the load cell and a hole at each end |

The threaded rod runs through the handle. Squeezing the handle pulls on the rod, which loads the cell in the case.

## Toe

| File | Print | Material | Infill | What it is |
|---|---|---|---|---|
| `toe/strap_long` | 1 | TPU | 60 % | strap that holds the fixed end of the flex sensor |
| `toe/flex_shaft_start` | 1 | TPU | 60 % | sleeve on the long strap, holds the fixed end of the sensor |
| `toe/strap_short_100mm` or `toe/strap_short_130mm` | 1 | TPU | 60 % | strap around the toe, pick the length that fits |
| `toe/flex_shaft_end` | 1 | TPU | 60 % | sleeve on the toe strap, the sensor can slide in it |
| `toe/strap_ring` | as needed | TPU | 60 % | keeps the loose end of a strap in place |

## Box (one per sensor)

| File | Print per box | Material | Infill | What it is |
|---|---|---|---|---|
| `box/box_bottom` | 1 | PLA | 15 % | holds the power bank and electronics, has slots for straps |
| `box/box_lid` | 1 | PLA | 15 % | lid |
| `box/box_latch` | 4 | PLA | 15 % | clasps; a piece of filament is the hinge pin |
| `toe/strap_long` | 2 | TPU | 60 % | straps the box to the arm or leg |

## Sources and licences

| Files | Based on | Licence |
|---|---|---|
| `hand/grip_main_body` | unchanged from Edraki et al., [project on GitHub](https://github.com/mahdiaredraki/A-Novel-3D-Printed-Device-for-Unconstrained-Grip-Force-Measurements) | MIT, see `hand/grip_main_body_LICENSE.txt` |
| `box/*` | changed size and openings (November 2026), from [Parametric rugged box](https://www.printables.com/model/755929) by LockManipulator | GPL-3.0, see `box/LICENSE.txt` |
| `hand/sensor_case_*` | the top half started from a [load cell holder on Printables](https://www.printables.com/model/155845) | see the model page |
| `hand/nut_holder`, `hand/load_cell_strap`, `toe/*` | own design | CC BY-SA 4.0, see [LICENSE](../LICENSE) |
