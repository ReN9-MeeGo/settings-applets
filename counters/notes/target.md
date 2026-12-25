# counters

Page "Counters", a frame around libdatacounterdialog. Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run counters flagtest`), functions still equal of 14: -Os 4, -O1 3, -O3 2, -fomit-frame-pointer 3, -fno-exceptions 12, without QT_NO_DEBUG 12, not PIC 5, -fvisibility=hidden 8, -fvisibility-inlines-hidden 14, -fno-strict-overflow 14, -fno-strict-aliasing 12, -fstack-protector 14. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| countersapplet | 2704 | 4560 | 25 | 1 |  | draft header |
| countersbrief | 38d4 | 176 | 3 |  |  | draft header |

2 units with 4736 bytes; left: 2 units with 4736 bytes. Generated units: 2, all functions equal in 2.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- The QPointer at 0xc of CountersApplet is known from the destructor; its type is not.

## Open points

- Nothing but the generated units is written. The library has not been linked.
