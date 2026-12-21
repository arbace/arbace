#!/bin/bash
# The asm crops' judges (x86-64, arm64, riscv64) held to queue 871's rules (test/judges/lib.bash): the round trip's
# (test/asm/judge.ae, bin/repr-asm roundtrip) and the object level's (test/asm/object_judge.ae, bin/repr-asm object-check).
# Rule 1 does not apply: check-one compares in one process the source with its forms, print and reread, and objrt.ae's
# verdict gives an empty source :no-code, no pass. Rule 2: the round trip's judge already holds the planned corpora's
# recorded rows (a control below); the object level's took its corpora from the rows it read. Rule 3: a recorded non-pass
# keeps its result and class. JUDGES_BASE=REV: REV's judges.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
rt=$(base_file test/asm/judge.ae) obj=$(base_file test/asm/object_judge.ae)
d=$scratch/asm; mkdir -p "$d/w/musl" "$d/w/synthetic"
echo '[{:id :refused-directive :match [#"^refused: directive"]} {:id :crash :match [#"^crash: "]}]' > "$d/classes.edn"
cat > "$d/results.edn" <<'X'
[["musl/a" :pass ""]
["musl/b" :fail "refused: directive .foo"]
["musl/c" :pass ""]]
X
printf '["musl/a" :pass ""]\n["musl/b" :fail "refused: directive .foo"]\n["musl/c" :pass ""]\n' > "$d/whole.edn"
printf '["musl/a" :pass ""]\n["musl/b" :fail "refused: directive .foo"]\n' > "$d/part.edn"
printf '["musl/a" :pass ""]\n["musl/b" :fail "crash: index out of range"]\n["musl/c" :pass ""]\n' > "$d/other.edn"
rtj() { # ROWS: the round trip's judgment's exit status, corpus musl planned
  ae -e "(do (load-file \"$rt\") nil)" -e "(asm.judge/main \"$d/results.edn\" \"$1\" \"$d/classes.edn\" \"\" \"musl\")" > "$d/out" 2>&1; echo $?
}
judge "rule 2 (held at both): musl/c recorded, the run has no line for it" "$([ "$(rtj "$d/part.edn")" != 0 ]; echo $?)"
judge "rule 3: musl/b recorded :fail :refused-directive fails now as :fail :crash" "$([ "$(rtj "$d/other.edn")" != 0 ]; echo $?)"
judge "control: the round trip's run as recorded passes" "$([ "$(rtj "$d/whole.edn")" = 0 ]; echo $?)"
# the object level: works musl and synthetic, NAME CLASS DETAIL rows in WORK/obj.tsv; classes by id
echo '[{:id :no-code} {:id :undecoded-data}]' > "$d/oclasses.edn"
cat > "$d/oresults.edn" <<'X'
[["musl/a" :pass ""]
["musl/b" :no-code ""]
["synthetic/s" :pass ""]]
X
objj() { # MUSL-ROWS SYNTHETIC-ROWS: the object level's judgment's exit status
  printf "$1" > "$d/w/musl/obj.tsv"; printf "$2" > "$d/w/synthetic/obj.tsv"
  ae -e "(do (load-file \"$obj\") nil)" -e "(asm.object-judge/main \"$d/oresults.edn\" \"$d/w/musl $d/w/synthetic\" \"$d/oclasses.edn\" \"\")" > "$d/out" 2>&1; echo $?
}
judge "rule 2: the object level's work synthetic wrote no row (synthetic/s recorded)" "$([ "$(objj 'a\tpass\t\nb\tno-code\t\n' '')" != 0 ]; echo $?)"
judge "rule 3: musl/b recorded :no-code fails now as :undecoded-data" "$([ "$(objj 'a\tpass\t\nb\tundecoded-data\t\n' 's\tpass\t\n')" != 0 ]; echo $?)"
judge "control: the object level's run as recorded passes" "$([ "$(objj 'a\tpass\t\nb\tno-code\t\n' 's\tpass\t\n')" = 0 ]; echo $?)"
judges_end
