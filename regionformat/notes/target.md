# regionformat

Page "Regional format".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run regionformat flagtest`), functions still equal of 55: -Os 20, -O1 10, -O3 5, -fomit-frame-pointer 10, -fno-exceptions 54, without QT_NO_DEBUG 44, not PIC 18, -fvisibility=hidden 33, -fvisibility-inlines-hidden 55, -fno-strict-overflow 55, -fno-strict-aliasing 44, -fstack-protector 55. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| drilldownitem | 1116c | 1652 | 11 |  | 11 | source written |
| regionconf | 117e0 | 7860 | 25 |  | 25 | source written |
| regionmodel | 13694 | 5000 | 20 |  | 20 | source written |
| businesslogic | 14a1c | 5428 | 26 | 1 | 26 | source written |
| infoitem | 15f50 | 3120 | 11 |  | 11 | source written |
| widgetlist | 16b80 | 1124 | 12 |  | 12 | source written |
| regionview | 16fe4 | 19652 | 68 | 1 | 68 | source written |
| mainview | 1bca8 | 6376 | 25 |  | 25 | source written |
| brief | 1d590 | 512 | 4 |  | 4 | source written |
| applet | 1d790 | 3864 | 36 | 1 | 36 | source written |

10 units with 54588 bytes; left: 0 units with 0 bytes. Generated units: 11, all functions equal in 11.
<!-- /UNITS -->

## Results

- 293 of 293 functions equal (58404 bytes), relcmp the same, .rodata identical, 11 of 11 moc tables equal, mocdiff without differences, 155 strings with none missing or extra.
- .text is 24 bytes longer: 28 bytes of start-up code of the toolchain minus alignment.
- Function order equal in all units but regionview: onItemClicked is emitted before scrollToSelected instead of after initListView. No order of the source that was tried changes it.
- Only compiled and compared, never run.

## Guesses

- Unit names textid, titlewidget and viewid, and the names of the constants in View::Id. The texts in textid are exported, their names are real.
- All member and local names, the function translate() and the struct with the two paths of the region list.
- textid has only data. Its strings stand behind those of businesslogic, see AFTER_businesslogic in config.mk.
- RegionHeaderCell::createLayout is inline in the header.
- Members that nothing uses: InfoItem 0x1c and 0x20, RegionView 0x20. Applet stores the referer and never reads it.

## Nokia bugs that are kept

- readRegionConfig reads `fields[0]` and `fields[1]` without a check of the number of fields.
- fastRegionName returns an empty string when the list is already filled.

## Open points

- None in the code.
