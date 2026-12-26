# Work packages

Three packages of about the same size, with no unit in two packages. Sizes are the bytes of the
units without source (generated units are done). A shared unit is counted once, with its owner.

## Cellular 1

| target | units | bytes | without |
|---|---|---|---|
| call | 17 | 217028 |  |
| timepicker | 2 | 10276 |  |
| datepicker2 | 7 | 67188 |  |
| total | 26 | 294492 | |

## Cellular 2

| target | units | bytes | without |
|---|---|---|---|
| network | 15 | 172796 | settingsitem, drilldownlistitem, styledlistitem, simchecker, networkchecker |
| sim | 5 | 36216 | settingsitem, drilldownlistitem, styledlistitem, simchecker, headerwidget |
| counters | 2 | 4736 |  |
| datacounterdialog | 7 | 72788 | settingsitem, storageif |
| total | 29 | 286536 | |

## Settings

| target | units | bytes | without |
|---|---|---|---|
| datetime | 10 | 92412 |  |
| displaylanguage | 9 | 69172 |  |
| regionformat | 10 | 54588 |  |
| storage | 16 | 53952 |  |
| devmode | 7 | 22288 |  |
| total | 52 | 292412 | |


Order inside a package:

- Cellular 1 writes the shared units first (settingsitem, drilldownlistitem, styledlistitem,
  simchecker, networkchecker): the units of Cellular 2 use their headers.
- Cellular 2 starts with storageif and headerwidget, then sim (small, shows the style of the
  code), network and datacounterdialog; counters is only a frame.
- Settings: devmode and storage first, then regionformat and displaylanguage, datetime last. It
  uses only the public functions of the two picker libraries, which are in their draft headers.

With two writers: call, network and sim to one (426 KB), everything else to the other (447 KB).

A shared unit lives in common-cellular/ and is compiled and compared in every target that has it.
Only its owner changes it. The original code of all shared units is byte for byte the same in the
targets that have them, except for names in drilldownlistitem that the tools give.

# Tier 2

The scaffold of all eleven targets is committed: units, flags, draft headers, generated units, Ghidra
text and notes. Other writers can start from it. First in line, by the author of the scaffold: conndui, nfc, bluetooth,
internet (169064 bytes). What is left after them, three packages without a common unit:

| package | targets | units | bytes |
|---|---|---|---|
| Bluetooth | conbtdui | 29 | 277824 |
| Internet and certificates | coninetdui, certificates | 37 | 268084 |
| WLAN and NFC | conwlandui, connfcdui | 50 | 313296 |
| Location and lock | location, locksettings | 12 | 154488 |

The last row is small and goes to whoever is done first; with it on top of "Internet and certificates" or split
over the packages there are three.

No class of the project is compiled into two of these targets: the only common functions are inline ones of DcpAppletIf
and MCellCreator. The ConnUi classes are shared by linking. Their headers are in one place each, the src/ of the library that has
the class, and XINC in config.mk points there:

    conndui <- all others;  coninetdui <- internet, conwlandui;  conbtdui <- bluetooth, connfcdui, nfc;  connfcdui <- nfc

conndui, nfc, bluetooth and internet are written. For them these draft headers already have final return types and
arguments where the applets call them: connection*, inetsettingsmodel, internet*, proxyeditorwidget and scanresult in
coninetdui; bluetooth*, mydevicesettingsview and paireddevicesettingsview in conbtdui. Their owners can go on from there,
but nfc, bluetooth and internet have to stay equal. include/compat/msheet.h is the MSheet of PR1.3.

Only the owner of a library changes its headers. A class layout that another target needs (sizeof, inline functions) is settled first.

Open sources looked for: Nokia's PR1.2 DVD has libconninet, libconnsettings, aegis-certman, aegis-crypto, bluez, libcontentaction and
libthumbnailer, but nothing of conn-dui-*, devicelock or locationsettings. The SDK sysroot has headers of conndui 0.120.1,
devicelock, aegis_certman, TUIClient and contentaction. A search of GitHub (sailfishos and all repositories) for conndui and conn-dui
found nothing. Software Heritage (names searched: conndui, conn-dui, meegotouchcp, connman-applet, libconninet) has
no copy either. Its Gitorious part and nemomobile-graveyard do have meegotouchcp-connman and meegotouchcp-bluetooth,
but those are Intel's applets for the MeeGo handset release: other code, for connman and plain BlueZ (Apache 2.0).
