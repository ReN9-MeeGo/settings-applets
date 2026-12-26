# sim

Page "SIM card" (PIN query, SIM lock). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run sim flagtest`), functions still equal of 82: -Os 26, -O1 15, -O3 9, -fomit-frame-pointer 15, -fno-exceptions 77, without QT_NO_DEBUG 69, not PIC 24, -fvisibility=hidden 42, -fvisibility-inlines-hidden 82, -fno-strict-overflow 82, -fno-strict-aliasing 69, -fstack-protector 82. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| simapplet | ddd4 | 4884 | 25 | 1 | 25 | source written |
| simwidget | f0e8 | 2532 | 3 |  | 3 | source written |
| simcontainer | facc | 10192 | 19 |  | 19 | source written |
| simbrief | 1229c | 176 | 3 |  | 3 | source written |
| simlogic | 1234c | 18432 | 21 | 1 | 21 | source written |
| drilldownlistitem | 16b4c | 2280 | 18 | 1 | 18 | source written; same code in call, network |
| styledlistitem | 17434 | 1236 | 10 |  | 10 | source written; same code in call, network |
| settingsitem | 17908 | 9488 | 33 |  | 33 | source written; same code in call, datacounterdialog, network |
| mceif | 19e18 | 17260 | 13 |  | 13 | source written; same code in call, network |
| simchecker | 1e184 | 11424 | 9 |  | 9 | source written; same code in call, network |
| headerwidget | 20e24 | 3512 | 4 |  | 4 | source written; same code in network |

11 units with 81416 bytes; left: 0 units with 0 bytes. Generated units: 12, all functions equal in 12.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; the borders come from the order of the functions and the static data.
- Names of private members, helpers and `named()` in simlogic.cpp are guesses. Public class, slot and signal names come from moc and strings.
- PinQueryInterface is declared before SimLogic in simlogic.h: the order of the moc strings shows it. Its isValid() is above the constructor.
- include/compat/simlock.h is our declaration of libSimlockQt, copied from celluid-match.
- SimChecker::Status has no enumerator for -1, but SimLogic starts with -1 and errorText has a case for it.
- Order: a wrong function order shows as "ORDER" (string offsets) or as another set of functions with an inlined mDebugStream. gcc 4.4 emits
  roughly in reverse source order, but which calls are inlined depends on the whole unit, so do not move functions in a finished source.
- `AFTER_x := y` in config.mk puts the unit y without code behind x in the link; the order of the strings in .rodata shows the place.
- include/compat/mlocale.h is the SDK header plus toLocalizedNumbers and toLatinNumbers, copied from call-history-match.

## Nokia bugs and oddities, kept

- SimContainer::showErrorItem looks for the activate item instead of the error item (`sic`), so addItem runs although the error item is already in the layout.
- SimLogic makes a QString of the D-Bus method name and does not use it; PinQueryInterface ignores its service argument.
- MceIf::checkOffline treats a failed query as online.

## Open points

- None in the code. The library is compiled, linked and compared; it was not run.
