**The ore stream** (`erzstrom`, sets `stream`, src/LevelStream.cpp) is built to a plan: the boarded container with the jump
rig, the ore containers (raw blocks, crushed ore under a net, slag, a tipped load), the household containers (a living room,
a workshop, a playground with a child's bicycle, school lockers), the guidance chain (laser mirror, mass meter, a
stowaway's camp) and the catch basket (catcher arms, sorting gate) before the catcher's station (`fangstation container b`).
Container floors are tread plate; the former container floor washed out to white under the lamps.

Second round: every section has a theme of its own (`cargo`, `pods`, `station`, all in `genshape`, so the generator sets
no platform blocks into the planned rooms), floors by section (rusted deck plate for the ore, composite with painted,
worn patches for the household rooms, heavy plate with yellow-black marks at the catcher) and landmarks of 7-9 m: the
one-room home with bunks, kitchen line, table and curtain, rows of desks before the board, slide, net and bicycle track,
ore heaps running out over the edge, mirror, catcher arms and sorting gate. The boss's hall has a role entry of its own
(`fangstation`), so it no longer borrows the stowaway's camp.

Measured (seeds 22-27, 22-24): 90 of 90 rooms with their landmark; furnished 26 to 39 %, the mass meter 22 %, the
catcher's hall 4 % (last hall); room medians 92 to 181 of 255; autopilot hard seeds 9, 10, 11 finished in 259, 139,
217 s with 1, 0, 0 deaths, normal seeds 7 and 8 in 198 and 192 s with 0 deaths; gcc shows the expected errors and one
format warning in src/Crash.cpp, which these commits do not touch.

Not managed / unsure: the mass meter stays under the 25 % mark in the smallest class; the ore floor looks more salmon than
rust-brown under the lamps; the household rooms are bright; the four blocks of the boss's arena are the engine's own and
stay; the container side set is in ten rooms on purpose (it is the room's wall); no `genmix` line.
