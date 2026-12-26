# nfc

Page "NFC".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run nfc flagtest`), functions still equal of 9: -Os 2, -O1 0, -O3 1, -fomit-frame-pointer 0, -fno-exceptions 9, without QT_NO_DEBUG 6, not PIC 3, -fvisibility=hidden 6, -fvisibility-inlines-hidden 9, -fno-strict-overflow 9, -fno-strict-aliasing 6, -fstack-protector 9.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| nfcapplet | 5014 | 1620 | 31 |  | 31 | source written |
| nfcwidget | 5668 | 840 | 11 |  | 11 | source written |
| nfcbrief | 59b0 | 296 | 5 |  | 5 | source written |

3 units with 2756 bytes; left: 0 units with 0 bytes. Generated units: 3, all functions equal in 3.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Draft headers: return types marked `// ?`, members and enum values without a moc entry are not known yet.
- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Complete: every function equal, .rodata identical, linked. The start-up code differs: the original has the
  crt objects of the PR1.3 glibc, ours those of the SDK (.text is 28 bytes longer).
- Members of NfcApplet and all variable names are guesses. mainPage() could also return NfcWidget *.
