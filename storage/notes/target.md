# storage

Page "Storage".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run storage flagtest`), functions still equal of 36: -Os 11, -O1 2, -O3 5, -fomit-frame-pointer 2, -fno-exceptions 35, without QT_NO_DEBUG 26, not PIC 10, -fvisibility=hidden 22, -fvisibility-inlines-hidden 36, -fno-strict-overflow 36, -fno-strict-aliasing 26, -fstack-protector 36. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| mainwidget | e8b4 | 3820 | 14 |  | 14 | source written |
| storagedata | f7a0 | 10172 | 16 |  | 16 | source written |
| storagewidget | 11f5c | 1576 | 12 |  | 12 | source written |
| activestoragewidget | 12584 | 1948 | 11 |  | 11 | source written |
| sumwidget | 12d20 | 3508 | 15 |  | 15 | source written |
| stringie | 13ad4 | 3996 | 8 | 1 | 8 | source written |
| storageapplet | 14a70 | 1880 | 25 |  | 25 | source written |
| appdatapage | 151c8 | 2348 | 9 |  | 9 | source written |
| appdatalist | 15af4 | 2880 | 18 |  | 18 | source written |
| listitem | 16634 | 2316 | 12 |  | 12 | source written |
| appdatalistmodel | 16f40 | 9940 | 26 |  | 26 | source written |
| appdatalistentry | 19614 | 220 | 3 |  | 3 | source written |
| userdatapage | 196f0 | 1336 | 9 |  | 9 | source written |
| charbufutils | 19c28 | 184 | 1 |  | 1 | source written |
| packageinfofetcher | 19ce0 | 5628 | 13 | 1 | 13 | source written |
| storageappletutils | 1b2dc | 2200 | 4 | 1 | 4 | source written |

16 units with 53952 bytes; left: 0 units with 0 bytes. Generated units: 10, all functions equal in 10.
<!-- /UNITS -->

## Results

- 232 of 232 functions equal (56832 bytes), relcmp the same, .rodata identical, 10 of 10 moc tables equal, 105 strings with none missing or extra, function order equal in all units.
- .text is 32 bytes longer: 28 bytes of start-up code of the toolchain (as in the other applets) and 4 bytes of alignment.
- `make layoutcheck` reports the nested classes AppDataList::Entry, Model and PackageInfoFetcher as wrong: it looks them up as AppDataList. The members sit at the right offsets, the equal functions prove it.
- Only compiled and compared, never run.

## Guesses

- Member and local names, and the Private classes. Class, function and object names come from exports, moc, RTTI and strings.
- AppDataList::CellCreator has a RTTI name; its members `size` and `list` are guesses. MCellCreator is `MAbstractCellCreator` in the public headers.
- StorageData::Private::unused (0x10): a quint64 that nothing sets or reads.
- charbufutils can be a class with a static function or a namespace: the names in the binary are the same.

## Forms that matter for equal code

- crawlForDiskUsage: `push_back` in both places (then gcc inlines append twice), a `for` over readdir, and the test for "." and ".." in the same condition as DT_DIR.
- isMounted and getTotalSpaceForUnmountedFs: `if (it == end || ++it == end) continue;`.
- addToModel: the branch with the entry comes first, `used` is declared before `total`.
- Model::Private::pending is a QList<QString>, not a QStringList.

## Nokia bugs that are kept

- crawlForDiskUsage frees the result of `new char[]` with `delete` (names longer than 256 bytes).
- crawlForDiskUsage skips every name that starts with "..", not only "..".
- getStorageUsage ignores errors of statfs and throws a string that nobody catches if the block size is not a multiple of 1024.
- updateUsageInfo divides by `total / 100`, which is 0 for a file system without blocks.
- UserDataPage is a stub with the untranslated text "stuff under MyDocs"; no entry in the applet opens it.

## Open points

- None in the code.
