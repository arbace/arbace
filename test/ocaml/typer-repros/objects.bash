#!/bin/bash
# test/ocaml/typer-repros/objects.bash [TESTSUITE [ROOT [STDLIB-BUILD]]] (2026-12-23, doc/ocaml/TYPER.md section 35), by hand: OCaml 5.5.0's own
# tests of classes and objects, testsuite/tests/typing-objects and typing-objects-bugs, read from the pinned tarball's extraction (bin/repr-ocaml
# corpus fetch; test/ocaml/corpora.edn's :ocaml-5.5.0) and never kept here: cut into the programs objects.tsv names, each typed by ROOT's typer
# and its verdict compared with the recorded one. NAME: bad_FILE.NNN, FILE's phrase NNN (of an expect test, counted from 000), which ocamlc
# refuses, after the earlier phrases it accepts; ok_FILE, all of those; w_FILE, a whole program. Columns: NAME, ocamlc 5.5.0's verdict (-w -a),
# the typer's
D=$(cd "$(dirname "$0")" && pwd); root=$(cd "$D/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/host.bash"
ARBACE_HOST_EXE=$(arbace_host_exe) || exit 1; export ARBACE_HOST_EXE
S=${1:-$root/.tmp/repr-ocaml/ocaml-5.5.0/testsuite}; ROOT=${2:-$root}; L=${3:-$ROOT/.tmp/oi/stdlib-native-build}; fail=0
[ -d "$S/tests/typing-objects" ] || { echo "typer-objects: no testsuite $S (bin/repr-ocaml corpus fetch)" >&2; exit 1; }
[ -f "$L/stdlib.mli" ] || { echo "typer-objects: no native library $L (bin/oi stdlib)" >&2; exit 1; }
W=$(mktemp -d "${TMPDIR:?}/objects.XXXX") || exit 1; mkdir "$W/p" "$W/out"
for f in "$S"/tests/typing-objects/*.ml; do
  awk -v n=0 -v d="$W/p" -v f="$(basename "$f" .ml)" '
    FNR == NR { split($1, a, "."); if (a[1] == "bad_" f) bad[a[2] + 0] = $1; if ($1 == "ok_" f) all = 1; next }
    /^\[%%expect *\{\|/ { m = "module P" n + 1 " = struct\n" t "\n;;\nend open P" n + 1 "\n"
                         if (n in bad) printf "%s%s", good, m > (d "/" bad[n] ".ml"); else good = good m
                         n++; t = ""; skip = 1 }
    !skip { t = t $0 "\n" }
    skip && /\|\}\]/ { skip = 0 }
    END { if (all) printf "%s", good > (d "/ok_" f ".ml") }' "$D/objects.tsv" "$f"
done
for f in "$S"/tests/typing-objects-bugs/*.ml; do cp "$f" "$W/p/w_$(basename "$f")"; done
cut -f1 "$D/objects.tsv" | sed 's/$/.ml/' > "$W/list"
[ "$(sort "$W/list")" = "$(ls "$W/p" | sort)" ] || { echo "FAIL objects: the programs cut are not objects.tsv's: $(sort "$W/list" | comm -3 - <(ls "$W/p" | sort) | head -3 | tr '\n' ' ')"; fail=1; }
(cd "$W" && ARBACE_PATH=$ROOT "$ARBACE_HOST_EXE" -m arbace.repr.ocaml.typer sigs --root p --list list --out out --stdlib "$L" > log 2>&1) || { echo "FAIL objects: $(tail -1 "$W/log" | cut -c1-160)"; fail=1; }
n=0; right=0
while IFS=$'\t' read -r name theirs ours; do
  n=$((n+1)); [ "$theirs" = "$ours" ] && right=$((right+1))
  if [ -s "$W/out/$name.ml.err" ]; then
    if grep -q 'StackOverflow\|java\.\|^Limit of the typer' "$W/out/$name.ml.err"; then got=crash; else got=no; fi
  elif [ -e "$W/out/$name.ml.sig" ]; then got=ok; else got=none; fi
  [ $got = "$ours" ] || { echo "FAIL objects/$name: ocamlc $theirs, recorded $ours, got $got $(head -2 "$W/out/$name.ml.err" 2>/dev/null | tr '\n' ' ' | cut -c1-160)"; fail=1; }
done < "$D/objects.tsv"
echo "objects: $n programs, the recorded verdict ocamlc's on $right"
rm -rf "${W:?}"; [ $fail = 0 ] && echo PASS; exit $fail
