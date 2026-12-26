# datetime

Page "Date and time".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run datetime flagtest`), functions still equal of 55: -Os 16, -O1 6, -O3 2, -fomit-frame-pointer 6, -fno-exceptions 54, without QT_NO_DEBUG 44, not PIC 13, -fvisibility=hidden 32, -fvisibility-inlines-hidden 55, -fno-strict-overflow 55, -fno-strict-aliasing 44, -fstack-protector 55. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| timezonemodel | 145fc | 27752 | 56 |  | 56 | source written |
| settings | 1b264 | 11940 | 34 |  | 34 | source written |
| autosyncbutton | 1e108 | 4212 | 17 | 1 | 17 | source written |
| dateview | 1f17c | 5128 | 33 | 1 | 33 | source written |
| timeview | 20584 | 9380 | 29 | 1 | 29 | source written |
| timezoneview | 22a28 | 17276 | 45 |  | 45 | source written |
| mainview | 26da4 | 7636 | 30 |  | 30 | source written |
| brief | 28b78 | 3448 | 11 | 1 | 11 | source written |
| drilllistitem | 298f0 | 1768 | 11 |  | 11 | source written |
| applet | 29fd8 | 3872 | 34 | 1 | 34 | source written |

10 units with 92412 bytes; left: 0 units with 0 bytes. Generated units: 11, all functions equal in 11.
<!-- /UNITS -->

## Results

- 355 of 355 functions equal (96796 bytes), relcmp the same, .rodata identical, 11 of 11 moc tables equal, mocdiff without differences, 291 strings with none missing or extra.
- .text is 28 bytes longer: start-up code of the toolchain, as in the other applets.
- Function order equal in all units but timezoneview (functions sit in another place, their code is equal). The order in the source follows the addresses; a search over other orders came down to one function (updateCell) in another place, but the shuffled source is not worth it.
- Only compiled and compared, never run.

## Guesses

- Unit names textid, titlewidget and viewid, the names in View::Id, TimeFormatId and ClockTypeId, and the place of the last two in settings.h. The texts in textid are exported, their names are real.
- All member and local names, the struct with the two gconf keys, TimeZoneCell::init, TimezoneContentItemCreator::setHighlightText, GmtCacher::toFilter, and the empty inline function `timestamp` that takes the names of the time marks.
- textid has only data. Its strings are the first of the library, see FIRST in config.mk.
- include/msheet.h (and MSheet) is the public header of a later libmeegotouch: the one in the SDK has no setSystemwideModeOrientation.
- datepicker2 and timepicker belong to other targets; only their public headers are used.
- Members that nothing uses: MainView 0x20 to 0x2b and 0x34, TimeZoneView 0x1c and 0x20, Settings 0x74 (QString). Applet stores the referer and never reads it.

## Forms that matter for equal code

- `-fno-strict-overflow`, as in regionformat.
- The function order of timezonemodel: with another order QVector<tRegionData>::realloc gets one store in another place. The same happens when a header gets new declarations (seen with toLocalizedNumbers in include/compat/mlocale.h): search for another order then.
- TimeZoneModel::itemData: two separate tests of the row, then an `if` for each role.
- QStringBuilder (`%`) where the original appends without temporaries.
- Applet::title picks the id in a switch with the order TimeZone, Date, Time.
- Settings::setAutoTimeZone tests `enable && !cellularNetworkIsAvailable()` first and `!enable` after it.

## Nokia bugs that are kept

- TimeZoneModel does not set cityDb and buckets in its constructor. It only works because the one object is static.
- setAutoTimeZone writes "auto system time" in its error message.
- pickerTimeChangedSlot, daySelected and the two timeOrDateChangedSlot build a QDateTime that nobody uses.

## Open points

- None in the code.
