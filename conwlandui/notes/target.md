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
| easywlandialog | 2067c | 2508 | 14 |  | 14 | source written |
| easywlansheet | 21048 | 2204 | 14 |  | 14 | source written |
| wepkeytextedit | 218e4 | 1492 | 12 | 1 | 12 | source written |
| wepkeysheet | 21eb8 | 3880 | 19 |  | 19 | source written |
| wepkeyvalidator | 22de0 | 1240 | 7 | 1 | 7 | source written |
| wpapsktextedit | 232b8 | 1124 | 11 | 1 | 11 | source written |
| wpapskvalidator | 2371c | 1424 | 7 | 1 | 7 | source written |
| wpapsksheet | 23cac | 3280 | 17 |  | 17 | source written |
| wpaeapsheet | 2497c | 22184 | 27 |  | 27 | source written |
| wapisheet | 2a024 | 7820 | 18 |  | 18 | source written |
| wapicertificatemodel | 2beb0 | 10268 | 30 | 3 | 25 | source, not all equal |
| wlanwpaeap | 2e6cc | 20976 | 26 | 1 | 24 | source, not all equal |
| wlanconnectionsettingwidget | 338bc | 17836 | 19 | 1 | 16 | source, not all equal |
| wlansecuritywidget | 37e68 | 37616 | 39 |  | 38 | source, not all equal |
| mschappasswordchangesheet | 41158 | 5656 | 24 | 1 | 24 | source written |
| otherconnectionsheet | 42770 | 2196 | 17 |  | 17 | source written |
| ssidtextedit | 43004 | 1100 | 11 | 1 | 11 | source written |
| ssidvalidator | 43450 | 1240 | 7 | 1 | 7 | source written |
| otheradvancedsettingswidget | 43928 | 6024 | 12 | 1 | 10 | skeleton |
| wlansecurity | 450b0 | 620 | 4 |  | 4 | source written |
| wepkeyseditwidget | 4531c | 10136 | 11 | 1 | 9 | skeleton |
| eapeditwidget | 47ab4 | 3056 | 11 |  | 11 | source written |
| pskpropertymapper | 486a4 | 2160 | 11 |  | 11 | source written |
| wapipresharedkeytextedit | 48f14 | 1156 | 14 | 1 | 14 | source written |
| wapipskpropertymapper | 49398 | 796 | 8 |  | 8 | source written |
| wapipskvalidator | 496b4 | 1460 | 7 | 1 | 7 | source written |
| eapgtcresponsesheet | 49c68 | 3440 | 20 |  | 20 | source written |
| wifiprotectedsetupsheet | 4a9d8 | 3724 | 19 |  | 18 | source, not all equal |
| wpsmethodselectionsheet | 4b864 | 4388 | 19 |  | 19 | source written |
| wlanproperties | 4c988 | 1280 | 2 | 1 | 2 | source written |
| wifiprotectedsetupprocess | 4ce88 | 11460 | 28 |  | 27 | source, not all equal |
| ssidscanningprocess | 4fb4c | 4464 | 14 |  | 14 | source written |

32 units with 198208 bytes; left: 2 units with 16160 bytes. Generated units: 31, all functions equal in 31.
<!-- /UNITS -->

## Results

- 600 of 604 functions equal in the linked library (relcmp), 203584 of 206960 bytes. All sources are
  complete. The unit table shows less for some units ("skeleton", "not all equal"), because it counts functions that call a helper
  without a name, like a merged QList template, as not equal.
- `.rodata`, `.data`, `.data.rel.ro` and `.init_array` are identical. `.text` is 12 bytes shorter.
- symorder: some units have another function order, see `./run conwlandui symorder`. It does not change `.rodata`.
- mocdata: 39 classes equal; mocdiff: 0 of 56 methods differ; strdiff: 454 strings, 0 missing, 0 extra.
- moccheck reports WapiCertificateModel, WapiSheet and WifiProtectedSetupProcess, because it does not read enum values that moc
  writes as names. mocdata compares them in the libraries.
- checklib shows two more exports, `__exidx_start` and `__exidx_end`. They are local and hidden, the linker makes them.

## Functions that differ

Proven with bisim (`RESULT: equal`), marked NONMATCHING. semcheck
  still reports three: another call order in done and updateAutoConnectVisibility, and call arguments it could not follow on one side
  in updateAutoConnectVisibility and setMethod. Strings are the same.

