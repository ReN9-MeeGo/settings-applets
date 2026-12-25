# timepicker

Time picker library, prelinked at 0x4aaf8000.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc and mgen unit is equal with these flags.
- No DcpAppletIf in this library.
- SONAME: `libtimepicker.so.1`
- XDEFS: `'-DM_LIBRARY_NAME="libtimepicker"'` (string in the registration of the styles)

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| timepicker | 4ab0120c | 1844 | 19 | 1 |  | draft header |
| timepickerview | 4ab01940 | 8432 | 28 | 1 |  | draft header |

2 units with 10276 bytes; left: 2 units with 10276 bytes. Generated units: 7, all functions equal in 7.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- The default hour of TimePickerModel is 7 (constructor).

## Open points

- Nothing but the generated units is written. The library has not been linked.
