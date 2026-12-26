# bluetooth

Page "Bluetooth".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run bluetooth flagtest`), functions still equal of 18: -Os 5, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 18, without QT_NO_DEBUG 12, not PIC 5, -fvisibility=hidden 12, -fvisibility-inlines-hidden 18, -fno-strict-overflow 18, -fno-strict-aliasing 12, -fstack-protector 18.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| bluetoothapplet | 9d64 | 2524 | 35 |  |  | draft header |
| bluetoothwidget | a740 | 1132 | 13 |  |  | draft header |
| bluetoothbrief | abac | 296 | 5 |  |  | draft header |
| devicelistwidget | acd4 | 8068 | 25 |  |  | draft header |
| mydevicesettingssheet | cc58 | 1360 | 12 |  |  | draft header |
| paireddevicesettingssheet | d1a8 | 1460 | 12 |  |  | draft header |

6 units with 14840 bytes; left: 6 units with 14840 bytes. Generated units: 6, all functions equal in 6.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
