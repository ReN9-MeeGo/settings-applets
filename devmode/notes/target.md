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

## Results

- 127 of 127 functions equal (24884 bytes), relcmp the same, .rodata identical, 6 of 6 moc tables equal, mocdiff without differences, 105 strings with none missing or extra, function order equal in all units.
- .text is 28 bytes longer: start-up code of the toolchain, as in the other applets.
- Only compiled and compared, never run.

## Guesses

- Unit names globals and run; the other unit names are class names.
- Static functions xstrdup, createInstalledLabel, nextPackage and vrun: their names are not in the binary.
- All member, parameter and local names, and the fields of LineRead. Class, function and object names come from exports, moc, RTTI and strings.
- DevModeStatus has an MGConfItem at 0x8 and no destructor of its own.

## Nokia bugs that are kept

- The descriptor that `runFg("toolpkgs")` returns is never closed.
- The pid file is read with readlink.
- `installComplete()` is called on the result of a dynamic_cast that can be null.
- Some members are never used.

## Open points

- None in the code.
