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
| bluetoothadapter | 4dff6fd4 | 43852 | 85 |  | 85 | source written |
| bluetoothdevice | 4e001b20 | 25180 | 58 | 1 | 58 | source written |
| bluetoothagent | 4e007d7c | 4928 | 21 |  | 21 | source written |
| bluetoothsettingsview | 4e0090bc | 5488 | 24 |  | 24 | source written |
| bluetoothmydevicepanel | 4e00a62c | 3392 | 18 |  | 18 | source written |
| bluetoothfilereceivedialog | 4e00b36c | 1732 | 9 |  | 9 | source written |
| bluetoothpincodesheet | 4e00ba30 | 4996 | 22 | 1 | 21 | source, not all equal |
| bluetoothpincodeedit | 4e00cdb4 | 1432 | 11 | 1 | 11 | source written |
| bluetoothpincodevalidator | 4e00d34c | 904 | 6 |  | 6 | source written |
| bluetoothconfirmationsheet | 4e00d6d4 | 1972 | 11 |  | 11 | source written |
| bluetoothtrustpanel | 4e00de88 | 2296 | 17 | 1 | 17 | source written |
| bluetoothpairingprocess | 4e00e780 | 9832 | 44 | 1 | 44 | source written |
| paireddevicesettingsview | 4e010de8 | 8648 | 28 | 1 | 28 | source written |
| mydevicesettingsview | 4e012fb0 | 3016 | 18 | 1 | 18 | source written |
| bluetoothconnectionmanager | 4e013b78 | 12300 | 31 | 1 | 31 | source written |
| bluetoothdeviceselectionsheet | 4e016b84 | 4360 | 26 |  | 26 | source written |
| bluetoothdeviceinfoutils | 4e017c8c | 14232 | 14 |  | 14 | source written |
| bluetoothobexagent | 4e01b424 | 32724 | 45 |  | 44 | source, not all equal |
| bluetoothfilesendprocess | 4e0233f8 | 16912 | 38 |  | 36 | source, not all equal |
| bluetoothtransfertracker | 4e027608 | 21024 | 54 | 1 | 53 | source, not all equal |
| bluetoothdeviceselector | 4e02c828 | 11700 | 25 |  | 24 | source, not all equal |
| bluetoothdevicemodel | 4e02f5dc | 17416 | 38 | 1 | 38 | source written |
| bluetoothdevicelist | 4e0339e4 | 13724 | 66 | 1 | 65 | source, not all equal |
| bluetoothdeviceuimodel | 4e036f80 | 8104 | 23 |  | 22 | source, not all equal |
| bluetoothspamchecker | 4e038f28 | 912 | 7 |  | 6 | source, not all equal |
| switchbluetoothonconfirmation | 4e0392b8 | 752 | 9 |  | 9 | source written |
| unknownfiletypedialog | 4e0395a8 | 1540 | 10 |  | 10 | source written |
| bluetoothcodepanel | 4e039bac | 3808 | 7 | 1 | 7 | source written |
| bluetoothauthorizationdialog | 4e03aa8c | 648 | 2 |  | 2 | source written |

29 units with 277824 bytes; left: 0 units with 0 bytes. Generated units: 44, all functions equal in 44.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.
- Class layouts (sizes, offsets, types) are from the code; newsizes, layoutcheck and vtcheck agree. Names of members
  and of private methods without a moc entry are guesses unless a string, an export or a moc table shows them.
- Names from evidence: in BluetoothTransferTrackerPrivate `sizeBytes`, `states`, `uris`, `targetName`, `type` and
  `tuiTransfer` are in the texts of the CALL_TRANSFER_UI macro (it prints its argument), the static members are exports.
- Guessed enum value names: RequestType of BluetoothAgentPrivate and of BluetoothPairingProcessHandler, the columns of
  BluetoothDeviceModel. The enums with Q_ENUMS have their names in moc.
- libconbtui 1.4.6 on the PR1.2 source DVD has `conbtdialogs-dbus.h` (LGPL 2.1): service and interface com.nokia.bt_ui,
  path /com/nokia/bt_ui. The sysroot has the same header. Nothing else of this library is open.
- `data/unitfix.json`: the static init 4e015e8c and the QHash/QSet functions 4e016788-4e016b40 belong to
  bluetoothconnectionmanager; bluetoothdeviceselectionsheet starts at 4e016b84.
