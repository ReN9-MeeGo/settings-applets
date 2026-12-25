# network

Page "Mobile network" (operator, network mode, data). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- datacountersettings.h from celluid-match gives the same static initialiser in every unit that includes storageif.h, so it is reused unchanged.
- networkdatacontainer.h includes datacountersettings.h, directly or through storageif.h.

## Open points

- Nothing but the generated units, mceif is written. The library has not been linked.
- NONMATCHING: MceIf::checkOffline(), two stack slots are swapped; bisim says equal.
