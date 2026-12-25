# datacounterdialog

Library with the call timers and data counters. Used by call, network and counters. Package cellular-adaptation-ui 0.58.0.

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC`. Every moc unit is equal with these flags.
- No DcpAppletIf in this library.
- SONAME: `libdatacounterdialog.so.1`

## Units

<!-- UNITS -->
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Return types marked `// ?` in the draft headers, all member names and types, and all enum values are not known yet.
- Unit names come from the class names; the borders come from the order of the functions and the static data.
- celluid-match has other classes for the same data (dataamount, datacounterif); compare them with dataamountwidget and datacountervalue before writing.
- countercontainer.h includes datacountersettings.h, directly or through storageif.h.

## Open points

- Nothing but the generated units is written. The library has not been linked.
