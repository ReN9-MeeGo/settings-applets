# call

Page "Call" (call forwarding, caller id, call waiting). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run call flagtest`), functions still equal of 152: -Os 33, -O1 15, -O3 11, -fomit-frame-pointer 15, -fno-exceptions 135, without QT_NO_DEBUG 128, not PIC 32, -fvisibility=hidden 63, -fvisibility-inlines-hidden 152, -fno-strict-overflow 152, -fno-strict-aliasing 127, -fstack-protector 152. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| callwidget | 186c8 | 19740 | 24 |  | 20 | source, not all equal |
| callcontainer | 1d3e4 | 18012 | 27 | 1 | 27 | source written |
| forwardingwidget | 21a40 | 10116 | 14 |  | 14 | source written |
| forwardingcontainer | 241c4 | 26884 | 46 |  | 38 | source, not all equal |
| forwardingitem | 2aac8 | 10192 | 23 |  | 23 | source written |
| forwardingsheet | 2d298 | 10424 | 15 |  | 15 | source written |
| actionqueue | 2fb50 | 26372 | 45 | 1 | 40 | source, not all equal |
| cellularif | 36254 | 19096 | 20 |  | 20 | source written |
| clirhandler | 3acec | 20848 | 16 |  | 16 | source written |
| networkchecker | 3fe5c | 11704 | 9 |  | 9 | source written; same code in network |
| drilldownlistitem | 42c14 | 2280 | 18 | 1 | 18 | source written; same code in network, sim |
| simchecker | 434fc | 11424 | 9 |  | 9 | source written; same code in network, sim |
| styledlistitem | 4619c | 1236 | 10 |  | 10 | source written; same code in network, sim |
| settingsitem | 46670 | 9488 | 33 |  | 33 | source written; same code in datacounterdialog, network, sim |
| callapplet | 48b80 | 3208 | 22 | 1 | 22 | source written |
| callbrief | 49808 | 176 | 3 |  | 3 | source written |
| anonymity | 498b8 | 15828 | 19 |  | 18 | source, not all equal |
| mceif | 4d68c | 17260 | 13 |  | 13 | source written; same code in network, sim |

18 units with 234288 bytes; left: 0 units with 0 bytes. Generated units: 19, all functions equal in 19.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- All member names, parameter names, private helpers without a string and return types that nothing uses are guesses.
- Guessed enumerators: SimChecker::Status (`Unknown = -1` is the start value of the callers), SettingsItem::ItemStyle, CellularAction::Type, Operation and DivertType. The numbers are from the code.
- The names of the ids in dcpcall.h are guesses, the strings are not. dcpcall has data only; its strings lie behind those of cellularif, hence `AFTER_cellularif`.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- haptics.h, infowidget.h and events.h are from celluid-match. CellularIf is not the class of the same name there.
- The function order of the sources was found by a search: gcc emits in about reverse source order, and the order decides which calls of mDebugStream are inlined (the inliner stops at the unit growth limit). First make each function right with `--param max-inline-insns-single=200`, then look for the order.

## Bugs of the original that are kept

- CallWidget::updateContainers counts up while it removes items, so every other item stays in the layout.
- ForwardingContainer: m_currentItem is not set in the constructor.

## State

Source complete, library linked, never run. 500 of 518 functions equal, 235440 of 254292 bytes; .rodata has the
same size and the same 697 strings, but in another order; .data.rel.ro, .data and .init_array are equal.
`semcheck` lists the open functions because of the string offsets.

Function order still open:

- callwidget: activateSimPressed must come before pinQueryDone. Left: a string offset in 4 functions.
- forwardingcontainer: the original has mDebugStream inline in clearDivertNumber, the C2 constructor and the D2
  destructor, ours in clearDivertNumber, C2 and sheetAccepted. The rest is string offsets.
- actionqueue: the string of Haptics::playEvent(const QString &) belongs behind connectToPageAppearedSignal.
- settingsitem: every function is equal, but helpPlaceHolder is at another place in .text.

NONMATCHING, with the same number of instructions:

- ActionQueue::processQueue: two stack slots of the traces are swapped; 8 forms of the branches tried.
- Anonymity::setCallerIdSending: other registers in the loop of ~QStringList; about 13 forms tried.

`bisim` says equal for 15 of the 18. ~ForwardingContainer is proven only for D1: for D2, which has mDebugStream
inline in the original, `-i_Z12mDebugStreamRK7QString` ends with DIFFERENT OR UNKNOWN. Both come from the same body.
For the other two
only with `--param max-inline-insns-single=200` for the unit, where mDebugStream is a call as in the original:
sheetAccepted, and removeItem. In the normal build bisim reports r1 at the `delete item` call of removeItem: the
original has the function address there, ours a leftover; a deleting destructor takes no second argument.
Then both functions differ from the original in the string offset only.
