# Work packages

Three packages of about the same size, with no unit in two packages. Sizes are the bytes of the
units without source (generated units are done). A shared unit is counted once, with its owner.

## Cellular 1

| target | units | bytes | without |
|---|---|---|---|
| call | 17 | 217028 |  |
| timepicker | 2 | 10276 |  |
| datepicker2 | 7 | 67188 |  |
| total | 26 | 294492 | |

## Cellular 2

| target | units | bytes | without |
|---|---|---|---|
| network | 15 | 172796 | settingsitem, drilldownlistitem, styledlistitem, simchecker, networkchecker |
| sim | 5 | 36216 | settingsitem, drilldownlistitem, styledlistitem, simchecker, headerwidget |
| counters | 2 | 4736 |  |
| datacounterdialog | 7 | 72788 | settingsitem, storageif |
| total | 29 | 286536 | |

## Settings

| target | units | bytes | without |
|---|---|---|---|
| datetime | 10 | 92412 |  |
| displaylanguage | 9 | 69172 |  |
| regionformat | 10 | 54588 |  |
| storage | 16 | 53952 |  |
| devmode | 7 | 22288 |  |
| total | 52 | 292412 | |


Order inside a package:

- Cellular 1 writes the shared units first (settingsitem, drilldownlistitem, styledlistitem,
  simchecker, networkchecker): the units of Cellular 2 use their headers.
- Cellular 2 starts with storageif and headerwidget, then sim (small, shows the style of the
  code), network and datacounterdialog; counters is only a frame.
- Settings: devmode and storage first, then regionformat and displaylanguage, datetime last. It
  uses only the public functions of the two picker libraries, which are in their draft headers.

With two writers: call, network and sim to one (426 KB), everything else to the other (447 KB).

A shared unit lives in common-cellular/ and is compiled and compared in every target that has it.
Only its owner changes it. The original code of all shared units is byte for byte the same in the
targets that have them, except for names in drilldownlistitem that the tools give.
