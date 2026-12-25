# sim

Page "SIM card" (PIN query, SIM lock). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run sim flagtest`), functions still equal of 82: -Os 26, -O1 15, -O3 9, -fomit-frame-pointer 15, -fno-exceptions 77, without QT_NO_DEBUG 69, not PIC 24, -fvisibility=hidden 42, -fvisibility-inlines-hidden 82, -fno-strict-overflow 82, -fno-strict-aliasing 69, -fstack-protector 82. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| simapplet | ddd4 | 4884 | 25 | 1 |  | draft header |
| simwidget | f0e8 | 2532 | 3 |  |  | draft header |
| simcontainer | facc | 10192 | 19 |  |  | draft header |
| simbrief | 1229c | 176 | 3 |  |  | draft header |
| simlogic | 1234c | 18432 | 21 | 1 |  | draft header |
| drilldownlistitem | 16b4c | 2280 | 18 | 1 |  | draft header; same code in call, network |
| styledlistitem | 17434 | 1236 | 10 |  |  | draft header; same code in call, network |
| settingsitem | 17908 | 9488 | 33 |  |  | draft header; same code in call, datacounterdialog, network |
| mceif | 19e18 | 17260 | 13 |  | 12 | source, not all equal; same code in call, network |
| simchecker | 1e184 | 11424 | 9 |  |  | draft header; same code in call, network |
| headerwidget | 20e24 | 3512 | 4 |  |  | draft header; same code in network |

11 units with 81416 bytes; left: 10 units with 64156 bytes. Generated units: 12, all functions equal in 12.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- PinQueryInterface is declared before SimLogic in simlogic.h: the order of the moc strings shows it.
- include/compat/simlock.h is our declaration of libSimlockQt, copied from celluid-match.

## Open points

- Nothing but the generated units, mceif is written. The library has not been linked.
- NONMATCHING: MceIf::checkOffline(), two stack slots are swapped; bisim says equal.
