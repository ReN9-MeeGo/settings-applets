# datepicker2

Date picker library, prelinked at 0x488e0000, hidden visibility.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`. Every moc and mgen unit is equal with these flags.
- No DcpAppletIf in this library.
- SONAME: `libdatepicker2.so.0`
- XDEFS: `'-DM_LIBRARY_NAME="libdatepicker2"'` (string in the registration of the styles)

## Units

<!-- UNITS -->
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
