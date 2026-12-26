# timepicker

Time picker library, prelinked at 0x4aaf8000.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc and mgen unit is equal with these flags.
- Other flags on the same generated units (`./run timepicker flagtest`), functions still equal of 91: -Os 5, -O1 0, -O3 18, -fomit-frame-pointer 0, -fno-exceptions 70, without QT_NO_DEBUG 86, not PIC 31, -fvisibility=hidden 57, -fvisibility-inlines-hidden 89, -fno-strict-overflow 91, -fno-strict-aliasing 54, -fstack-protector 91. Flags that change nothing here cannot be told apart by these units.
- No DcpAppletIf in this library.
- SONAME: `libtimepicker.so.1`
- XDEFS: `'-DM_LIBRARY_NAME="libtimepicker"'` (string in the registration of the styles)

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| timepicker | 4ab0120c | 1844 | 19 | 1 | 19 | source written |
| timepickerview | 4ab01940 | 8432 | 28 | 1 | 28 | source written |

2 units with 10276 bytes; left: 0 units with 0 bytes. Generated units: 7, all functions equal in 7.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- `-fno-strict-overflow` is needed: without it `-width / 2` in drawContents is folded to `-(width / 2)`.
- All member names and the names of the parameters and enumerators are guesses, except the functions, signals, properties and style attributes. `modulo` has its name from the symbol table.
- `m_unused` (0x14 of the view) is never read or written. `offset` of the private class is always 0.
- The hours branch of mouseMoveEvent calls `modulo` and sets the hour in both branches: one call after them gives other code.

## Bugs of the original that are kept

- `m_minute -= 0.5` for a minute over 60 (a double subtracted from an int; 61 becomes 60).
- pi is written as 3.1416, 1.5708 and 4.7124.
- animateHours and animateMinutes draw with a QPainter that has no device.
- m_hoursChanged and m_minutesChanged are not set in the constructor and never read.
- The time stamp difference for the feedback is truncated to an int.

## State

Source complete, library linked. `relcmp`: 138 of 138 functions, .rodata, .data and .init_array equal; checklib,
strdiff, mocdata, mocdiff, vtcheck, sizeofcheck, layoutcheck without a difference. .text is 32 bytes longer
(start-up code and padding of the linker). It has never been run.
