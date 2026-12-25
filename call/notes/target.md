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
| callwidget | 186c8 | 19740 | 24 |  |  | draft header |
| callcontainer | 1d3e4 | 18012 | 27 | 1 |  | draft header |
| forwardingwidget | 21a40 | 10116 | 14 |  |  | draft header |
| forwardingcontainer | 241c4 | 26884 | 46 | 1 |  | draft header |
| forwardingitem | 2aac8 | 10192 | 23 |  |  | draft header |
| forwardingsheet | 2d298 | 10424 | 15 |  |  | draft header |
| actionqueue | 2fb50 | 26372 | 45 | 2 |  | draft header |
| cellularif | 36254 | 19096 | 20 |  |  | draft header |
| clirhandler | 3acec | 20848 | 16 |  |  | draft header |
| networkchecker | 3fe5c | 11704 | 9 |  |  | draft header; same code in network |
| drilldownlistitem | 42c14 | 2280 | 18 | 1 |  | draft header; same code in network, sim |
| simchecker | 434fc | 11424 | 9 |  |  | draft header; same code in network, sim |
| styledlistitem | 4619c | 1236 | 10 |  |  | draft header; same code in network, sim |
| settingsitem | 46670 | 9488 | 33 |  |  | draft header; same code in datacounterdialog, network, sim |
| callapplet | 48b80 | 3208 | 22 | 1 |  | draft header |
| callbrief | 49808 | 176 | 3 |  |  | draft header |
| anonymity | 498b8 | 15828 | 19 | 1 |  | draft header |
| mceif | 4d68c | 17260 | 13 |  | 12 | source, not all equal; same code in network, sim |

18 units with 234288 bytes; left: 17 units with 217028 bytes. Generated units: 19, all functions equal in 19.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- Reused as they are from celluid-match: haptics.h (Haptics::playEvent is inline in actionqueue), infowidget.h, events.h. mceif.cpp needed two more functions than the version in celluid (offlineToBool, callingToBool).
- CellularIf is not the class of the same name in celluid-match (that one is for the SIM). It has to be written.
- cellularaction.h: CellularAction has 0x14 bytes and a QString at 0xc; the member names and all enum values are guesses.
- The second Telepathy pointer of Anonymity (0xc) is declared as AccountPtr. That type is a guess.

## Open points

- Nothing but the generated units, mceif is written. The library has not been linked.
- NONMATCHING: MceIf::checkOffline(), two stack slots are swapped; bisim says equal.
