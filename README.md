# Settings applets (MeeGo 1.2 Harmattan PR1.3), matching reconstruction

One repository for the closed plugins of the N9 settings app. Every target has its own directory
and uses the same `tools/`, `target.mk` and Madde gcc 4.4.1.

    make T=<target> target     split the original library into build/target/<unit>.o
    make T=<target>            compile every unit that has a source
    make T=<target> quick      functions equal per unit; V=-v lists what differs, U=<unit> one unit
    make T=<target> report     the same with objdiff
    make T=<target> lib        link the library
    make T=<target> checklib   exports, NEEDED, SONAME, RPATH, imports, strings
    make T=<target> check      all checks (tools/status.py)
    make all-targets           target objects and units of all targets
    make check-all             one summary per target
    ./run <target> <tool> ...  run tools/<tool>.py in the target directory

The originals are not in git. `make originals` copies them from the extracted packages in
`../settings-targets/pkg` and `../telephony-targets` and checks originals.sha256.

Paths of the toolchain, sysroot and libraries are variables at the top of `target.mk`.
There is no `clean` goal: `build/` holds only generated files.

notes/packages.md splits the work that is left.

## License

Our work here is
under the GNU LGPL 2.1, like the open MeeGo Touch projects. See `LICENSE.LGPL`.
Files with their own license notice keep it. This gives no rights to
Nokia's original closed programs.

## Layout

    <target>/config.mk     library name, package, flags, unit borders, shared directories
    <target>/data/         what the tools know: units, function names, classes (JSON)
    <target>/src/          <unit>.cpp and its <unit>.h
    <target>/include/      declarations of closed libraries that only this target needs
    <target>/decomp/       cleaned Ghidra text per unit, for reading only
    <target>/notes/        target.md: evidence, unit table, guesses, open points
    common-cellular/       classes shared by the cellular applets
    include/compat/        headers for all targets

The open applets (../controlpanelapplets-pr13) need `-fno-strict-overflow`. The generated units cannot
show it: they are the same with and without. If a comparison differs in its operands, try it with
`XFLAGS` or with other includes in front.

## Writing a unit

Start with `<target>/notes/target.md`, then for one unit:

1. Read `decomp/<unit>.txt`. For arguments and constants use `./run T disaddr <address|name>`;
   Ghidra loses float arguments, bool arguments and strings behind PIC offsets.
   `./run T metadump` gives signals, slots and vtable slots, `./run T vt <class>` a vtable.
2. Complete the draft header (made by `genheaders`; `--force` rewrites only files with "DRAFT made by",
   so remove that line when you edit one): moc order of signals and slots, member offsets as `// 0x18`
   comments, `// sizeof 0x1c` after the class line. `./run T layoutcheck` checks both.
3. Write `src/<unit>.cpp` with the functions in reverse address order (gcc 4.4 emits them so,
   with exceptions for small functions and the clones of destructors).
4. `make T=<target> quick U=<unit> V=-v`. "missing" next to "ours" usually means that a function
   has no name in the original yet: `./run T pairnames --apply`, `make T=<target> rescan`, repeat.
5. For a function that differs: `./run T cdiff <unit> <name>` (short), `fdiff` (side by side),
   `tv` (tries variants of a piece of source), `ordfit` (order of functions), `lsda` (exception tables).
6. When the unit is done: `./run T semcheck -v <unit>`, `newsizes`, `sizeofcheck`, `vtcheck`,
   `moccheck`, and mocdiff with `./run T metatxt > T/build/meta.txt; ./run T mocdiff build/meta.txt`.

A function that cannot be matched is allowed only with proof. Put `// NONMATCHING: <what differs>`
above it after `./run T bisim <unit> <name>` says `RESULT: equal` (add `-r` if it returns a value,
`-rfN` for floats) and semcheck and the strings agree. bisim runs both versions side by side over
every path, exceptions included; `bisimtest` changes one word at a time to show that it notices.

When a whole target is written, link it and run `./run T relcmp target/LIB build/LIB -v` and
`./run T mocdata target/LIB build/LIB`: they compare every word of the two libraries, data included.
`libmutate` tests relcmp the way bisimtest tests bisim. `symorder` lists units with functions in another
order than the original; relcmp needs the same order for __tcf_N and destructors, and `permorder UNIT`
finds a source order that gives it, usually in a few tries. `.rodata` should be identical too: if only the
strings are in another order, a switch or an if/else has its branches in another order.

Rules: names that are not in the binary (moc, RTTI, exports, strings) are guesses and belong in the
notes. `//%` texts are not in the binary, so leave them out. No originals and no binaries in git.
Change a file of `tools/`, `target.mk` or `common-cellular/` only for a real bug, and run
`make check-all` after it.

## NON_MATCHING

Bug fixes and other changes that do not match Nokia's binary are behind
`#ifdef NON_MATCHING`. It is off by default, and the matching build must stay
without it. The arm64 packages turn it on.
