# datepicker2

Date picker library, prelinked at 0x488e0000, hidden visibility.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -fno-strict-overflow`. Every moc and mgen unit is equal with these flags.
- Other flags on the same generated units (`./run datepicker2 flagtest`), functions still equal of 290: -Os 10, -O1 0, -O3 35, -fomit-frame-pointer 0, -fno-exceptions 245, without QT_NO_DEBUG 279, not PIC 146, -fno-strict-overflow 290, -fno-strict-aliasing 121, -fstack-protector 290. Flags that change nothing here cannot be told apart by these units.
- No DcpAppletIf in this library.
- SONAME: `libdatepicker2.so.0`
- XDEFS: `'-DM_LIBRARY_NAME="libdatepicker2"'` (string in the registration of the styles)

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| ampmbutton | 488f5508 | 2856 | 27 | 1 | 27 | source written |
| ampmbuttonview | 488f6030 | 904 | 14 | 1 | 14 | source written |
| datepicker | 488f63b8 | 46800 | 151 | 1 | 150 | source, not all equal |
| datetimepanel | 48901a88 | 4016 | 37 | 1 | 37 | source written |
| datetimepanelview | 48902a38 | 3364 | 18 | 1 | 18 | source written |
| scrollcanvas | 4890375c | 9188 | 52 |  | 51 | source, not all equal |
| timeformat | 48905b40 | 60 | 2 |  | 2 | source written |

7 units with 67188 bytes; left: 0 units with 0 bytes. Generated units: 14, all functions equal in 14.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- All member names, parameter names and enumerators are guesses, except the functions, signals, properties and style attributes
  that are in the symbol table or the moc data. The names of DatePickerPrivate, MonthGrid*, MonthListModel, ItemCreator and
  DefaultLocale methods come from what they do.
- DatePickerHighlighter is an interface that only the application knows; its two methods are named after their use.
- ScrollCanvas::unknownSlot77 is an inline virtual function that returns QSizeF(0, 0); name and parameters are not known.
- include/ has copies of two SDK headers with functions that the SDK versions lack (MCalendar::getDayOfWeekType,
  MPannableWidget::setAcceptGesturesFromAnyDirection). The names come from the imports, the enum values are guesses.
- Unit borders were corrected in data/unitfix.json; the unit name timeformat is a guess.
- Data role 5 (Qt::WhatsThisRole) of the month list holds the QDate of the month.
- Classes with their vtable in .dynsym are declared with Q_DECL_EXPORT; the real macro name is not known.
- Two setters have odd names in the exports and so in the style macros: setOtherMonthImageImage and
  setOtherMonthHighlightImageHighlightImage. weekendDayHighlightImage has its setter in lower case.

## Bugs of the original that are kept

- The DateTimePanel constructors without a time leave the private pointer unset, the destructor deletes it.
- DateTimePanelView calls MWidgetView() without the controller.
- ScrollCanvasPrivate::centerIndex reads widgets.at(i + 1) without a check of the index.
- `if (!cache.insert(k, p)) delete p;` deletes twice when the insert fails, QCache has already deleted it.
- pointToCell and centerPointForCell use the result of dynamic_cast before they test it.
- updateGridSize reads the preferred size of the first widget and does not use it.
- The month list starts one month after the earliest day, so the first year has one row less.
- DatePickerHighlighter is deleted without a virtual destructor.

## State

Source complete, library linked. NONMATCHING: ScrollCanvas::updatePosition2, one float compare has its operands
swapped; bisim says equal. All other functions are equal. .rodata has the same size and strings.
Open: two functions of datepicker (setFirstDayOfWeek, scrollingStarted) and two of scrollcanvas (updatePosition,
updatePosition2) are at another place in .text than in the original; moving them in the source does not change it.
The typeinfo of MonthGridWidget is at another place in .data.rel.ro. It has never been run.
