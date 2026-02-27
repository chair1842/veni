#!/bin/sh
set -ex

echo "=== build.sh: installing projects ==="
. ./headers.sh

for PROJECT in $PROJECTS; do
  (cd $PROJECT && DESTDIR="$SYSROOT" $MAKE install)
done
