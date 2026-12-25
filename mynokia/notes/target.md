# mynokia

Page "My Nokia": subscribe by SMS. Complete.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`.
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

- The order of a few functions inside a unit differs from the original (`./run mynokia symorder`): the destructors of SpinnerWidget and the short functions of MyNokiaApplet. The code is the same; other include orders and other headers did not change it.
