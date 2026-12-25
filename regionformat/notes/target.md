# regionformat

Page "Regional format".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run regionformat flagtest`), functions still equal of 55: -Os 20, -O1 10, -O3 5, -fomit-frame-pointer 10, -fno-exceptions 54, without QT_NO_DEBUG 44, not PIC 18, -fvisibility=hidden 33, -fvisibility-inlines-hidden 55, -fno-strict-overflow 55, -fno-strict-aliasing 44, -fstack-protector 55. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| drilldownitem | 1116c | 1652 | 11 |  |  | draft header |
| regionconf | 117e0 | 7860 | 25 | 1 |  | draft header |
| regionmodel | 13694 | 5000 | 20 | 1 |  | draft header |
| businesslogic | 14a1c | 5428 | 26 | 1 |  | draft header |
| infoitem | 15f50 | 3120 | 11 |  |  | draft header |
| widgetlist | 16b80 | 1124 | 12 |  |  | draft header |
| regionview | 16fe4 | 19652 | 68 | 1 |  | draft header |
| mainview | 1bca8 | 6376 | 25 |  |  | draft header |
| brief | 1d590 | 512 | 4 |  |  | draft header |
| applet | 1d790 | 3864 | 36 | 3 |  | draft header |

10 units with 54588 bytes; left: 10 units with 54588 bytes. Generated units: 11, all functions equal in 11.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- RegionHeaderCell::createLayout is inline in the header; its source is written and equal.
- viewid.h holds View::Id; its values are not known.

## Open points

- Nothing but the generated units is written. The library has not been linked.
