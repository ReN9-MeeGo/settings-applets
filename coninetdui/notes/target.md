# coninetdui

Access point and connection classes, used by the internet applet, conwlandui and the dialogs.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run coninetdui flagtest`), functions still equal of 139: -Os 33, -O1 0, -O3 2, -fomit-frame-pointer 0, -fno-exceptions 139, without QT_NO_DEBUG 106, not PIC 20, -fvisibility=hidden 69, -fvisibility-inlines-hidden 139, -fno-strict-overflow 139, -fno-strict-aliasing 106, -fstack-protector 139.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| scanresult | 4e08687c | 3388 | 33 |  |  | draft header |
| connectionmodel | 4e0875b8 | 23572 | 69 | 1 |  | draft header |
| connectionlist | 4e08d1cc | 17596 | 76 |  |  | draft header |
| connectionlistitem | 4e091688 | 3112 | 17 |  |  | draft header |
| selectconnectionsheet | 4e0922b0 | 3740 | 21 |  |  | draft header |
| internetaccesspoint | 4e09314c | 5872 | 41 |  |  | draft header |
| internetaccesspointfactory | 4e09483c | 23516 | 51 | 2 |  | draft header |
| usernamepasswordsheet | 4e09a418 | 4320 | 21 |  |  | draft header |
| internetsettingsview | 4e09b4f8 | 4488 | 27 |  |  | draft header |
| inetsettingsmodel | 4e09c680 | 6432 | 28 |  |  | draft header |
| connectionprocess | 4e09dfa0 | 900 | 11 |  |  | draft header |
| certificatemodel | 4e09e324 | 4808 | 24 |  |  | draft header |
| connectionwatcher | 4e09f5ec | 640 | 9 |  |  | draft header |
| proxyeditorwidget | 4e09f86c | 20688 | 17 |  |  | draft header |
| internetaddresseditorwidget | 4e0a493c | 16800 | 19 | 2 |  | draft header |
| internetaddressvalidator | 4e0a8adc | 2068 | 8 |  |  | draft header |
| connectionuimodel | 4e0a92f0 | 7044 | 17 |  |  | draft header |
| flatconnectionuimodel | 4e0aae74 | 3880 | 15 |  |  | draft header |
| servicedconnectionhandler | 4e0abd9c | 2292 | 8 |  |  | draft header |
| internetstatuswidget | 4e0ac690 | 6108 | 26 |  |  | draft header |
| internetstatisticsreporter | 4e0ade6c | 384 | 7 |  |  | draft header |
| scanresultprovider | 4e0adfec | 656 | 9 |  |  | draft header |
| switchwlanonconfirmation | 4e0ae27c | 952 | 11 |  |  | draft header |
| changetomanualdialog | 4e0ae634 | 680 | 8 |  |  | draft header |
| scanresult_p | 4e0ae8dc | 5096 | 22 | 1 |  | draft header |
| internetaccesspoint_p | 4e0afcc4 | 13752 | 25 |  |  | draft header |
| icdscanresultprovider | 4e0b327c | 9096 | 20 |  |  | draft header |
| settingsscanresultprovider | 4e0b5604 | 2304 | 8 |  |  | draft header |
| internetstatisticsreporter_p | 4e0b5f04 | 3072 | 11 | 1 |  | draft header |
| connectionwatcher_p | 4e0b6b04 | 6560 | 10 |  |  | draft header |
| connectionprocess_p | 4e0b84a4 | 7552 | 23 | 1 |  | draft header |

31 units with 211368 bytes; left: 31 units with 211368 bytes. Generated units: 33, all functions equal in 33.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- InternetAccessPointEditorInterface: the names of its pure virtual functions come from the vtable of libwlaniaptype.so; their return types are guesses.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
