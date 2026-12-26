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
| datacountervalue | d93c | 1568 | 8 |  | 8 | source written |
| datacounterdialog | df5c | 5228 | 11 |  | 11 | source written |
| datacounterwidget | f3c8 | 23112 | 32 | 1 | 32 | source written |
| dataamountwidget | 14e10 | 2192 | 11 |  | 11 | source written |
| storageif | 156a0 | 18688 | 13 | 1 | 11 | source, not all equal; same code in network |
| countercontainer | 19fa0 | 24396 | 32 | 1 | 32 | source written |
| settingsitem | 1feec | 9488 | 33 |  | 33 | source written; same code in call, network, sim |
| calltimersdialog | 223fc | 492 | 3 |  | 3 | source written |
| calltimerscontainer | 225e8 | 15800 | 10 |  | 10 | source written |

9 units with 100964 bytes; left: 0 units with 0 bytes. Generated units: 8, all functions equal in 8.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; the borders come from the order of the functions and the static data.
- The inline helpers of DataCounterValue, the accessors of CounterContainer, the Type names, DataAmountWidgetType names and all private members are guesses.
- FORMAT is an exported global of calltimerscontainer.cpp; the place of its string shows the unit.
- DataCounterValue has its own copy constructor (a guess): without it returned values are kept in registers and the code differs.
- DataCounterWidget uses the catalog "cellular-adaptation", DataAmountWidget "libdatacounterdialog".
- Order: a wrong function order shows as "ORDER" (string offsets) or as another set of functions with an inlined mDebugStream. gcc 4.4 emits
  roughly in reverse source order, but which calls are inlined depends on the whole unit, so do not move functions in a finished source.
- `AFTER_x := y` in config.mk puts the unit y without code behind x in the link; the order of the strings in .rodata shows the place.
- include/compat/mlocale.h is the SDK header plus toLocalizedNumbers and toLatinNumbers, copied from call-history-match.

## Nokia bugs and oddities, kept

- CounterContainer does not initialise m_resetItem, m_warningItem, m_periodEdit and m_periodLabel in the constructor list.
- CallTimersContainer has an unused member at 0x1c. The object name "warningPeriodIput_%1" has a typing error.
- warningSwitchToggled and warningPeriodChanged use qobject_cast(sender()) without a check for 0.
- localDateString shows the current date for a malformed date.

## Open points

- NONMATCHING: StorageIf::StorageIf (C1 and C2, 2584 bytes each): same instructions, but this, i and the GOT address are in other registers.
  bisim says equal. About 60 source variants (loop forms, foreach, helper functions, locals, keyPath variants) and all 120 function orders do not change it.
- The library is compiled, linked and compared; it was not run.
