# connfcdui

NFC classes and dialogs.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run connfcdui flagtest`), functions still equal of 108: -Os 30, -O1 9, -O3 8, -fomit-frame-pointer 8, -fno-exceptions 108, without QT_NO_DEBUG 81, not PIC 28, -fvisibility=hidden 59, -fvisibility-inlines-hidden 108, -fno-strict-overflow 108, -fno-strict-aliasing 84, -fstack-protector 108.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| nfcadapter | 1bb44 | 21396 | 46 | 3 |  | draft header |
| nfcsettingsview | 20ed8 | 3068 | 22 |  |  | draft header |
| nfcpairingdialog | 21ad4 | 1272 | 9 |  |  | draft header |
| ndefmessagehandler | 21fcc | 6248 | 19 |  |  | draft header |
| nfcagent | 23834 | 8376 | 36 |  |  | draft header |
| nfcfilesenddialog | 258ec | 928 | 9 |  |  | draft header |
| nfcsharingselectiondialog | 25c8c | 1152 | 9 |  |  | draft header |
| nfcsharingpermissiondialog | 2610c | 6636 | 19 |  |  | draft header |
| nfcoverlay | 27af8 | 4600 | 26 |  |  | draft header |
| nfcbluetoothhandoverinfo | 28cf0 | 4536 | 25 |  |  | draft header |
| nfcfilereceivesheet | 29ea8 | 6896 | 21 |  |  | draft header |
| nfcenabledialog | 2b998 | 696 | 4 |  |  | draft header |
| nfctagreadpermissiondialog | 2bc50 | 18236 | 40 |  |  | draft header |
| nfctagnotsupporteddialog | 3038c | 1040 | 2 |  |  | draft header |
| nfcfilesendpendingdialog | 3079c | 952 | 9 |  |  | draft header |
| nfcapplicationselectiondialog | 30b54 | 8364 | 23 |  |  | draft header |
| applicationtracker | 32c00 | 5876 | 9 |  |  | draft header |
| ndefgenerator | 342f4 | 14816 | 32 | 2 |  | draft header |

18 units with 115088 bytes; left: 18 units with 115088 bytes. Generated units: 21, all functions equal in 21.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- The names of the RequestType values and the members of NfcAgentPrivate are guesses; offsets and types are from the code.
- NotifyTouch logs the failure before it looks for the two known errors, as the original does.

## Open points

- Scaffold: only the generated units are done. The library has not been linked.
