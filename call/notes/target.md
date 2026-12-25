# call

Page "Call" (call forwarding, caller id, call waiting). Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run call flagtest`), functions still equal of 152: -Os 33, -O1 15, -O3 11, -fomit-frame-pointer 15, -fno-exceptions 135, without QT_NO_DEBUG 128, not PIC 32, -fvisibility=hidden 63, -fvisibility-inlines-hidden 152, -fno-strict-overflow 152. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.
- RPATH: `/usr/lib`

## Units

<!-- UNITS -->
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
