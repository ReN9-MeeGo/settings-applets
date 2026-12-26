# locksettings

Page "Device lock".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`. Every generated unit is equal with these flags.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| drilldownitem | 7474 | 3088 | 17 | 11 |  | draft header |
| settingsapplet | 8084 | 3596 | 30 | 6 |  | draft header |
| settingsbrief | 8e90 | 2440 | 13 | 9 |  | draft header |
| settingswidget | 9818 | 45516 | 79 | 54 |  | draft header |

4 units with 54640 bytes; left: 4 units with 54640 bytes. Generated units: 2, all functions equal in 2.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- Almost nothing is exported: 80 functions have no name yet. PopupType is an enum (passed by value), its values are unknown.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
