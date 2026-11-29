# THE LAST TRAIN
CS-1002 Programming Fundamentals (AI & DS) - Semester Project
Team: 26i-2610, 26i-2590
A deterministic, text-based rescue game in C++ (no classes: functions, structs-free state passed by reference, 1D/2D/char arrays). The player explores a 5-floor, 20-room building, rescues a passenger and a cat, finds the cabinet code (427) for the Train Key, repairs Lift 2, and boards the train at F5-R2 before Energy or Time reaches 0.
## Build
Windows (PowerShell) or Linux/macOS, from the project root:
```
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```
The build produces no warnings.
## Run
Interactive:
```
./last_train          (Windows: .\last_train)
```
Scripted (reads commands from a file):
```
mkdir out
./last_train < data/test_win.txt > out/run_win.txt        (Windows: cmd /c ".\last_train < data\test_win.txt > out\run_win.txt")
```
## Commands
| Command | Effect |
|---|---|
| `help` | List commands (free) |
| `status` | Dashboard: position, Energy, Time, Score, inventory, emergency trips (free) |
| `map` | ASCII building, Floor 5 on top, `[ P ]` is the player (free) |
| `objectives` | Objective checklist (free) |
| `move <floor> <room>` | Move to a directly connected room (door, window, stairs, lift) |
| `inspect` | Search the room (reveals clue digits) |
| `collect <symbol>` | Pick up an item, e.g. `collect <` |
| `use <symbol>` | Use an item, e.g. `use *` to install the fuse |
| `unlock 427` | Open the cabinet at F5-R1 |
| `save` / `load` | Write / read `out/savegame.txt` |
Invalid or rejected actions cost no Energy and no Time.
## Files
| File | Role |
|---|---|
| `data/building.txt` | Static ASCII map, read at launch, never written |
| `data/initial-state.txt` | Start values (Energy, Time, Score, inventory, flags) |
| `data/test_win.txt` | 62-command winning route |
| `out/savegame.txt` | Saved snapshot (position, resources, inventory, trips, flags) |
| `out/game_summary.txt` | Final report written on victory or defeat |
| `out/game_summary_win.txt`, `out/game_summary_loss.txt` | Saved copies of the summary from the sample win and loss runs |
| `out/run_win.txt`, `out/run_win2.txt`, `out/run_loss.txt` | Full console output of the sample runs |
## Important note on starting Time
The brief specifies Time = 50. From F1-R1, the mission cannot be completed with 50 Time: the minimum starting Time for a winning route is **76** (Time 75 fails). The minimum starting Energy is 74 when Time is 100. For the winning demo run, set `INITIAL_TIME: 80` in `data/initial-state.txt`. The default of 50 is used for the loss run: the same `test_win.txt` route run with `INITIAL_TIME: 50` ends in defeat.
Winning-route metrics (start at F1-R1, Energy 100):
| Metric | Value |
|---|---|
| Maximum score | 520 |
| Minimum starting Time | 76 |
| Minimum starting Energy (Time 100) | 74 |
| Commands in the route | 62 |
Route summary: Master Key (F1-R2) -> stairs to F3: clue 4 and Fuse, install Fuse at F3-R4, take Lift Pass -> Energy Pack at F1-R4 -> Lift 2 to F4-R3: clue 2 -> Cat Carrier at F5-R3 -> back to F3-R3, secure Cat -> Toolkit (F2-R3) and Observation Token (F5-R4) -> Medical Kit at F4-R2, rescue Passenger -> clue 7 at F5-R1, `unlock 427` -> reach F5-R2 to board.
## Verifying determinism
Run the same input twice and compare:
```
./last_train < data/test_win.txt > out/run_win.txt
./last_train < data/test_win.txt > out/run_win2.txt
diff out/run_win.txt out/run_win2.txt            (Windows: fc.exe out\run_win.txt out\run_win2.txt)
```
Expected: no differences. Expected ending: `MISSION COMPLETED!` and `Final score: 520`. The loss run (same route, `INITIAL_TIME: 50`) ends with `MISSION FAILED! Energy or time exhausted.` and `Final score: 70` (points earned before time ran out are kept).
## Design notes
- Player position is stored 1-based (Floor 1-5, Room 1-4) everywhere, including save/load validation.
- State lives in `main()` as fixed-size arrays and is passed by reference or pointer to the handlers in `simulator.cpp`.
- `physics.cpp` holds connectivity and traversal rules, resource clamping (0-100), and inventory helpers. `switches.cpp` holds fuse install and cabinet code checks. `logger.cpp` handles save, load, and the summary report. `viewer_iface_core.cpp` handles all console rendering.
- Map parsing reads fixed columns of `building.txt`: connector characters (door, window, locked door, wall) between rooms, and an entity row below each floor row.