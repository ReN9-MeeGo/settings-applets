# network

Page "Mobile network" (operator, network mode, data). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run network flagtest`), functions still equal of 118: -Os 36, -O1 15, -O3 8, -fomit-frame-pointer 15, -fno-exceptions 108, without QT_NO_DEBUG 95, not PIC 29, -fvisibility=hidden 64, -fvisibility-inlines-hidden 116, -fno-strict-overflow 118, -fno-strict-aliasing 95, -fstack-protector 118. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| networkwidget | 18f5c | 19724 | 32 | 1 | 32 | source written |
| networkcontainer | 1dc68 | 19444 | 18 |  | 18 | source written |
| switchitem | 2285c | 3892 | 7 |  | 7 | source written |
| networkdatacontainer | 23790 | 17044 | 29 | 1 | 29 | source written |
| networkcellwidget | 27a24 | 4680 | 12 |  | 12 | source written |
| selectionwidget | 28c6c | 7308 | 16 |  | 16 | source written |
| operatorcontainer | 2a8f8 | 19652 | 36 | 1 | 36 | source written |
| selectionmodewidget | 2f5bc | 7772 | 17 |  | 17 | source written |
| operatoritem | 31418 | 5568 | 20 |  | 20 | source written |
| operatorlist | 329d8 | 18100 | 43 |  | 43 | source written |
| networkmodehandler | 3708c | 20408 | 18 |  | 18 | source written |
| storageif | 3c044 | 18688 | 13 | 1 | 11 | source, not all equal; same code in datacounterdialog |
| drilldownlistitem | 40944 | 2280 | 18 | 1 | 18 | source written; same code in call, sim |
| settingsitem | 4122c | 9488 | 33 |  | 33 | source written; same code in call, datacounterdialog, sim |
| styledlistitem | 4373c | 1236 | 10 |  | 10 | source written; same code in call, sim |
| networkchecker | 43c10 | 11704 | 9 |  | 9 | source written; same code in call |
| headerwidget | 469c8 | 3512 | 4 |  | 4 | source written; same code in sim |
| simchecker | 47780 | 11424 | 9 |  | 9 | source written; same code in call, sim |
| networkapplet | 4a420 | 1364 | 22 | 1 | 22 | source written |
| networkbrief | 4a974 | 5640 | 9 | 1 | 9 | source written |
| mceif | 4bf7c | 17260 | 13 |  | 13 | source written; same code in call, sim |

21 units with 226188 bytes; left: 0 units with 0 bytes. Generated units: 22, all functions equal in 22.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; the borders come from the order of the functions and the static data.
- StorageKeys names, NetworkApplet::PageId, the roaming permission enum, OperatorEntry fields and all private members are guesses.
- NetworkWidget::m_simStatus is an int, not SimChecker::Status: only then the comparison in updateContainers is equal. -1 means unknown.
- The pages of NetworkApplet are QPointer<DcpWidget>.
- datacountersettings.h from celluid-match gives the same static initialiser in every unit that includes storageif.h.
- Many slots and signals have no parameter name in the headers: the moc data shows it.
- Order: a wrong function order shows as "ORDER" (string offsets) or as another set of functions with an inlined mDebugStream. gcc 4.4 emits
  roughly in reverse source order, but which calls are inlined depends on the whole unit, so do not move functions in a finished source.
- `AFTER_x := y` in config.mk puts the unit y without code behind x in the link; the order of the strings in .rodata shows the place.
- include/compat/mlocale.h is the SDK header plus toLocalizedNumbers and toLatinNumbers, copied from call-history-match.

## Nokia bugs and oddities, kept

- OperatorContainer::m_searching is not initialised by the constructor.
- OperatorContainer::retranslateUi replaces the disabled "no networks" entry by one without the "disabled" mark.
- NetworkWidget has an unused member at 0x2c. NetworkContainer sets the margins of its layout twice.

## Open points

- NONMATCHING: StorageIf::StorageIf (C1 and C2, 2584 bytes each): same instructions, but this, i and the GOT address are in other registers.
  bisim says equal. About 60 source variants (loop forms, foreach, helper functions, locals, keyPath variants) and all 120 function orders do not change it.
- The library is compiled, linked and compared; it was not run.
