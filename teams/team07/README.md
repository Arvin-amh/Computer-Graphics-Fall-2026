# team07 · Twin Office Towers

This folder belongs to your team alone. Do not change anything outside
`teams/team07/`; CI rejects a pull request that does.

## Members

| Name | Student ID | GitHub login |
|---|---|---|
| Moein Enayati | 40231039 | moeinEN |
| Amirhossein Aghighi | 40231038 | AmirhosseinAghighi |

## Place

- Plot CO-1, 80 × 100 m
- Office Tower (`office-tower`)

Two 16 m wide office towers frame a public plaza. Their narrow window bays, continuous metal ribs, and North Tower antenna take cues from the original World Trade Center. In each tower, switchback stairs connect the lobby and six floors. The South Tower has themed interiors. The North Tower is ready for future designs. The third main model is an executive aircraft parked at a marked boarding apron.

Use `build/citylab --team team07 --walk` to start at the gate. Take the wide steps up to the plaza or turn left before the steps and enter the door marked **B1**. The Backrooms maze runs under the plaza, both towers and the apron. The same door leads back to the street. Follow the exit signs near the front of the maze.

CityLab keeps walking feet at or above street height. The plaza sits 2.94 m above the street so the entire lower level is walkable. The roof heights above the street are unchanged. The basement has an 80 × 86 m footprint, with two solid cores beneath the North Tower.

### South Tower directory

| Floor | Interior | What to look for |
|---|---|---|
| 6 | Luna Residence | Moonlit apartment with a low platform bed, wraparound windows, a lounge and a kitchen |
| 5 | Matrix | Black marble arcade, brass lift doors, falling green code and a three-screen terminal |
| 4 | Bureau | Suspended monolith, drifting records and red-lit concrete archive |
| 3 | Phase Lab | Animated blue and orange fields, observation windows and a cube on a pressure pad |
| 2 | Decisions | Vintage terminals and two branching corridors through doors 219 and 220 |
| 1 | Dunder Mifflin | Reception, sales desks, private offices, kitchen, restrooms and annex |

The lab fields and pressure pad are visual features. The office corridors, tower stairs and maze use the standard walking controls.

The first floor above the South Tower lobby uses “The Office Set (NBC)” from the supplied SketchUp model. Climb the first switchback and follow the front windows to the Dunder Mifflin sign. Turn through the open doorway to reach reception and the two groups of sales desks. Michael’s office and the conference room sit along one side. The kitchen leads to the annex and vending machines.

On floor 5, turn into the open space past the last pair of columns and follow the brass lines to the terminal. The lift doors are decorative. The stairs continue up to the apartment.

At the top of the stairs on floor 6, follow the timber screen into the apartment. Look across the bed toward the wide window for the clearest view of the moon. The skyline and passing traffic shift against the moon as you move around the room.

### North Tower

Enter the left tower with the roof antenna. The lobby and six upper floors are unfurnished. Each floor has lighting, perimeter walls and a landing. The former concrete facility and 333-level cutaway remain in the source files for future use.

### Passenger flight

Turn right from the main path and follow the stripe across the apron to the boarding stairs. Step through the open cabin door into the central aisle. Press **P** to start a 40-second passenger ride. Watch the skyline through the side windows or walk forward to the cockpit. The cabin screens show takeoff, cruise and landing.

The scenery moves around the cabin while the aircraft stays on the apron in the shared city. Steering is automatic. Press **P** again or leave the cabin to end the ride early.

## Phases

| Phase | What we built | Status |
|---|---|---|
| 1 | Twin walkable towers, six themed interiors, the B1 maze and a passenger flight | Layout review |
| 2 | | |
| 3 | | |

## Keys

| Key | What it does |
|---|---|
| W, A, S, D | Walk in the stock city camera |
| Space | Jump in walk mode |
| P | Start or stop the passenger ride from inside the aircraft |
| F9 | Switch between walk, fly and orbit |

## Sources and licences

The new interiors are original designs inspired by *The Stanley Parable*, *Portal*, *Control*, *The Matrix*, *Cyberpunk: Edgerunners* and the Backrooms. The signs and terminal graphics in `levels.png`, the apartment panorama in `moonrise.png` and `neon-district.png`, and the flight backdrop in `skyline.png` are original artwork generated for the fixed-function renderer. The concourse uses original procedurally generated marble in `onyx.png` and a tiled glyph sheet in `stream.png`. The lettering uses DejaVu Sans and DejaVu Sans Mono. The wallpaper, panel seams, concrete and fluorescent ceiling patterns are generated in code.

The tower shells use original OpenGL geometry. Architectural references include the [National September 11 Memorial & Museum’s World Trade Center history](https://www.911memorial.org/learn/resources/world-trade-center-history), [behind-the-scenes footage of the set for *The Platform*](https://www.youtube.com/watch?v=pqVz1A9ZKoU), [Jeff Beck’s Scranton set drawings](https://www.officetally.com/the-office-blueprints), [RoomSketcher’s floor plan](https://www.roomsketcher.com/blog/american-the-office-floor-plan/), and [photos of the official *Office Experience* recreation](https://www.timeout.com/chicago/news/take-a-look-inside-of-the-office-experience-pop-up-in-chicago-101421).

The Scranton mesh in `assets/scranton-floor.txt` was converted from the supplied `dunder.skp`, credited in its metadata to “d man”. It contains the office set and the five office chairs placed in the parent scene. We scaled the set to fit beside the stairs and simplified furniture for the city’s vertex budget. We rebuilt the perimeter walls, fitted the doors to wider openings and finished two single-user restrooms off the kitchen. The doors stay open for the walkthrough. The ceiling and ceramic tile textures are generated in code. The `scranton-model-*` textures come from the supplied file, including its screen wallpaper, reception artwork, wall signs, vending-machine fronts, carpet and wood grain. The supplied file includes no separate licence statement.
