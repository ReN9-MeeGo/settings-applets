# counters

Page "Counters", a frame around libdatacounterdialog. Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run counters flagtest`), functions still equal of 14: -Os 4, -O1 3, -O3 2, -fomit-frame-pointer 3, -fno-exceptions 12, without QT_NO_DEBUG 12, not PIC 5, -fvisibility=hidden 8, -fvisibility-inlines-hidden 14, -fno-strict-overflow 14, -fno-strict-aliasing 12, -fstack-protector 14. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| countersapplet | 2704 | 4560 | 25 | 1 | 25 | source written |
| countersbrief | 38d4 | 176 | 3 |  | 3 | source written |

2 units with 4736 bytes; left: 0 units with 0 bytes. Generated units: 2, all functions equal in 2.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; the borders come from the order of the functions and the static data.
- The QPointer at 0xc of CountersApplet holds the page; m_brief is a DcpBrief *, a CountersBrief * gives other registers. Names of members are guesses.
- Order: a wrong function order shows as "ORDER" (string offsets) or as another set of functions with an inlined mDebugStream. gcc 4.4 emits
  roughly in reverse source order, but which calls are inlined depends on the whole unit, so do not move functions in a finished source.
- `AFTER_x := y` in config.mk puts the unit y without code behind x in the link; the order of the strings in .rodata shows the place.
- include/compat/mlocale.h is the SDK header plus toLocalizedNumbers and toLatinNumbers, copied from call-history-match.

## Nokia bugs and oddities, kept

- None seen.

## Open points

- None in the code. The library is compiled, linked and compared; it was not run.
