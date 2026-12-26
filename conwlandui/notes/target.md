# conwlandui

WLAN security sheets and widgets, used by the WLAN dialogs and the access point plugin.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run conwlandui flagtest`), functions still equal of 105: -Os 31, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 105, without QT_NO_DEBUG 73, not PIC 25, -fvisibility=hidden 62, -fvisibility-inlines-hidden 105, -fno-strict-overflow 105, -fno-strict-aliasing 74, -fstack-protector 105.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| easywlandialog | 2067c | 2508 | 14 |  |  | draft header |
| easywlansheet | 21048 | 2204 | 14 |  |  | draft header |
| wepkeytextedit | 218e4 | 1492 | 12 | 1 |  | draft header |
| wepkeysheet | 21eb8 | 3880 | 19 |  |  | draft header |
| wepkeyvalidator | 22de0 | 1240 | 7 | 1 |  | draft header |
| wpapsktextedit | 232b8 | 1124 | 11 | 1 |  | draft header |
| wpapskvalidator | 2371c | 1424 | 7 | 1 |  | draft header |
| wpapsksheet | 23cac | 3280 | 17 |  |  | draft header |
| wpaeapsheet | 2497c | 22184 | 27 |  |  | draft header |
| wapisheet | 2a024 | 7820 | 18 |  |  | draft header |
| wapicertificatemodel | 2beb0 | 10268 | 30 | 3 |  | draft header |
| wlanwpaeap | 2e6cc | 20976 | 26 | 1 |  | draft header |
| wlanconnectionsettingwidget | 338bc | 17836 | 19 | 1 |  | draft header |
| wlansecuritywidget | 37e68 | 37616 | 39 |  |  | draft header |
| mschappasswordchangesheet | 41158 | 5656 | 24 | 1 |  | draft header |
| otherconnectionsheet | 42770 | 2196 | 17 |  |  | draft header |
| ssidtextedit | 43004 | 1100 | 11 | 1 |  | draft header |
| ssidvalidator | 43450 | 1240 | 7 | 1 |  | draft header |
| otheradvancedsettingswidget | 43928 | 6024 | 12 | 1 |  | draft header |
| wlansecurity | 450b0 | 620 | 4 |  |  | draft header |
| wepkeyseditwidget | 4531c | 10136 | 11 | 1 |  | draft header |
| eapeditwidget | 47ab4 | 3056 | 11 |  |  | draft header |
| pskpropertymapper | 486a4 | 1104 | 8 |  |  | draft header |
| valuekeymapperif | 48af4 | 1056 | 3 |  |  | draft header |
| wapipresharedkeytextedit | 48f14 | 796 | 13 |  |  | draft header |
| wapipskpropertymapper | 49230 | 1156 | 9 | 1 |  | draft header |
| wapipskvalidator | 496b4 | 1460 | 7 | 1 |  | draft header |
| eapgtcresponsesheet | 49c68 | 3440 | 20 |  |  | draft header |
| wifiprotectedsetupsheet | 4a9d8 | 3724 | 19 |  |  | draft header |
| wpsmethodselectionsheet | 4b864 | 4388 | 19 |  |  | draft header |
| wifiprotectedsetupprocess | 4c988 | 12740 | 30 | 1 |  | draft header |
| ssidscanningprocess | 4fb4c | 4464 | 14 |  |  | draft header |

32 units with 198208 bytes; left: 32 units with 198208 bytes. Generated units: 31, all functions equal in 31.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
