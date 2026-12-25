# datetime

Page "Date and time".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run datetime flagtest`), functions still equal of 55: -Os 16, -O1 6, -O3 2, -fomit-frame-pointer 6, -fno-exceptions 54, without QT_NO_DEBUG 44, not PIC 13, -fvisibility=hidden 32, -fvisibility-inlines-hidden 55, -fno-strict-overflow 55, -fno-strict-aliasing 44, -fstack-protector 55. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- TimeFormatId and ClockTypeId are declared in settings.h with unknown values; viewid.h holds View::Id. The place of these enums is a guess.
- NEEDED has libtimed after pthread and no unusual gaps; set the link order when the library is linked for the first time.

## Open points

- Nothing but the generated units is written. The library has not been linked.
