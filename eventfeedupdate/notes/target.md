# eventfeedupdate

Page "Event feed updates": one combo box. Complete.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`.
- flagtest with sources, functions equal of 52: as built 52. On the 14 moc functions: -Os 3, -O1 2, -O3 2, frame pointer omitted 2, without QT_NO_DEBUG 12, not PIC 6, hidden visibility 8.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| eventfeedupdateapplet | 29dc | 892 | 21 |  | 21 | source written |
| eventfeedupdatebrief | 2d58 | 8916 | 17 | 1 | 17 | source written |

2 units with 9808 bytes; left: 0 units with 0 bytes. Generated units: 2, all functions equal in 2.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Names of the members of EventFeedUpdateBrief (updateIntervalItem, currentIndex, intervals, intervalTexts).
- viewMenuItems returns `QVector<MAction *>(0)`: the code needs the constructor with a size.

## Open points

- The order of a few functions inside a unit differs from the original (`./run eventfeedupdate symorder`): __tcf_0 and __tcf_1 (destructors of the two name tables of dcpwidgettypes.h), constructBrief and viewMenuItems. The code is the same; other include orders and other headers did not change it.
- .text is 28 bytes longer than in the original, all of it in the start-up code of the toolchain or the linker, not in a function of a unit.