- `WlanConnectionSettingWidgetPrivate::updateAutoConnectVisibility`: the comparison with WLAN_ADHOC stands in another place, with its
  branch the other way round; same size. More than 80 forms were tried.
  `./run conwlandui bisim wlanconnectionsettingwidget _ZN6ConnUi34WlanConnectionSettingWidgetPrivate27updateAutoConnectVisibilityEv '-xWlanWpaEap::~WlanWpaEap()=1' '-xcreateData=1'`
- `WlanSecurityWidget::networkModeChanged`: securityCombo is loaded before the test of index, one instruction less.
  `./run conwlandui bisim wlansecuritywidget _ZN6ConnUi18WlanSecurityWidget18networkModeChangedEb`
- `WifiProtectedSetupSheet::done`: other block order, one instruction less. About 90 forms were tried.
  `./run conwlandui bisim wifiprotectedsetupsheet _ZN6ConnUi23WifiProtectedSetupSheet4doneEb`
- `WifiProtectedSetupProcess::setMethod`: the original tests i < pin.size() a second time when it reads pin[i]; gcc drops that test
  for ours. With `i != pin.size()` only three branch conditions differ, but then the loop is not proven the same.
  `./run conwlandui bisim wifiprotectedsetupprocess _ZN6ConnUi25WifiProtectedSetupProcess9setMethodENS0_6MethodE '-xQFile::close()=1' '-xrealloc(int)=2' '-xexpand(int)=2'`

## Guesses and facts to keep in mind

- unitfix.json: the scaffold's unit valuekeymapperif does not exist, that code is part of its neighbours; wlanproperties is a unit of its
  own at 4c988.
- ValueKeyMapperIf and the interfaces of InternetAccessPoint and PropertyEditorManager come from the headers of coninetdui and conndui.
- The names of all members of private classes are guesses, offsets and types are from the code. The same goes for WapiSheet::Type,
  WapiCertificateModel::Filter values, WlanSecurity::Security values without a moc entry, and all parameter names that are not in moc data.
- In wlanproperties, the property names other classes use as literals ("wlan_wepdefkey", "autoconnect", "name") stand there as literals
  in the original too; WLANProperties::Xxx is used only where the code loads the static object.
- WlanSecurityWidgetPrivate is a child of the widget and is not deleted by it. listPolicy is active for WPA EAP and WAPI, singlePolicy
  for the modes with one key; filterWidgets() removes all widgets that are not in keptWidgets.
- WlanConnectionSettingWidgetPrivate::wrapWithHelpButton and createFramePanel have no caller in the library.
- WlanSecurityWidgetPrivate::createOpenWidgets() is empty in the original.
- WifiProtectedSetupProcessPrivate has an unused int at 8.
- WlanWpaEapPrivate::readTypes() is weak in the original, so it is inline; its place gives the string order.

## Nokia bugs and oddities that are kept

- WapiPresharedKeyTextEdit::validateKey() always returns true. WapiSheet checks the key only by its length and shows the WPA icon.
- WapiSheet never deletes its WapiPskPropertyMapper.
- The key text edits read known keys from the debug file /usr/share/conn-dui-wlan/wlankeys.txt.
- WapiCertificateModel opens every entry of /home/user/MyDocs/wapi, "." and ".." too, and does not check open().
- WifiProtectedSetupProcess::start() sets the PIN on a local InternetAccessPoint. The PIN is "0000000" plus checksum when /dev/urandom does
  not open. Reading fewer bytes from it is not noticed.
- Two signal strings are not normalized: "secondsRemaining(int )" and "propertyChanged(const QString &)". Qt normalizes them at run time.
- SSIDScanningProcess::signalReceived reads values it does not use.
- OtherAdvancedSettingsWidget calls setViewType() on the Hidden switch before it tests the pointer. WlanSecurityWidget tests securityCombo
  and prints a warning, but uses it afterwards anyway; WlanConnectionSettingWidget connects nameEdit without a test.
- createWapiPskWidgets warns about the "wlan security combo box" when the key type box is missing (copied text).
- WlanSecurityWidgetPrivate::propertyChanged reads widgets[0] as the frame of the WEP key; that is right only while the frame is first.
- WlanWpaEap::isAutoConnectable is false for tunneled method 0. WLANProperties::Passphrase and WepKey1 are both "wlan_wepkey1".
- WpaEapSheetPrivate keeps the GTC and MSCHAPv2 user name and password equal by setting each from the other one's signal.
- WlanConnectionSettingWidget::nameChanged copies the connection name to the SSID only for plain ASCII and at most 32 characters.

## Open points

- Compiled, linked and compared only. The library was never loaded.
