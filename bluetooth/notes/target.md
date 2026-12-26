# bluetooth

Page "Bluetooth".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run bluetooth flagtest`), functions still equal of 18: -Os 5, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 18, without QT_NO_DEBUG 12, not PIC 5, -fvisibility=hidden 12, -fvisibility-inlines-hidden 18, -fno-strict-overflow 18, -fno-strict-aliasing 12, -fstack-protector 18.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| bluetoothapplet | 9d64 | 2524 | 35 |  | 35 | source written |
| bluetoothwidget | a740 | 1132 | 13 |  | 13 | source written |
| bluetoothbrief | abac | 296 | 5 |  | 5 | source written |
| devicelistwidget | acd4 | 8068 | 25 |  | 25 | source written |
| mydevicesettingssheet | cc58 | 1360 | 12 |  | 12 | source written |
| paireddevicesettingssheet | d1a8 | 1460 | 12 |  | 12 | source written |

6 units with 14840 bytes; left: 0 units with 0 bytes. Generated units: 6, all functions equal in 6.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Complete: every function equal, .rodata, .data and .data.rel.ro identical, linked. The start-up code differs:
  the original has the crt objects of the PR1.3 glibc, ours those of the SDK (.text is 28 bytes longer).
- Only compiled and compared, never run.
- Guesses: all member and variable names, BluetoothApplet::Page, and that the two window getters return SimpleSheet *
  (with MyDeviceSettingsSheet * the code differs). BluetoothApplet has a word at 0x20 that nothing touches.
- Headers of conbtdui: only what this applet calls has final types, the d_ptr members are placeholders with the right size.
- Seen in the original: launchEditor() ignores the address when it opens the sheet and shows the device selected in
  the list; pairedDeviceSettingsWindow() tests the main widget and then uses the device list, which may be null.
  The message box for a blocked device has Yes and No, but the result is compared with M::OkButton, so a device is
  never unblocked there.
