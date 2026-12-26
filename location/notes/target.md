# location

Page "Location" (/usr/lib/duicontrolpanel/applets/liblocationsettingsapplet.so). All functions are written.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every generated unit is equal with these flags.
- Other flags on the same generated units (`./run location flagtest`), functions still equal of 37: -Os 9, -O1 2, -O3 3, -fomit-frame-pointer 2, -fno-exceptions 30, without QT_NO_DEBUG 25, not PIC 10, -fvisibility=hidden 20, -fvisibility-inlines-hidden 37, -fno-strict-overflow 37, -fno-strict-aliasing 29, -fstack-protector 37.
- interfaceVersion returns 9: built with the older libduicontrolpanel headers, the ones of the SDK (DCPINC).

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| locationsettingswidget | c1cc | 16304 | 19 | 1 |  | draft header |
| locationsettingslistitem | 1017c | 2120 | 17 |  |  | draft header |
| locationsettingsbrief | 109c4 | 2984 | 5 |  |  | draft header |
| locationsettingsapplet | 1156c | 7920 | 24 | 1 |  | draft header |
| settingsinterface | 1345c | 9044 | 15 | 1 |  | draft header |
| satellitepositioningcontainer | 157b0 | 28412 | 36 | 1 |  | draft header |
| networkpositioningcontainer | 1c6ac | 17068 | 19 | 1 |  | draft header |
| networkconnectivitycontainer | 20958 | 15996 | 19 | 1 |  | draft header |

8 units with 99848 bytes; left: 8 units with 99848 bytes. Generated units: 8, all functions equal in 8.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- All classes and functions are exported, so their names and argument types are real. Guessed: every private member, the enum value
  PageMain of LocationSettingsWidget::PageType, parameter names outside the moc tables.
- Members with "never set", "never shown" or "stays empty" are in the original too; the names m_unused* say only that nothing uses them.
- `data/unitfix.json` places the units.
- testInternalGPSDisabled is an exported bool that no function reads; its unit is a guess.
- The order of the functions and of the includes decides which `QDebug << "text"` gcc inlines and the order of the constructor and
  destructor clones. The includes and the order in the sources are found by search, not known.

## Bugs of the original, kept

- NetworkPositioningContainer::buildPortraitLayout() sets the orientation of the landscape policy.
- SatellitePositioningContainer::init() prints "Cannot connect to the D-Bus system bus." always: the braces are missing.
- SatellitePositioningContainer::onLocationSettingsButtonActivated() calls exit(1) when it does not know the sender.
- LocationSettingsWidget::initWidget() creates a separator and never adds it to the layout; several labels and spacers of the
  containers are never shown.
- The brief of the list item is always empty. Typos in the messages: "Clic ked", "Reponse", "case 23".

## Open points

- Only compiled and compared, never run.
