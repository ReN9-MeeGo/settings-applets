# devmode

Page "Developer mode".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run devmode flagtest`), functions still equal of 28: -Os 6, -O1 2, -O3 3, -fomit-frame-pointer 2, -fno-exceptions 26, without QT_NO_DEBUG 21, not PIC 7, -fvisibility=hidden 14, -fvisibility-inlines-hidden 28, -fno-strict-overflow 28, -fno-strict-aliasing 22, -fstack-protector 28. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| globals | 9b8c | 152 | 2 | 1 | 2 | source written |
| devmodemain | 9c24 | 1392 | 11 |  | 11 | source written |
| devmodeapplet | a194 | 1020 | 23 |  | 23 | source written |
| devmodewidget | a590 | 17892 | 50 |  | 50 | source written |
| devmodestatus | eb74 | 1004 | 7 |  | 7 | source written |
| lineread | ef60 | 448 | 3 |  | 3 | source written |
| run | f120 | 380 | 3 |  | 3 | source written |

7 units with 22288 bytes; left: 0 units with 0 bytes. Generated units: 5, all functions equal in 5.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- Unit names globals and run are guesses.
- DevModeStatus has an MGConfItem at 0x8 and no destructor of its own.

## Open points

- Nothing but the generated units is written. The library has not been linked.
