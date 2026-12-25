# displaylanguage

Page "Language".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run displaylanguage flagtest`), functions still equal of 28: -Os 8, -O1 2, -O3 4, -fomit-frame-pointer 2, -fno-exceptions 28, without QT_NO_DEBUG 21, not PIC 8, -fvisibility=hidden 16, -fvisibility-inlines-hidden 28, -fno-strict-overflow 28, -fno-strict-aliasing 21, -fstack-protector 28. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- Unit name message is a guess.
- NEEDED starts with qmsystem2, QtXml, QtGui, QtCore, pthread, timed: the .pro file added them before the MeeGoTouch libraries.

## Open points

- Nothing but the generated units is written. The library has not been linked.
