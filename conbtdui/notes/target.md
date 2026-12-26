# conbtdui

Bluetooth classes and widgets, used by the bluetooth applet, connfcdui and the dialogs.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run conbtdui flagtest`), functions still equal of 198: -Os 51, -O1 8, -O3 8, -fomit-frame-pointer 8, -fno-exceptions 198, without QT_NO_DEBUG 147, not PIC 32, -fvisibility=hidden 98, -fvisibility-inlines-hidden 198, -fno-strict-overflow 198, -fno-strict-aliasing 153, -fstack-protector 198.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| bluetoothadapter | 4dff6fd4 | 43852 | 85 | 1 |  | draft header |
| bluetoothdevice | 4e001b20 | 25180 | 58 | 3 |  | draft header |
| bluetoothagent | 4e007d7c | 4928 | 21 |  |  | draft header |
| bluetoothsettingsview | 4e0090bc | 5488 | 24 |  |  | draft header |
| bluetoothmydevicepanel | 4e00a62c | 3392 | 18 |  |  | draft header |
| bluetoothfilereceivedialog | 4e00b36c | 1732 | 9 |  |  | draft header |
| bluetoothpincodesheet | 4e00ba30 | 4996 | 22 | 1 |  | draft header |
| bluetoothpincodeedit | 4e00cdb4 | 1432 | 11 | 1 |  | draft header |
| bluetoothpincodevalidator | 4e00d34c | 904 | 6 |  |  | draft header |
| bluetoothconfirmationsheet | 4e00d6d4 | 1972 | 11 |  |  | draft header |
| bluetoothtrustpanel | 4e00de88 | 2296 | 17 | 1 |  | draft header |
| bluetoothpairingprocess | 4e00e780 | 9832 | 44 | 1 |  | draft header |
| paireddevicesettingsview | 4e010de8 | 8648 | 28 | 1 |  | draft header |
| mydevicesettingsview | 4e012fb0 | 3016 | 18 | 1 |  | draft header |
| bluetoothconnectionmanager | 4e013b78 | 8980 | 25 |  |  | draft header |
| bluetoothdeviceselectionsheet | 4e015e8c | 7680 | 32 | 1 |  | draft header |
| bluetoothdeviceinfoutils | 4e017c8c | 14232 | 14 |  |  | draft header |
| bluetoothobexagent | 4e01b424 | 32724 | 45 |  |  | draft header |
| bluetoothfilesendprocess | 4e0233f8 | 16912 | 38 |  |  | draft header |
| bluetoothtransfertracker | 4e027608 | 21024 | 54 | 1 |  | draft header |
| bluetoothdeviceselector | 4e02c828 | 11700 | 25 |  |  | draft header |
| bluetoothdevicemodel | 4e02f5dc | 17416 | 38 | 2 |  | draft header |
| bluetoothdevicelist | 4e0339e4 | 13724 | 66 | 1 |  | draft header |
| bluetoothdeviceuimodel | 4e036f80 | 8104 | 23 |  |  | draft header |
| bluetoothspamchecker | 4e038f28 | 912 | 7 |  |  | draft header |
| switchbluetoothonconfirmation | 4e0392b8 | 752 | 9 |  |  | draft header |
| unknownfiletypedialog | 4e0395a8 | 1540 | 10 |  |  | draft header |
| bluetoothcodepanel | 4e039bac | 3808 | 7 | 1 |  | draft header |
| bluetoothauthorizationdialog | 4e03aa8c | 648 | 2 |  |  | draft header |

29 units with 277824 bytes; left: 29 units with 277824 bytes. Generated units: 44, all functions equal in 44.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- The names of the RequestType values and the members of BluetoothAgentPrivate are guesses; offsets and types are from the code.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
