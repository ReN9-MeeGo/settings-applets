# conndui

Base library of the connection UI: sheets, notifications, D-Bus helper, radio and offline state.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions -fvisibility=hidden -fvisibility-inlines-hidden`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run conndui flagtest`), functions still equal of 101: -Os 29, -O1 4, -O3 6, -fomit-frame-pointer 4, -fno-exceptions 101, without QT_NO_DEBUG 73, not PIC 27, -fvisibility=hidden 101, -fvisibility-inlines-hidden 101, -fno-strict-overflow 101, -fno-strict-aliasing 75, -fstack-protector 101.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| connectivitydialogrequest | 4e1a1848 | 2864 | 16 |  | 16 | source written |
| simpleframe | 4e1a2378 | 2572 | 17 |  | 17 | source written |
| simpleinformationbanner | 4e1a2d84 | 1196 | 14 | 1 | 14 | source written |
| simplenotification | 4e1a3230 | 7984 | 26 |  | 26 | source written |
| buttongroupcontainer | 4e1a5160 | 5256 | 20 |  | 20 | source written |
| propertyeditormanager | 4e1a65e8 | 22680 | 47 |  | 46 | source, not all equal |
| simplecheckboxlabel | 4e1abe80 | 3144 | 12 |  | 12 | source written |
| connectivitysettings | 4e1acac8 | 11368 | 21 |  | 20 | source, not all equal |
| offlinemode | 4e1af730 | 3544 | 20 |  | 20 | source written |
| radiostate | 4e1b0508 | 10332 | 27 |  | 27 | source written |
| dbusdispatcher | 4e1b2d64 | 13552 | 35 |  | 35 | source written |
| headerpanel | 4e1b6254 | 1696 | 15 |  | 15 | source written |
| connectivityuiutils | 4e1b68f4 | 1444 | 8 |  | 8 | source written |
| drilldownitem | 4e1b6e98 | 2316 | 16 |  | 16 | source written |
| contactexporter | 4e1b77a4 | 8004 | 10 | 1 | 10 | source written |
| dialoghelperwidget | 4e1b96e8 | 2576 | 13 |  | 12 | source, not all equal |
| mimetyperesolver | 4e1ba0f8 | 7804 | 11 | 1 | 11 | source written |
| simplesheet | 4e1bbf74 | 3964 | 37 |  | 37 | source written |
| simpleinputhandler | 4e1bcef0 | 7440 | 22 |  | 21 | source, not all equal |
| keytextedit | 4e1bec00 | 760 | 10 |  | 10 | source written |
| dividerheader | 4e1beef8 | 1308 | 6 |  | 6 | source written |
| prefixtextedit | 4e1bf414 | 2448 | 16 |  | 16 | source written |

22 units with 124252 bytes; left: 0 units with 0 bytes. Generated units: 25, all functions equal in 25.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- The public headers are not in git: the SDK sysroot has them for 0.120.1 (PR1.2) and SDKHDRS points there. They are "all rights reserved", only dbusdispatcher.h is LGPL 2.1.
- PR1.3 adds DividerHeader, PrefixTextEdit, setInfoText and setShowProgressIndicator of SimpleCheckBoxLabel, unlockScreen and unblankDisplay of ConnectivityUIUtils and widgetForProperty of PropertyEditorManager. Nothing was removed.
- simplesheet.h is ours: setAcceptEnabled is a slot in PR1.3 and there is content().
- dbusdispatcher: libconninet 0.45 on the PR1.2 DVD has the same class as LGPL source (../settings-targets/src/libconninet_0.45+dbg+1+0m6).
- connectivitysettings wraps libconnsettings, also on the DVD (0.29, LGPL).

## Open points

- Complete: 516 of 520 functions equal, 4 proven with bisim. The library links, with the same exports, NEEDED and
  .rodata as the original. Only compiled and compared, never run.
- NONMATCHING, `RESULT: equal` with the options given (argument counts of functions that take fewer than the
  registers hold; the mangled names are in the sources' symbol tables):
  - ConnectivitySettings::set (2244 bytes, ours 2260): two stack slots swapped, two shared tails split elsewhere.
    `bisim connectivitysettings NAME -r '-x~QList=1' '-x~QStringList=1'`
  - PropertyEditorManagerPrivate::setValue (1816): other registers.
    `bisim propertyeditormanager NAME '-xdetach_helper()=1' '-xQVariant::operator==2'`
  - DialogHelperWidgetPrivate::hasInvertedStyle (604): other block order. `bisim dialoghelperwidget NAME -r`
  - SimpleInputHandlerPrivate::textEditReturnPressed (428): operands of one compare swapped, in both copies.
    `bisim simpleinputhandler NAME`
- Function order: PropertyEditorManager::widgetForProperty comes earlier than in the original. In radiostate and
  contactexporter a few template functions are in another order, so relcmp lists functions that call them with one word.
- moccheck reports RadioState because its enum values are names in the SDK header; mocdata finds the table equal.
- The timer interval, member names and names of private methods without a moc entry are guesses.
- Seen in the original and kept:
  - ConnectivitySettings::set() copies strings from a QByteArray that is already gone.
  - OfflineMode asks with Yes and No, but compares the result with M::OkButton.
  - SimpleInputHandler sorts the text edits by x first, then y.
