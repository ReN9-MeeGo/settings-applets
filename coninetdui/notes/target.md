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
| scanresult | 4e08687c | 3388 | 33 |  | 33 | source written |
| connectionmodel | 4e0875b8 | 23572 | 69 |  | 69 | source written |
| connectionlist | 4e08d1cc | 17596 | 76 |  | 74 | source, not all equal |
| connectionlistitem | 4e091688 | 3112 | 17 |  | 17 | source written |
| selectconnectionsheet | 4e0922b0 | 3740 | 21 |  | 21 | source written |
| internetaccesspoint | 4e09314c | 5872 | 41 |  | 41 | source written |
| internetaccesspointfactory | 4e09483c | 23516 | 51 | 1 | 50 | source, not all equal |
| usernamepasswordsheet | 4e09a418 | 4320 | 21 |  | 21 | source written |
| internetsettingsview | 4e09b4f8 | 4488 | 27 |  | 27 | source written |
| inetsettingsmodel | 4e09c680 | 6432 | 28 |  | 28 | source written |
| connectionprocess | 4e09dfa0 | 900 | 11 |  | 11 | source written |
| certificatemodel | 4e09e324 | 4808 | 24 |  | 24 | source written |
| connectionwatcher | 4e09f5ec | 640 | 9 |  | 9 | source written |
| proxyeditorwidget | 4e09f86c | 20688 | 17 |  | 17 | source written |
| internetaddresseditorwidget | 4e0a493c | 16800 | 19 | 1 | 19 | source written |
| internetaddressvalidator | 4e0a8adc | 2068 | 8 |  | 7 | skeleton |
| connectionuimodel | 4e0a92f0 | 7044 | 17 |  | 17 | source written |
| flatconnectionuimodel | 4e0aae74 | 3880 | 15 |  | 15 | source written |
| servicedconnectionhandler | 4e0abd9c | 2292 | 8 |  | 8 | source written |
| internetstatuswidget | 4e0ac690 | 6108 | 26 |  | 26 | source written |
| internetstatisticsreporter | 4e0ade6c | 384 | 7 |  | 7 | source written |
| scanresultprovider | 4e0adfec | 656 | 9 |  | 9 | source written |
| switchwlanonconfirmation | 4e0ae27c | 952 | 11 |  | 11 | source written |
| changetomanualdialog | 4e0ae634 | 680 | 8 |  | 8 | source written |
| scanresult_p | 4e0ae8dc | 5096 | 22 | 1 | 22 | source written |
| internetaccesspoint_p | 4e0afcc4 | 13752 | 25 |  | 25 | source written |
| icdscanresultprovider | 4e0b327c | 9096 | 20 |  | 20 | source written |
| settingsscanresultprovider | 4e0b5604 | 2304 | 8 |  | 8 | source written |
| internetstatisticsreporter_p | 4e0b5f04 | 2508 | 10 |  | 10 | source written |
| connectionwatcher_p | 4e0b68d0 | 7124 | 11 |  | 10 | source, not all equal |
| connectionprocess_p | 4e0b84a4 | 6776 | 22 |  | 22 | source written |
| connectionproperties | 4e0b9f1c | 776 | 1 | 1 | 1 | source written |

32 units with 211368 bytes; left: 1 units with 2068 bytes. Generated units: 33, all functions equal in 33.
<!-- /UNITS -->

## Results

- The unit table calls internetaddressvalidator a skeleton only because its largest function differs; the source is complete.
- 827 of 831 functions equal in the linked library (relcmp), 217836 of 224892 bytes. quickreport says 826: at object level
  `InternetAccessPointFactory::create(ScanResult)` only has two GOT words without a name.
- mocdata: 35 classes equal. moccheck reports ConnectionModel, ConnectionUiModel and InetSettingsModel, because it does not read enum
  values that moc writes as names. vtcheck: the 3 different slots are MCellCreator of libmeegotouch, base classes only.
- `.rodata` has the same size and the same strings; the order of some strings and functions differs (`./run coninetdui symorder`).

## Functions that differ

Proven with bisim (`RESULT: equal`), marked NONMATCHING:

- `ConnectionWatcherPrivate::signalReceived`: r4 and r5 are swapped, 6 words.
  `./run coninetdui bisim connectionwatcher_p _ZN6ConnUi24ConnectionWatcherPrivate14signalReceivedERK7QStringS3_RK5QListI8QVariantE`
