# certificates

Page "Certificates".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every generated unit is equal with these flags.
- Other flags on the same generated units (`./run certificates flagtest`), functions still equal of 29: -Os 5, -O1 0, -O3 2, -fomit-frame-pointer 0, -fno-exceptions 26, without QT_NO_DEBUG 21, not PIC 3, -fvisibility=hidden 14, -fvisibility-inlines-hidden 29, -fno-strict-overflow 29, -fno-strict-aliasing 23, -fstack-protector 29.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| certificatesapplet | c0dc | 34696 | 69 | 1 |  | draft header |
| certificateslistwidget | 14864 | 6160 | 25 |  |  | draft header |
| certificatedetailsdialog | 16074 | 1504 | 14 |  |  | draft header |
| certificatesettingsdialog | 16654 | 3248 | 13 | 1 |  | draft header |
| certificatefilelistdialog | 17304 | 4792 | 21 |  |  | draft header |
| certificateinstalldialog | 185bc | 6316 | 18 | 1 |  | draft header |

6 units with 56716 bytes; left: 6 units with 56716 bytes. Generated units: 6, all functions equal in 6.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- aegis-certman 1.0.6 is on the DVD (LGPL): API of libaegis_certman. The strings name certificatesapplet.cpp and certificateslistwidget.cpp.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
