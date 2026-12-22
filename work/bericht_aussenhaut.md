**The outer skin of Velm** (`aussenhaut`, sets `skin`, src/LevelSkin.cpp) is built to a plan of four sections before the
berth of the "Gnadenfrist": the lock (suit chamber, the round outer lock, the tool issue), the radiator field (radiator
panels in rows, coolant valve station, welder's hut, cable store), the antenna forest (dish and mast, relay hut, air
filling, the crawler on its rail) and the freight ring (docking clamps with a can, crane, harbour watch, waiting berth with
its warning mast). Each section has fillers of its own (helmet racks, spare fins, coolant drums, cable trenches, track
sleepers, bales, mooring lines), no filler set in more than two rooms. Tall pieces register a lee (`Level::m_shelters`,
`PieceFrame::lee`), so that `Game::exposed` counts the new radiators, masts and screens as shelter from flares.

The tug's deck is the last plan room of its own (`liegeplatz hull b`): in a plan the last `genroom` IS the set piece's hall,
which the first commit of this place had missed (the warning mast stood in the boss's arena).

Measured (seeds 22-27 and 22-24): 96 of 96 rooms with their landmark; furnished 17 (welder's hut; waiting berth 23) to 40 %; room medians
36 to 116 of 255; autopilot normal seeds 7, 8 and hard seed 9 finished (197-206 s) with 0 deaths; gcc build shows only the expected errors.

Not managed / unsure: the welder's hut stays below the 25 % mark; the cable store's and welder's landmarks are small (3-5 m)
and in small rooms for that reason; no `genmix` line (enemy mix unchanged); the lee of the new pieces is only checked by the
autopilot finishing, not by eye.
