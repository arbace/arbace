#!/bin/bash
# The reference of arbace.mlir.lit's self-check (queue 631, A2; doc/mlir/LIT.md), made BY HAND with the VM's real lit (LLVM 23.1.7,
# /usr/lib/llvm23/bin/lit, python3): never a check's verdict, never run by a gate step. lit's python sources are the pin's
# (llvm/utils/lit/lit at llvmorg-23.1.5; the installed lit differs in __init__.py's version only).
#
#   test/mlir/lit-ref/run.sh PIN_TREE WORK     PIN_TREE: the pinned llvm-project-23.1.5.src (e.g. .tmp/mlir/src/llvm-project-23.1.5.src)
#   writes test/mlir/lit-ref-filecheck.edn and lit-ref-self.edn (test/mlir/lit-self/): for each of llvm/test/FileCheck's 89 tests lit finds (lit.cfg.py here is the parts of
#   llvm/test/lit.cfg.py that reach that directory, over the tools directory /usr/lib/llvm23/bin), lit's result code and, for each
#   RUN line, its text after lit's substitutions (lit -a's "# RUN: at line N" echo), the two roots normalized to @SRC@ and @OUT@.
set -euo pipefail
pin=$1 work=$2
here=$(cd "$(dirname "$0")" && pwd)
rm -rf "$work"; mkdir -p "$work/src"
cp -r "$pin/llvm/test/FileCheck" "$work/src/FileCheck"
cp "$here/lit.cfg.py" "$work/src/lit.cfg.py"
cp -r "$here/../lit-self" "$work/src/lit-self"
(cd "$work/src" && /usr/lib/llvm23/bin/lit -a --no-progress-bar -o "$work/ref.json" . > "$work/ref.log" 2>&1) || true
w=$(cd "$work" && pwd)
python3 -I "$here/mkref.py" "$work/ref.json" "$w" FileCheck/ "lit's own results on llvm/test/FileCheck at llvmorg-23.1.5" > "$here/../lit-ref-filecheck.edn"
python3 -I "$here/mkref.py" "$work/ref.json" "$w" lit-self/ "lit's own results on test/mlir/lit-self (Arbace's tests of the lit layer)" > "$here/../lit-ref-self.edn"
