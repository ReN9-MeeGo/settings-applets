# storage

Page "Storage".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- Other flags on the same generated units (`./run storage flagtest`), functions still equal of 36: -Os 11, -O1 2, -O3 5, -fomit-frame-pointer 2, -fno-exceptions 35, without QT_NO_DEBUG 26, not PIC 10, -fvisibility=hidden 22, -fvisibility-inlines-hidden 36, -fno-strict-overflow 36, -fno-strict-aliasing 26, -fstack-protector 36. Flags that change nothing here cannot be told apart by these units.
- interfaceVersion returns 10, so the 0.14.7.1 headers of libduicontrolpanel are used.

## Units

<!-- UNITS -->
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- LDFLAGS --as-needed: NEEDED has no libm, pthread or meegotouchsettings, the same gap that --as-needed explains in mynokia. Not proven until the library is linked.
- AppDataList::Model and AppDataList::PackageInfoFetcher are nested classes with their own headers.

## Open points

- Nothing but the generated units is written. The library has not been linked.
