# nfc

Page "NFC".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run nfc flagtest`), functions still equal of 9: -Os 2, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 9, without QT_NO_DEBUG 6, not PIC 3, -fvisibility=hidden 6, -fvisibility-inlines-hidden 9, -fno-strict-overflow 9, -fno-strict-aliasing 6, -fstack-protector 9.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| nfcapplet | 5014 | 1620 | 31 |  |  | draft header |
| nfcwidget | 5668 | 840 | 11 |  |  | draft header |
| nfcbrief | 59b0 | 296 | 5 |  |  | draft header |

3 units with 2756 bytes; left: 3 units with 2756 bytes. Generated units: 3, all functions equal in 3.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
