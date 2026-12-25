# mynokia

Page "My Nokia": subscribe by SMS. Complete.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`.
- Other flags on the moc units, functions still equal of 15: -Os 3, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 14, without QT_NO_DEBUG 10, not PIC 2, -fno-strict-overflow 15, -fno-strict-aliasing 11, -fstack-protector 15.
- interfaceVersion returns 9: built with the older libduicontrolpanel headers, the ones of the SDK (DCPINC).
- NEEDED has no libm, pthread or meegotouchsettings: linked with --as-needed.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| log | 5564 | 364 | 1 |  | 1 | source written |
| mynokiabusinesslogic | 56d0 | 2640 | 13 |  | 13 | source written |
| mynokiaapplet | 6120 | 1508 | 30 |  | 30 | source written |
| spinnerwidget | 6704 | 1832 | 14 |  | 14 | source written |
| mynokiawidget | 6e2c | 5212 | 19 |  | 19 | source written |

5 units with 11556 bytes; left: 0 units with 0 bytes. Generated units: 4, all functions equal in 4.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Real names: the slots and signals, simAvailable and setSubscribed (from `__PRETTY_FUNCTION__` strings).
- Guessed names: logMessage, LogType, isSupported, isSubscribed, createSpinner, createContent, addLabel, setBusy, all members, and the unit log.
- include/phoneactivation.h is our declaration of the closed libphoneactivation; SignupInfo3 is a guessed name.

## Open points

- `relcmp` finds every code word, .rodata and the data sections equal; the functions are in the original order (`./run mynokia symorder`).