- `ConnectionListCellCreator::createCell`: other block order and registers, 28 bytes shorter: gcc duplicated the start of the branch for the
  list's own selection model in the original.
  `./run coninetdui bisim connectionlist _ZNK6ConnUi25ConnectionListCellCreator10createCellERK11QModelIndexR15MWidgetRecycler -r '-xdetach_helper()=1' '-x~QList()=1' '-x~QString()=1' '-xQString::append(char const*)=2' '-xScanResult(=2' '-x+48),=3'`

Open, bisim does not prove them:

- `ConnectionListPrivate::connectionLongTapped`: the original tests `!automatic` as `eor r0, r3, #1; tst r0, #255`, ours as `cmp r3, #0`. All
  other blocks are equal. bisim does not know that toBool() only returns 0 or 1. A `manual = !automatic` variable gives the
  eor, but then the second test uses it too. More than 150 forms were tried.
- `InternetAddressValidator::validate`: 143 words. All basic blocks are equal apart from registers and block order (the last
  `return Intermediate` comes before the second foreach in the original). bisim loses the relation of the two sides in the last loop.

## Guesses and facts to keep in mind

- InternetAccessPointEditorInterface: the names of its pure virtual functions come from the vtable of libwlaniaptype.so; their
  return types are guesses. The vtable method names of other plugin interfaces come from the symbols of the plugins as well.
- Names of private classes' members, of ConnectionModelPrivate::Mode, of the static members factoryCount and sharedPrivate, unit
  names (`_p` for private classes) and the unit connectionproperties with class ConnectionProperties are guesses. Some of its
  string constants may have been macros.
- InternetAccessPointFactory::restoreBackup: one loop over the keys is a guess, it gives equal code.
- ConnectionListPrivate::connectConnectionTriggered calls OfflineMode::currentStatus() and drops the result; the comparison
  that gcc removed is a guess.
- Functions stand in address order reversed: gcc 4.4 writes them last to first. scanresult still has another order, and
  internetaccesspoint_p keeps its order because operator== is no longer equal with the original one.

## Nokia bugs and oddities that are kept

- ChangeToManualDialog has Yes and No buttons, but the result is compared with M::OkButton: "Yes" never switches to manual.
- InternetSettingsViewPrivate::offlineQueryfinished tests M::CancelButton in a Yes/No dialog: "No" enables WLAN.
- InetSettingsModel::setAllowBackgroundConnections calls valueChanged() directly, the roaming signal is not emitted.
- InternetAccessPointPrivate: copies share the settings id with ownSettings = true.
- InternetStatisticsReporterPrivate::signalReceived accepts 1 or 10 arguments and reads 6 to 9.
- ~ConnectionWatcher only clears q_ptr of the private object; stateSignal does not test q_ptr, serviceOwnerChanged does.
- CertificateModelPrivate::loadCertificates goes on after a failed open.
- InternetAccessPointFactory::launchEditor starts com.nokia.DuiControlPanel only when it is already registered; the
  QDBusServiceWatcher gets no parent.
- createBackup and restoreBackup set removed keys to an invalid QVariant.
- ConnectionModel: "active connection" is only true while connectionPending is set.
- ConnectionList: deleting a signal mapper leaves existing menu actions; the destructor does not delete the private object
  (its parent is the list). drillDown is not reset when the layout is made again.
- ConnectionUiModel uses "qtn_conn_no_known_exists" for both empty groups.
- InternetAddressEditorWidget fills empty addresses with "0.0.0.0"; netmask and gateway are only checked as addresses;
  the cast of dnsSwitch is not checked, the one of addressSwitch is.
- ProxyEditorWidget uses qobject_cast<SimpleFrame *>()->content() unchecked.
- UsernamePasswordSheet has the password below the checkbox in portrait.
- InternetStatusWidgetPrivate and UsernamePasswordSheetPrivate leave members uninitialised; ConnectionListItemPrivate has an
  unused member at 8.
- Texts: "intialize", "provide image bearer image name", "MTextEditor!"; dataSecurityImageName warns as "dataImageName()".

## Open points

- Compiled and compared only. The library was never loaded.

Checked after the merge:

- connectionLongTapped: `bisim connectionlist _ZN6ConnUi21ConnectionListPrivate20connectionLongTappedERK11QModelIndexRK7QPointF
  -btoBool` says equal (-b: toBool() returns 0 or 1).
- InternetAddressValidator::validate: bisim cannot decide it. Run under qemu-arm with 93498 inputs, with and without
  domain names, the original and our library gave the same state, text and cursor position every time.
