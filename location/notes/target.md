# location

Page "Location".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every generated unit is equal with these flags.
- Other flags on the same generated units (`./run location flagtest`), functions still equal of 37: -Os 9, -O1 2, -O3 3, -fomit-frame-pointer 2, -fno-exceptions 30, without QT_NO_DEBUG 25, not PIC 10, -fvisibility=hidden 20, -fvisibility-inlines-hidden 37, -fno-strict-overflow 37, -fno-strict-aliasing 29, -fstack-protector 37.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| locationsettingswidget | c1cc | 16304 | 19 | 1 |  | draft header |
| locationsettingslistitem | 1017c | 2120 | 17 |  |  | draft header |
| locationsettingsbrief | 109c4 | 2984 | 5 |  |  | draft header |
| locationsettingsapplet | 1156c | 7920 | 24 | 1 |  | draft header |
| settingsinterface | 1345c | 9044 | 15 | 1 |  | draft header |
| satellitepositioningcontainer | 157b0 | 28412 | 36 | 1 |  | draft header |
| networkpositioningcontainer | 1c6ac | 17068 | 19 | 1 |  | draft header |
| networkconnectivitycontainer | 20958 | 15996 | 19 | 1 |  | draft header |

8 units with 99848 bytes; left: 8 units with 99848 bytes. Generated units: 8, all functions equal in 8.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