- `data/manual_names.json`: T.clone0/1 (bluetoothdevice), T.clone2 (bluetoothadapter), T.clone3 (bluetoothdevicemodel)
  are parts that gcc cut out of functions; they need no source of their own.
- The order of the string literals in .rodata is the order in which gcc expanded the blocks. It showed that
  updateCell and createCell test `!index.isValid() || !index.model()`.
- `LDFLAGS := -Wl,--as-needed`: without it our library also needs libm.
- moccheck reports BluetoothDevice and BluetoothTransferTracker because it cannot evaluate their enum values;
  mocdata compares the linked tables and finds all 46 classes equal. layoutcheck reports bluetoothagent_p because
  of the nested struct Request. vtcheck reports three slots of MCellCreator that are pure virtual on both sides.

## Open points

- Complete: 956 of 965 functions equal (286212 of 300804 bytes), 9 proven with bisim.
- The library links with the same exports, NEEDED, strings and .data.rel.ro. .rodata has the same size but some
  literals are in another order, because a few functions are. Only compiled and compared, never run.
- NONMATCHING, `RESULT: equal` from `./run conbtdui bisim UNIT NAME OPTIONS` (the options give the argument count of
  calls where a register is left over, and functions that return a bool):
  - BluetoothSpamChecker::rejectDevice (116 bytes, ours 112): a store pair and registers. `-xvirtual=1`
  - BluetoothPinCodeSheet::setPinCode (736): three spill slots in another order.
  - BluetoothDeviceUiModel::data (1620): one block elsewhere. `-r`
  - BluetoothDeviceListPrivate::deviceLongTapped (1980, ours 1960): the `!blocked` test is computed as a value in the
    original. `-xqWarning=1 -xvirtual=5 -bQVariant::toBool '-x~QList=1'`
  - BluetoothDeviceSelectorPrivate::processRequest (5572): registers in the service class loop.
    `'-xQList<QString>::append=2' '-xQList<QString>::free=2' -xqWarning=1 -xmutableFindNode=3`
  - BluetoothFileSendProcessPrivate::progress (480, ours 484): block order.
  - BluetoothFileSendProcessPrivate::authorizationRequested (632, ours 636): only an alignment word, because
    progress() before it is a word longer.
  - BluetoothObexAgentPrivate::obexServiceRegistered (2384): order of two cold blocks.
  - BluetoothTransferTrackerPrivate::updateTransferIcon (1072, ours 1076): block order.
- Function order (`./run conbtdui symorder`) still differs in six units (bluetoothadapter, bluetoothdevice,
  bluetoothdeviceselector, bluetoothdeviceuimodel, bluetoothobexagent, bluetoothpairingprocess): mostly the clones of a
  destructor and small functions. updateTransferIcon also comes before the static filePath in ours.
- Seen in the original and kept:
  - BluetoothCodePanel pads the code with leftJustified(6, '0').
  - The default constructor of BluetoothDevicePrivate does not count deviceCount up, the destructor counts it down.
  - BluetoothDevicePrivate::getProperties() uses the interface without a null check.
  - BluetoothSettingsView and BluetoothDeviceSelector ask with Yes and No, but compare the result with CancelButton
    and OkButton. In the selector this means a blocked device is never unblocked.
  - BluetoothConnectionManager::disconnect() emits disconnectionFailed("Not connected") and disconnects anyway.
    Disconnecting audio stops after the first interface.
  - BluetoothDeviceModelPrivate::adapterDisappeared() removes the rows 0..rowCount(), one too many.
  - deviceLongTapped() does not check blockMapper, blockActionTriggered() fetches the adapter twice.
  - BluetoothDeviceSelector: processRequest() stops at the first invalid service class and takes all classes;
    serviceClassesToList() adds "positioning" twice; startSelection() uses the adapter before its null check.
  - BluetoothFileSendProcess::start() uses the destination before its null check.
  - Not initialised: sizeBytes of the transfer tracker, bondingMode, profilesLabel of the paired device view.
  - Never set: mimeType of BluetoothObexAgentPrivate, so its property is empty. discoverableStateInconsistent()
    is never emitted.
  - The destructors of BluetoothDeviceList, BluetoothDeviceSelectionSheet and BluetoothFileSendProcess leave d_ptr.
  - UnknownFileTypeDialog labels its OK button "delete".
