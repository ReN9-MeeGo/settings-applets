# internet

Page "Internet connections".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| internetapplet | d670 | 6072 | 43 |  |  | draft header |
| internetbrief | ee28 | 296 | 5 |  |  | draft header |
| internetwidget | ef50 | 4392 | 19 |  |  | draft header |
| internetknownnetworkswidget | 10078 | 4608 | 20 |  |  | draft header |
| interneteditorsheet | 11278 | 4952 | 21 |  |  | draft header |
| internetadvancedsettingswidget | 125d0 | 2344 | 11 |  |  | draft header |
| newconnectionsheet | 12ef8 | 1840 | 13 |  |  | draft header |
| advancedsettingssheet | 13628 | 2712 | 13 |  |  | draft header |

8 units with 27216 bytes; left: 8 units with 27216 bytes. Generated units: 9, all functions equal in 9.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
