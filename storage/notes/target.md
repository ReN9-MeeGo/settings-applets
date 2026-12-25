# storage

Page "Storage".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run storage flagtest`), functions still equal of 36: -Os 11, -O1 2, -O3 5, -fomit-frame-pointer 2, -fno-exceptions 35, without QT_NO_DEBUG 26, not PIC 10, -fvisibility=hidden 22, -fvisibility-inlines-hidden 36, -fno-strict-overflow 36, -fno-strict-aliasing 26, -fstack-protector 36. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| mainwidget | e8b4 | 3820 | 14 |  |  | draft header |
| storagedata | f7a0 | 10172 | 16 |  |  | draft header |
| storagewidget | 11f5c | 1576 | 12 |  |  | draft header |
| activestoragewidget | 12584 | 1948 | 11 |  |  | draft header |
| sumwidget | 12d20 | 3508 | 15 |  |  | draft header |
| stringie | 13ad4 | 3996 | 8 | 2 |  | draft header |
| storageapplet | 14a70 | 1880 | 25 |  |  | draft header |
| appdatapage | 151c8 | 2348 | 9 |  |  | draft header |
| appdatalist | 15af4 | 2880 | 18 |  |  | draft header |
| listitem | 16634 | 2316 | 12 |  |  | draft header |
| appdatalistmodel | 16f40 | 9940 | 26 | 1 |  | draft header |
| appdatalistentry | 19614 | 220 | 3 |  |  | no draft |
| userdatapage | 196f0 | 1336 | 9 |  |  | draft header |
| charbufutils | 19c28 | 184 | 1 |  |  | draft header |
| packageinfofetcher | 19ce0 | 5628 | 13 | 1 |  | draft header |
| storageappletutils | 1b2dc | 2200 | 4 | 2 |  | draft header |

16 units with 53952 bytes; left: 16 units with 53952 bytes. Generated units: 10, all functions equal in 10.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- LDFLAGS --as-needed: NEEDED has no libm, pthread or meegotouchsettings, the same gap that --as-needed explains in mynokia. Not proven until the library is linked.
- AppDataList::Model and AppDataList::PackageInfoFetcher are nested classes with their own headers.

## Open points

- Nothing but the generated units is written. The library has not been linked.
