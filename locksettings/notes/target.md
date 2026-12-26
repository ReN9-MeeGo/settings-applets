# locksettings

Page "Device lock" (/usr/lib/duicontrolpanel/applets/liblocksettingsui.so). All functions are written, two are not equal but proven.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fvisibility=hidden -fvisibility-inlines-hidden`. Every generated unit is equal with these flags.
- Other flags on the same generated units (`./run locksettings flagtest`), functions still equal of 8: -Os 1, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 7, without QT_NO_DEBUG 6, not PIC 2, -fvisibility=hidden 8, -fvisibility-inlines-hidden 8, -fno-strict-overflow 8, -fno-strict-aliasing 6, -fstack-protector 8.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| drilldownitem | 7474 | 3088 | 17 |  | 17 | source written |
| settingsapplet | 8084 | 3596 | 30 | 1 | 29 | source, not all equal |
| settingsbrief | 8e90 | 1868 | 10 | 1 | 10 | source written |
| uihelpers | 95dc | 572 | 3 |  | 3 | source written |
| settingswidget | 9818 | 45516 | 79 | 1 | 78 | source, not all equal |

5 units with 54640 bytes; left: 0 units with 0 bytes. Generated units: 2, all functions equal in 2.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- The library has hidden visibility: only 12 exports. Every name that is not in the moc tables, a vtable or an export is a guess:
  the private functions and members of SettingsWidget, SettingsApplet and DrillDownItem, IconType, PopupType and their values.
- Unit uihelpers (createContainer, createHeader, createSeparator) is a guess: three free functions between settingsbrief and
  settingswidget. The first argument of them is never used.
- `data/unitfix.json` places the units, `data/manual_names.json` holds the names (pairnames, setnames).
- include/remoteplugininterface.h: our declaration of the interface of the remote lock plugins. The interface id is in the binary, the
  two functions and their names are guessed from the vtable calls.
- include/shared_settings.h: the keys as strings of the binary. The SDK has devicelock/shared_settings.h (all rights reserved, not
  copied) with three keys less: IsPasswordNumeric, PasswordNumericState, NumericDevicePasswordRequired.
- include/settingsstyles.h: names of the constants are guessed, the order and the values are those of the binary.
- SettingsWidget has styleType() and createStyleContainer() by hand: M_STYLABLE_WIDGET would add a data member and register the style.
- The last instance order of the templates in settingswidget depends on the order of the functions in the source.

## Not equal, but proven

| function | difference | proof |
|---|---|---|
| SettingsApplet::init() | registers, one `mov` less | `./run locksettings bisim settingsapplet _ZN14SettingsApplet4initEv` |
| SettingsWidget::requestChangeSetting() | registers, one `mov` less in QSet::insert | `./run locksettings bisim settingswidget _ZN14SettingsWidget20requestChangeSettingERK7QStringRK12QDBusVariantbb -xregisterType=3` |

Both say `RESULT: equal`; the second needs the bisim change of this branch (facts for values loaded again). A changed word in
requestChangeSetting() is noticed: `bisimtest settingswidget NAME 5 -xregisterType=3`, 56 found, 0 not found. Tried without a gain: other loops, conditions, types of the window id, iterators, includes, compiler flags.

## Bugs of the original, kept

- setPasswordPromptFinished() compares the result with M::OkButton, but the prompt has the buttons Yes and No. "Yes" does nothing.

## Open points

- Only compiled and compared, never run.
