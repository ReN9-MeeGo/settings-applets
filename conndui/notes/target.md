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
| connectivitydialogrequest | 4e1a1848 | 2864 | 16 | 2 |  | no draft |
| simpleframe | 4e1a2378 | 2572 | 17 | 3 |  | no draft |
| simpleinformationbanner | 4e1a2d84 | 1196 | 14 | 1 |  | no draft |
| simplenotification | 4e1a3230 | 7984 | 26 | 7 |  | no draft |
| buttongroupcontainer | 4e1a5160 | 5256 | 20 | 1 |  | no draft |
| propertyeditormanager | 4e1a65e8 | 22680 | 47 | 19 |  | no draft |
| simplecheckboxlabel | 4e1abe80 | 3144 | 12 |  |  | no draft |
| connectivitysettings | 4e1acac8 | 11368 | 21 | 7 |  | no draft |
| offlinemode | 4e1af730 | 3872 | 23 | 10 |  | no draft |
| radiostate | 4e1b0650 | 10004 | 24 | 12 |  | no draft |
| dbusdispatcher | 4e1b2d64 | 13552 | 35 | 14 |  | no draft |
| headerpanel | 4e1b6254 | 1696 | 15 | 2 |  | no draft |
| connectivityuiutils | 4e1b68f4 | 1444 | 8 |  |  | no draft |
| drilldownitem | 4e1b6e98 | 2316 | 16 | 2 |  | no draft |
| contactexporter | 4e1b77a4 | 8004 | 10 | 4 |  | no draft |
| dialoghelperwidget | 4e1b96e8 | 2576 | 13 | 2 |  | no draft |
| mimetyperesolver | 4e1ba0f8 | 7804 | 11 | 9 |  | no draft |
| simplesheet | 4e1bbf74 | 3964 | 37 | 6 |  | draft header |
| simpleinputhandler | 4e1bcef0 | 7440 | 22 | 11 |  | no draft |
| keytextedit | 4e1bec00 | 824 | 12 | 2 |  | no draft |
| dividerheader | 4e1bef38 | 1244 | 4 |  |  | draft header |
| prefixtextedit | 4e1bf414 | 2448 | 16 |  |  | draft header |

22 units with 124252 bytes; left: 22 units with 124252 bytes. Generated units: 25, all functions equal in 25.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- The public headers are not in git: the SDK sysroot has them for 0.120.1 (PR1.2) and SDKHDRS points there. They are "all rights reserved", only dbusdispatcher.h is LGPL 2.1.
- PR1.3 adds DividerHeader, PrefixTextEdit, setInfoText and setShowProgressIndicator of SimpleCheckBoxLabel, unlockScreen and unblankDisplay of ConnectivityUIUtils and widgetForProperty of PropertyEditorManager. Nothing was removed.
- simplesheet.h is ours: setAcceptEnabled is a slot in PR1.3 and there is content().
- dbusdispatcher: libconninet 0.45 on the PR1.2 DVD has the same class as LGPL source (../settings-targets/src/libconninet_0.45+dbg+1+0m6).
- connectivitysettings wraps libconnsettings, also on the DVD (0.29, LGPL).

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
