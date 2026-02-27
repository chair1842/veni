#!/bin/sh
set -ex

echo "=== qemu.sh: start build && launch ==="
. ./iso.sh

echo "=== build finished, launching QEMU ==="
qemu-system-$(./target-triplet-to-arch.sh $HOST) -cdrom veni.iso -serial stdio -d int
