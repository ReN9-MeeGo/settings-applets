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
| locationsettingswidget | c1cc | 16304 | 19 | 1 | 19 | source written |
| locationsettingslistitem | 1017c | 2120 | 17 |  | 17 | source written |
| locationsettingsbrief | 109c4 | 2680 | 3 |  | 3 | source written |
| locationsettingsapplet | 1143c | 8224 | 26 | 1 | 26 | source written |
| settingsinterface | 1345c | 9044 | 15 | 1 | 15 | source written |
| satellitepositioningcontainer | 157b0 | 28412 | 36 | 1 | 36 | source written |
| networkpositioningcontainer | 1c6ac | 17068 | 19 | 1 | 19 | source written |
| networkconnectivitycontainer | 20958 | 15996 | 19 | 1 | 19 | source written |

8 units with 99848 bytes; left: 0 units with 0 bytes. Generated units: 8, all functions equal in 8.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- All classes and functions are exported, so their names and argument types are real. Guessed: every private member, the enum value
  PageMain of LocationSettingsWidget::PageType, parameter names outside the moc tables.
- Members with "never set", "never shown" or "stays empty" are in the original too; the names m_unused* say only that nothing uses them.
- `data/unitfix.json` places the units.
- testInternalGPSDisabled is an exported bool that no function reads; its unit is a guess.
- The order of the functions and of the includes decides which `QDebug << "text"` gcc inlines and the order of the constructor and
  destructor clones: gcc stops inlining at 30 % growth, and the functions at the end of its queue keep the calls. A change in one
  function of satellitepositioningcontainer can make others differ. The includes and the order in the sources are found by search.

## Bugs of the original, kept

- NetworkPositioningContainer::buildPortraitLayout() sets the orientation of the landscape policy.
- SatellitePositioningContainer::init() prints "Cannot connect to the D-Bus system bus." always: the braces are missing.
- SatellitePositioningContainer::onLocationSettingsButtonActivated() calls exit(1) when it does not know the sender.
- LocationSettingsWidget::initWidget() creates a separator and never adds it to the layout; several labels and spacers of the
  containers are never shown.
- The brief of the list item is always empty. Typos in the messages: "Clic ked", "Reponse", "case 23".

## Open points

- satellitepositioningcontainer: all functions are equal, but they are not in the original order, so its strings in .rodata are not
  either (`./run location symorder`, same strings, same size). Orders that give the right calls are rare.
  The original source probably began with the constructor and the destructor, then onPairNewDeviceDone() and the others in reverse
  address order; with that order ours has other inlined `<<` in four functions.
- Only compiled and compared, never run.
