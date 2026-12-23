**Halden** ([assets/sets/halden.txt](assets/sets/halden.txt), [src/LevelHalden.cpp](src/LevelHalden.cpp)) is built to a
plan in five sections (landing ground, Greywillow settlement, the clearance, transit quarters, night side), 16 rooms on
the way and in side huts and Okafor's arena. Each is known by one thing: the lander with its ramp, the freight scale,
the wind pump, the sealed farmhouse, the garden under foil, the well, the crawler trailer of confiscated goods, the
burnt-out house, the notice board, the hound kennels, the camp gate with its counting desk, the numbered containers,
the delousing tent, the roll-call mast, the frozen tanks, the transmitter and the flamethrowers' fuel.

Measured: plancheck 200 seeds, 0 failed; leitstueck seeds 22-27, 0 rooms without landmark (102 rooms); furnished
24-39 % (seeds 22-24); darkest median 43 (notice board hut), 52 (scale hut), open rooms 94-156; bots normal 7, 8 and
hard 9 finish, 0 deaths.

Open: the night side is last in order but the generator does not place it east; the heat/cold band (`climate`) still
goes by map width. Some outdoor rooms stay at 24-26 % furnished. Container and kennel sets fall back to smaller ones
in ragged rooms.

## Second pass (review of the first places)
Fillers are now the section's own and each kind stands in two rooms at most (landing: fuel bowser, cable drum, tie-downs;
settlement: washing line, tools, bench, planters; clearance: crate sled, rubble, confiscated heap, fence; camp: benches,
basins, blankets, number posts; night side: rimed drums, snow fence, ice). The lander is 1.4 times larger (new
MeshBuilder::grow / PieceFrame::grow), the farmhouse has porch and yard, the containers a second row on stilts, the
kennels a run, the well a trough and a hand cart. Camp floods are white. New section attribute `sun <share>`
(Game::lighting): the night side takes a quarter of it, the ambient light and haze turn blue.
Open: on the night side the ground still shows its red hue under the lamps; in one seed the notice board's room shows the
board badly from the hero's place in the middle.


**Later round (23.12).** The recipe's last entry is now a hall of its own for the Taxator (`taxatorplatz dusk b @g`, with a floor sign before it), so the fuel depot is an ordinary room again. Smaller free variants of the tunnel, trailer and tank sets back up three rooms that lost their landmark in 3 of 384 (seeds 22, 23, 26; 0 after the fix). Autopilot, deaths: normal 7/8 0/0, hard 9/10/11 0/0/4. plancheck 200 seeds: 0 failed.
