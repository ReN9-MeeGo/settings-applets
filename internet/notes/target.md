# internet

Page "Internet connections".

## Evidence

- Compiler: Madde gcc 4.4.1, `-O2 -fno-omit-frame-pointer -fPIC -fno-exceptions`. Every generated unit is equal with these flags.
- The library does not import __gxx_personality_v0: no exceptions in the whole family.
- Other flags on the same generated units (`./run internet flagtest`), functions still equal of 30: -Os 8, -O1 0, -O3 3, -fomit-frame-pointer 0, -fno-exceptions 30, without QT_NO_DEBUG 21, not PIC 5, -fvisibility=hidden 18, -fvisibility-inlines-hidden 30, -fno-strict-overflow 30, -fno-strict-aliasing 21, -fstack-protector 30.

## Units

<!-- UNITS -->
| unit | start | bytes | functions | unnamed | equal | state |
|---|---|---|---|---|---|---|
| internetapplet | d670 | 6072 | 43 |  | 43 | source written |
| internetbrief | ee28 | 296 | 5 |  | 5 | source written |
| internetwidget | ef50 | 4392 | 19 |  | 19 | source written |
| internetknownnetworkswidget | 10078 | 4608 | 20 |  | 20 | source written |
| interneteditorsheet | 11278 | 4952 | 21 |  | 21 | source written |
| internetadvancedsettingswidget | 125d0 | 2344 | 11 |  | 11 | source written |
| newconnectionsheet | 12ef8 | 1840 | 13 |  | 13 | source written |
| advancedsettingssheet | 13628 | 2712 | 13 |  | 13 | source written |

8 units with 27216 bytes; left: 0 units with 0 bytes. Generated units: 9, all functions equal in 9.
<!-- /UNITS -->

## Guesses and facts to keep in mind

- Unit names come from the class names; `_p` for the headers and units of private classes is a guess.

## Open points

- Complete: every function equal, .rodata, .data and .data.rel.ro identical, linked. The start-up code differs:
  the original has the crt objects of the PR1.3 glibc, ours those of the SDK (.text is 28 bytes longer).
- Only compiled and compared, never run.
- Guesses: all member and variable names, InternetApplet::Page and ValidationResult (0 to 2) of
  InternetAccessPointEditorInterface. Parameter names in the slots come from moc.
- The friend declaration in InternetKnownNetworksWidget is a guess: the applet calls the protected slot
  editorStartedConnecting().
- Headers of coninetdui: only what this applet calls has final types, the d_ptr members are placeholders with the right size.
- Seen in the original: the "cannot save" boxes have Yes and No. AdvancedSettingsSheet accepts OK or Yes,
  InternetEditorSheet and InternetAdvancedSettingsWidget test Cancel or No. InternetEditorSheet::reject() runs from the
  destructor. openCreateNewConnection() does not test newConnectionWindow() for null.
- InternetAdvancedSettingsWidget has no caller in this library.
