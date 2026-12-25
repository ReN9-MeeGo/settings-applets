#!/bin/sh
# Copy the originals out of the extracted packages: originals.sh "PACKAGES-DIR..." TARGET...
set -e
P=$1; shift
for t in "$@"; do
  l=$(sed -n 's/^LIB *:= *//p' $t/config.mk); p=$(sed -n 's/^PKG *:= *//p' $t/config.mk)
  mkdir -p $t/target
  for d in $P; do [ -d "$d/$p" ] && f=$(find "$d/$p" -name "$l" -type f) && [ -n "$f" ] && break; done
  cp "$f" $t/target/
done
sha256sum -c originals.sha256
