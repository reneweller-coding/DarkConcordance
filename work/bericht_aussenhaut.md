**The outer skin of Velm** (`aussenhaut`, sets `skin`, src/LevelSkin.cpp) is built to a plan of four sections before the
berth of the "Gnadenfrist": the lock (suit chamber, the round outer lock, the tool issue), the radiator field (radiator
panels in rows, coolant valve station, welder's hut, cable store), the antenna forest (dish and mast, relay hut, air
filling, the crawler on its rail) and the freight ring (docking clamps with a can, crane, harbour watch, waiting berth with
its warning mast). Each section has fillers of its own (helmet racks, spare fins, coolant drums, cable trenches, track
sleepers, bales, mooring lines), no filler set in more than two rooms. Tall pieces register a lee (`Level::m_shelters`,
`PieceFrame::lee`), so that `Game::exposed` counts the new radiators, masts and screens as shelter from flares.

The tug's deck is the last plan room of its own (`liegeplatz hull b`): in a plan the last `genroom` IS the set piece's hall,
which the first commit of this place had missed (the warning mast stood in the boss's arena).

Second round: the suit chamber is a small room, the cable store holds four drums taller than a man in a rack
(class m).

Measured (seeds 22-27): 96 of 96 rooms with their landmark; the two changed rooms 33 % (suit chamber) and 32 % (cable
store) furnished, seed 22; autopilot hard seeds 9, 10, 11 finished in 201-203 s with 0 deaths, normal seeds 7 and 8 in
201 and 289 s with 0 deaths.

Not managed / unsure: the welder's hut stayed below the 25 % mark when last measured (17 %); the drums' wound cable shows
only between the flanges and they may read as discs; no `genmix` line (enemy mix unchanged); the lee of the new pieces is
only checked by the autopilot finishing, not by eye.
