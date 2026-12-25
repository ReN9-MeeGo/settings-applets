# datacounterdialog

Library with the call timers and data counters. Used by call, network and counters. Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run datacounterdialog flagtest`), functions still equal of 44: -Os 16, -O1 8, -O3 3, -fomit-frame-pointer 8, -fno-exceptions 38, without QT_NO_DEBUG 35, not PIC 13, -fvisibility=hidden 26, -fvisibility-inlines-hidden 42, -fno-strict-overflow 44, -fno-strict-aliasing 36, -fstack-protector 44. Flags that change nothing here cannot be told apart by these units.
- No DcpAppletIf in this library.
- SONAME: `libdatacounterdialog.so.1`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| datacountervalue | d93c | 1568 | 8 |  |  | draft header |
| datacounterdialog | df5c | 5228 | 11 |  |  | draft header |
| datacounterwidget | f3c8 | 23112 | 32 | 1 |  | draft header |
| dataamountwidget | 14e10 | 2192 | 11 |  |  | draft header |
| storageif | 156a0 | 18688 | 13 | 1 |  | draft header; same code in network |
| countercontainer | 19fa0 | 24396 | 32 | 1 |  | draft header |
| settingsitem | 1feec | 9488 | 33 |  |  | draft header; same code in call, network, sim |
| calltimersdialog | 223fc | 492 | 3 |  |  | draft header |
| calltimerscontainer | 225e8 | 15800 | 10 |  |  | draft header |

9 units with 100964 bytes; left: 9 units with 100964 bytes. Generated units: 8, all functions equal in 8.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- celluid-match has other classes for the same data (dataamount, datacounterif); compare them with dataamountwidget and datacountervalue before writing.
- countercontainer.h includes datacountersettings.h, directly or through storageif.h.

## Open points

- Nothing but the generated units is written. The library has not been linked.
