# displaylanguage

Page "Language".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run displaylanguage flagtest`), functions still equal of 28: -Os 8, -O1 2, -O3 4, -fomit-frame-pointer 2, -fno-exceptions 28, without QT_NO_DEBUG 21, not PIC 8, -fvisibility=hidden 16, -fvisibility-inlines-hidden 28, -fno-strict-overflow 28, -fno-strict-aliasing 21, -fstack-protector 28. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| systemcontrol | e240 | 3872 | 11 |  | 11 | source written |
| regionconfreader | f160 | 2728 | 7 | 1 | 7 | source written |
| displaylangitem | fc08 | 936 | 11 |  | 11 | source written |
| message | ffb0 | 260 | 3 |  | 3 | source written |
| displaywidget | 100b4 | 22256 | 65 | 1 | 65 | source written |
| displaylangapplet | 157a4 | 1664 | 24 | 1 | 24 | source written |
| displaylangbrief | 15e24 | 540 | 3 |  | 3 | source written |
| dcpdisplaylangconf | 16040 | 22792 | 39 | 1 | 39 | source written |
| languagemodel | 1b948 | 14124 | 30 |  | 30 | source written |

9 units with 69172 bytes; left: 0 units with 0 bytes. Generated units: 7, all functions equal in 7.
<!-- /UNITS -->

## Results

- 221 of 221 functions equal (71272 bytes), relcmp the same, .rodata identical, 7 of 7 moc tables equal, mocdiff without differences, 159 strings with none missing or extra.
- .text is 28 bytes longer: start-up code of the toolchain, as in the other applets.
- Function order equal in all units but displaywidget (functions sit in another place, their code is equal). The order in the source follows the addresses; a search over other orders came down to one function (onItemClicked) in another place, but the shuffled source is not worth it.
- Only compiled and compared, never run.

## Guesses

- Unit name message, its macros DCP_FUNC_START and DCP_FUNC_END and the way they call `_nothing()`.
- All member and local names, the enum ScriptClass with Latin, Cyrillic, Arabic and Other, and the roles DataRole (UserRole + 2) and NameRole (UserRole + 3).
- DcpDisplayLangConfPrivate has a member that nothing uses.
- NEEDED starts with qmsystem2, QtXml, QtGui, QtCore, pthread, timed: the .pro file added them before the MeeGoTouch libraries.

## Forms that matter for equal code

- DisplayWidget::startSpinner has two equal arms, `if (spinner) setLayout else setLayout`. Only this gives the registers of the original; the source of Nokia surely looked different.
- The slot parameter of onItemClicked has no name: the moc string would show it.

## Nokia bugs that are kept

- The message about a missing language file prints the folder and the language without a "/".
- The branch "couldnt find a suitable region" can never run.
- `indexes[0]` and `fields[1]` are read without a check.
- setDisplayLanguage does not look at errors while it writes.

## Open points

- None in the code.
