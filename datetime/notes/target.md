# datetime

Page "Date and time".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run datetime flagtest`), functions still equal of 55: -Os 16, -O1 6, -O3 2, -fomit-frame-pointer 6, -fno-exceptions 54, without QT_NO_DEBUG 44, not PIC 13, -fvisibility=hidden 32, -fvisibility-inlines-hidden 55, -fno-strict-overflow 55, -fno-strict-aliasing 44, -fstack-protector 55. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| timezonemodel | 145fc | 27752 | 56 |  |  | draft header |
| settings | 1b264 | 11940 | 34 |  |  | draft header |
| autosyncbutton | 1e108 | 4212 | 17 | 1 |  | draft header |
| dateview | 1f17c | 5128 | 33 | 1 |  | draft header |
| timeview | 20584 | 9380 | 29 | 1 |  | draft header |
| timezoneview | 22a28 | 17276 | 45 |  |  | draft header |
| mainview | 26da4 | 7636 | 30 |  |  | draft header |
| brief | 28b78 | 3448 | 11 | 3 |  | draft header |
| drilllistitem | 298f0 | 1768 | 11 |  |  | draft header |
| applet | 29fd8 | 3872 | 34 | 3 |  | draft header |

10 units with 92412 bytes; left: 10 units with 92412 bytes. Generated units: 11, all functions equal in 11.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- TimeFormatId and ClockTypeId are declared in settings.h with unknown values; viewid.h holds View::Id. The place of these enums is a guess.
- NEEDED has libtimed after pthread and no unusual gaps; set the link order when the library is linked for the first time.

## Open points

- Nothing but the generated units is written. The library has not been linked.
