**Kael's star lifter** (`kael`, sets `kael`, src/LevelKael.cpp) is built to a plan of five sections before the lance's hall:
the landing and decontamination (dose gate with the badge wall, suit wash, shielding store), the shift's quarters (bunks
behind lead shutters, mess hatch, the infirmary where doses are read), the ring of coils (one great open coil, capacitor
bank, coil control), the laser deck (lifting lasers over the edge, mirror workshop, cooling plant, core workshop) and the
collected stream (funnel with the river of plasma, spectrometer hut). The hall itself is a plan room of its own
(`lanzenhalle station b`, the original arena's size). Each section has its own fillers, no filler set in more than two
rooms. The recipe's coil hazard is now two coils in the coil ring (`genfeature [ 2 spulenring`) instead of 0.7 anywhere.

Measured (seeds 22-27, 22-24): 96 of 96 rooms with their landmark; furnished 22 to 31 %; room medians 37 to 151 of 255;
autopilot normal seed 7 (251 s, 0 deaths), seed 8 (556 s, 1 death), hard seed 9 (207 s, 0 deaths).

Not managed / unsure: several rooms stay just under 25 % furnished; the funnel's ribs are hard to see against the stream's
glow; the core workshop's bench reads weakly and that room is the darkest (37); no `genmix` line.

Second round: the plasma stream is five braided threads of short lights, no longer square blocks, at about a tenth of the
former strength. Measured again: 96 of 96 rooms with their landmark; autopilot hard seeds 9, 10, 11 finished in 207, 335,
184 s with 0, 1, 0 deaths, normal seeds 7 and 8 in 251 and 190 s with 0 deaths.

Not managed / unsure: the stream is still the brightest thing in the funnel room; whether it now stays behind the funnel
is a matter of judgement.
