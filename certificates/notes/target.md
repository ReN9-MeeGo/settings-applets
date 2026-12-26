# certificates

Page "Certificates".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every generated unit is equal with these flags.
- Other flags on the same generated units (`./run certificates flagtest`), functions still equal of 29: -Os 5, -O1 0, -O3 2, -fomit-frame-pointer 0, -fno-exceptions 26, without QT_NO_DEBUG 21, not PIC 3, -fvisibility=hidden 14, -fvisibility-inlines-hidden 29, -fno-strict-overflow 29, -fno-strict-aliasing 23, -fstack-protector 29.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| certificatesapplet | c0dc | 34696 | 69 | 1 | 68 | source, not all equal |
| certificateslistwidget | 14864 | 6160 | 25 |  | 24 | source, not all equal |
| certificatedetailsdialog | 16074 | 1504 | 14 |  | 14 | source written |
| certificatesettingsdialog | 16654 | 3248 | 13 | 1 | 13 | source written |
| certificatefilelistdialog | 17304 | 4792 | 21 |  | 21 | source written |
| certificateinstalldialog | 185bc | 6316 | 18 | 1 | 18 | source written |

6 units with 56716 bytes; left: 0 units with 0 bytes. Generated units: 6, all functions equal in 6.
<!-- /UNITS -->

## Results

- 187 of 189 functions equal (relcmp and quickreport), 58816 of 60364 bytes. Generated tables, vtables, layouts and strings equal.
- `QList<QModelIndex>::append` (Qt template in certificatesapplet): one `cmp sl, r4` has its operands the other way round.
  `./run certificates bisim certificatesapplet _ZN5QListI11QModelIndexE6appendERKS0_` says equal.
- `CertificatesListWidget::removeCert`: one more `mov r2, #0` in ours.
  `./run certificates bisim certificateslistwidget _ZN22CertificatesListWidget10removeCertE11QModelIndex -s-40=4 -s-56=4 -s-72=4 -s-88=4 -s-104=4 '-x+164)=3'`
  says equal (164 is mapToSource(), which takes three words); with `-m90` it says different.
- `.rodata` has the same size and the same strings. Two groups are in another order: "CertificateItem*" stands before the
  first syslog format in the original, and the strings of certificatePurposes before those of certificateTypes.
- checklib shows two more exports, `__exidx_start` and `__exidx_end`; conwlandui, also built with exceptions, has them too, the
  libraries without exceptions do not. .text is 28 bytes longer besides removeCert; internet, where all code is equal, has that too.

## Guesses and facts to keep in mind

- XFLAGS `-fno-strict-overflow`: `QVector<MAction *>::append` is only equal with it or with `-fwrapv`. No other function tells.
- Unit names come from the class names. The strings name certificatesapplet.cpp and certificateslistwidget.cpp.
- The headers in include/ describe libaegis_certman_ui.so.1 (closed, no headers known). Class sizes come from the `new` calls and
  from the stack objects here, method names from its symbols. Enum names, member names and `m_unknown` parts are guesses.
- Offsets of CertificateItem that are used: 8 X509, 0x20 key id, 0x24 purposes, 0x28 type, 0x2c, 0x30 root, 0x31 has a private
  key, 0x32 installed, 0x34 preference, 0x3c key. `setPurposes()` as an inline function is a guess: the stack slots of the five
  strings only come out right when that code was inlined.
- `titleText` and `briefText`: two static QStrings "Certificates" that nothing uses; names and purpose unknown.
- syslog calls have Nokia's line numbers as literals (LOG_ERROR), because our lines differ.
- Page ids are in certificatepages.h; the names are guesses.

## Nokia bugs and oddities that are kept

- deleteCertificate() creates a QDBusInterface on every call and never deletes it.
- CertificateInstallDialog::openSettingsPage() never deletes its MMessageBox objects.
- constructStylableWidget(InstallPage) returns 0 for a file that cannot be read and leaves the new dialog behind; m_page keeps
  the old value.
- saveSelection(QModelIndexList), popSelection() and constructStylableWidget() read the certificate of every index and do not use it.
- settingsChanged(): `added` and `removed` are not cleared for a certificate that is skipped, so the next one gets them too.
  An error returns from the middle of the list, and the base64 text leaks then.
- deleteCertificate(), changePassword() and viewMenuItems(): only the first checks for an index without a certificate.
- selectShowCertificates() decides with the old type, not the new one, if the page policy is updated.
- keyPreferences has the fixed passwords "autopassword1" and "autopassword2" for keys without a password prompt.
- `CertificateDetailsDialog` has an unused word at 0x2c, `CertificatesListWidget` one at 0x34.

## Open points

- Compiled and compared only. The library was never loaded.
