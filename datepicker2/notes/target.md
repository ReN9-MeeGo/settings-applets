# datepicker2

Date picker library, prelinked at 0x488e0000, hidden visibility.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`. Every moc and mgen unit is equal with these flags.
- Other flags on the same generated units (`./run datepicker2 flagtest`), functions still equal of 290: -Os 10, -O1 0, -O3 35, -fomit-frame-pointer 0, -fno-exceptions 245, without QT_NO_DEBUG 279, not PIC 146, -fno-strict-overflow 290, -fno-strict-aliasing 121, -fstack-protector 290. Flags that change nothing here cannot be told apart by these units.
- No DcpAppletIf in this library.
- SONAME: `libdatepicker2.so.0`
- XDEFS: `'-DM_LIBRARY_NAME="libdatepicker2"'` (string in the registration of the styles)

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| ampmbutton | 488f5508 | 2960 | 31 | 17 |  | draft header |
| ampmbuttonview | 488f6098 | 868 | 12 | 6 |  | draft header |
| datepicker | 488f63fc | 46836 | 151 | 52 | 3 | skeleton |
| datetimepanel | 48901af0 | 3952 | 37 | 5 |  | draft header |
| datetimepanelview | 48902a60 | 3324 | 16 | 4 |  | draft header |
| scrollcanvas | 4890375c | 9188 | 52 | 5 |  | draft header |
| timeformat | 48905b40 | 60 | 2 | 2 |  | no draft |

7 units with 67188 bytes; left: 7 units with 67188 bytes. Generated units: 14, all functions equal in 14.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- Classes with their vtable in .dynsym are declared with Q_DECL_EXPORT; the real macro name is not known.
- Two setters have odd names in the exports and so in the style macros: setOtherMonthImageImage and setOtherMonthHighlightImageHighlightImage. weekendDayHighlightImage has its setter in lower case.
- MonthListItem has its moc code inside the datepicker unit, so the class and #include "datepicker.moc" are in datepicker.cpp (a skeleton).
- ScrollCanvas::unknownSlot77 is an inline virtual function that returns QPointF(); name and parameters are not known.
- The model defaults (dateFormat, timeFormat, amAlignment, am) come from the constructors.
- unit name timeformat is a guess.

## Open points

- Nothing but the generated units is written. The library has not been linked.
