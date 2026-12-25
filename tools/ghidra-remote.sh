#!/bin/sh
# Decompile units on a host that has Ghidra (default buildvm) into build/decomp/; decompfix.py then
# writes the readable copies to decomp/.   ./run TARGET ghidra-remote [unit-regex], e.g. "^(brief|moc_brief)$"
# REMOTE=buildvm  RDIR=sapplets-ghidra/<target>  GHIDRA=tools/ghidra_12.2_PUBLIC (on the remote)
set -e
T=$(basename "$PWD")
REMOTE=${REMOTE:-buildvm}
RDIR=${RDIR:-sapplets-ghidra/$T}
GHIDRA=${GHIDRA:-tools/ghidra_12.2_PUBLIC}
BIN=$(python3 -c "import sys; sys.path.insert(0, '../tools'); import project; print(project.BINARY)")
BASE=$(python3 -c "import sys; sys.path.insert(0, '../tools'); import project; print('%x' % project.IMAGEBASE)")
OUT=build/decomp
mkdir -p $OUT/in
python3 ../tools/ghidranames.py $OUT/in "${1:-.}"
RUN=out-$(date +%Y%m%d-%H%M%S)
ssh $REMOTE "mkdir -p $RDIR/$RUN $RDIR/proj"
ssh $REMOTE "test -f $RDIR/bin.so" || scp -q "$BIN" $REMOTE:$RDIR/bin.so
scp -q $OUT/in/names.txt $OUT/in/ranges.txt ../tools/ghidra/DecompRanges.java $REMOTE:$RDIR/
ssh $REMOTE "cd $RDIR && if [ -d proj/p.rep ]; then A=\"-process bin.so -noanalysis\"; else A=\"-import bin.so -loader ElfLoader -loader-imagebase $BASE\"; fi; \
  ~/$GHIDRA/support/analyzeHeadless \$PWD/proj p \$A -scriptPath \$PWD -postScript DecompRanges.java \$PWD/names.txt \$PWD/ranges.txt \$PWD/$RUN > run.log 2>&1; tail -2 run.log"
scp -q "$REMOTE:$RDIR/$RUN/*.c" $OUT/
python3 ../tools/decompfix.py
echo "$T: $(ls decomp | wc -l) files in decomp/"
