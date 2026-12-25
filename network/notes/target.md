# network

Page "Mobile network" (operator, network mode, data). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run network flagtest`), functions still equal of 118: -Os 36, -O1 15, -O3 8, -fomit-frame-pointer 15, -fno-exceptions 108, without QT_NO_DEBUG 95, not PIC 29, -fvisibility=hidden 64, -fvisibility-inlines-hidden 116, -fno-strict-overflow 118, -fno-strict-aliasing 95, -fstack-protector 118. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| networkwidget | 18f5c | 19724 | 32 | 1 |  | draft header |
| networkcontainer | 1dc68 | 19444 | 18 |  |  | draft header |
| switchitem | 2285c | 3892 | 7 |  |  | draft header |
| networkdatacontainer | 23790 | 17044 | 29 | 1 |  | draft header |
| networkcellwidget | 27a24 | 4680 | 12 |  |  | draft header |
| selectionwidget | 28c6c | 7308 | 16 |  |  | draft header |
| operatorcontainer | 2a8f8 | 19652 | 36 | 1 |  | draft header |
| selectionmodewidget | 2f5bc | 7772 | 17 |  |  | draft header |
| operatoritem | 31418 | 5568 | 20 |  |  | draft header |
| operatorlist | 329d8 | 18100 | 43 |  |  | draft header |
| networkmodehandler | 3708c | 20408 | 18 |  |  | draft header |
| storageif | 3c044 | 18688 | 13 | 1 |  | draft header; same code in datacounterdialog |
| drilldownlistitem | 40944 | 2280 | 18 | 1 |  | draft header; same code in call, sim |
| settingsitem | 4122c | 9488 | 33 |  |  | draft header; same code in call, datacounterdialog, sim |
| styledlistitem | 4373c | 1236 | 10 |  |  | draft header; same code in call, sim |
| networkchecker | 43c10 | 11704 | 9 |  |  | draft header; same code in call |
| headerwidget | 469c8 | 3512 | 4 |  |  | draft header; same code in sim |
| simchecker | 47780 | 11424 | 9 |  |  | draft header; same code in call, sim |
| networkapplet | 4a420 | 1364 | 22 | 1 |  | draft header |
| networkbrief | 4a974 | 5640 | 9 | 3 |  | draft header |
| mceif | 4bf7c | 17260 | 13 |  | 12 | source, not all equal; same code in call, sim |

21 units with 226188 bytes; left: 20 units with 208928 bytes. Generated units: 22, all functions equal in 22.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- datacountersettings.h from celluid-match gives the same static initialiser in every unit that includes storageif.h, so it is reused unchanged.
- networkdatacontainer.h includes datacountersettings.h, directly or through storageif.h.

## Open points

- Nothing but the generated units, mceif is written. The library has not been linked.
- NONMATCHING: MceIf::checkOffline(), two stack slots are swapped; bisim says equal.
