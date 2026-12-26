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
| nfcadapter | 1bb44 | 21396 | 46 | 1 | 46 | source written |
| nfcsettingsview | 20ed8 | 3068 | 22 |  | 22 | source written |
| nfcpairingdialog | 21ad4 | 1272 | 9 |  | 9 | source written |
| ndefmessagehandler | 21fcc | 6248 | 19 |  | 19 | source written |
| nfcagent | 23834 | 8376 | 36 |  | 36 | source written |
| nfcfilesenddialog | 258ec | 928 | 9 |  | 9 | source written |
| nfcsharingselectiondialog | 25c8c | 1152 | 9 |  | 9 | source written |
| nfcsharingpermissiondialog | 2610c | 6636 | 19 |  | 19 | source written |
| nfcoverlay | 27af8 | 4600 | 26 |  | 26 | source written |
| nfcbluetoothhandoverinfo | 28cf0 | 4536 | 25 |  | 25 | source written |
| nfcfilereceivesheet | 29ea8 | 6896 | 21 |  | 21 | source written |
| nfcenabledialog | 2b998 | 696 | 4 |  | 4 | source written |
| nfctagreadpermissiondialog | 2bc50 | 18236 | 40 |  | 40 | source written |
| nfctagnotsupporteddialog | 3038c | 1040 | 2 |  | 2 | source written |
| nfcfilesendpendingdialog | 3079c | 952 | 9 |  | 9 | source written |
| nfcapplicationselectiondialog | 30b54 | 8364 | 23 |  | 23 | source written |
| applicationtracker | 32c00 | 5876 | 9 |  | 9 | source written |
| ndefgenerator | 342f4 | 14816 | 32 |  | 32 | source written |

18 units with 115088 bytes; left: 0 units with 0 bytes. Generated units: 21, all functions equal in 21.
<!-- /UNITS -->

## Results

- All 468 functions equal in the linked library (relcmp), 128592 of 128592 bytes.
- `.rodata`, `.data`, `.data.rel.ro` and `.init_array` are identical. `.text` is 24 bytes longer: start-up code of the C library, not ours.
- symorder: nfcagent has its destructor copies, and nfcbluetoothhandoverinfo deviceAddress(), in another order.
- mocdata: 24 classes equal; mocdiff: 0 of 63 methods differ; strdiff: 377 strings, 0 missing, 0 extra.
- moccheck reports NfcAgent and NfcTagNotSupportedDialog, because it does not read enum values that moc writes as names.
- vtcheck: the 3 different slots are MCellCreator of libmeegotouch, base classes only.
- layoutcheck: "NDEFGenerator::d_ptr" 0x4 is the one of NDEFGenerator::Record; type, key and message of nfcagent_p are members of the
  request struct, not of NfcAgentPrivate.
- Linking needs libndefhelper.so: package libndefhelper_0.24.1+0m8_armhf, unpacked in ~/MeeGo/settings-targets/pkg.

## Guesses and facts to keep in mind

- The names of the members of private classes, of the RequestType values and of NfcAgentPrivate are guesses; offsets and types are from
  the code. NfcSharingSelectionDialog's selection values ImageSelection and ContactSelection are guesses too.
- include/thumbnailer.h and include/urindefrecord.h are written from the symbols and calls; the real headers were not found.
- NfcTagReadPermissionDialogPrivate has an unused QStringList at 0xc.
- NdefMessageHandlerPrivate::connection() is a guess: an inline function with `"system" == busType` gives equal code in both callers.
- The order of the functions in the sources comes from tools/permorder.py.

## Nokia bugs and oddities that are kept

- NfcAdapter::cancelHandoverRequest ignores the reply. NotifyTouch logs the failure before it looks for the two known errors.
- The fail dialog also comes when the status timer ends and the adapter is off although power on was requested.
- NdefMessageHandler::operator== ignores applicationId.
- NDEFGenerator::Record::operator== is true whenever the URIs are equal, so two MIME records are always equal: data() then sets
  the "first" and "last" flags on every one of them.
- NfcApplicationSelectionDialog::done takes selectedRows().first() without a test for an empty selection.
- NfcFileReceiveSheet::setProgress adds to a null QTime and warns "Invalid time".
- NfcTagReadPermissionDialog::createContent(QString) fills an unused, empty text.
- NfcSharingPermissionDialog shows no image for a contact without avatar.
- Texts: "Unble", "Unable cast to".

## Open points

- Compiled, linked and compared only. The library was never loaded.
