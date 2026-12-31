#!/bin/bash
# gate-tests: light
# Comparisons that passed because one side was missing or empty (small-tools-1230):
#  1. awk's NR == FNR takes the file after an empty one for the first, so an empty first list made every line of the second a member of it:
#     bin/repr-asm's coverages of a64i and x86i (nothing claimed, executed or recorded: nothing lost), the files object-check judges by their
#     own words, the names object-roundtrip refuses; bin/cppi's pin of the runtime's IR; bin/repr-c's headers list against the pack
#  2. the Go programs' negative controls on a64i and rv64i whose reference has no want: left without a word, or taken as failing as they must
# The scripts' own lines, cut out and run on made-up files, a directory of its own a case (a few KB under TMPDIR, left there).
# Usage: test/gate/nothing-compared-test.bash   (seconds, no executable)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/nothing-compared.XXXXXX") || exit 2
bad_n=0 case_n=0
ok() { echo "ok   $*"; }
no() { bad_n=$((bad_n + 1)); echo "FAIL $*"; }
# cut_lines FILE FROM TO: FILE's lines from the first that holds FROM to the next that holds TO, both too (fixed texts)
cut_lines() {
  FROM=$2 TO=$3 awk 'BEGIN { f = ENVIRON["FROM"]; e = ENVIRON["TO"] }
    !on && !done && index($0, f) { on = 1 }
    on { print; if (index($0, e)) { on = 0; done = 1 } }' "$1"
}
# judged NAME WANT GOT [TEXT]: WANT pass or fail, GOT the piece's status or its count of failures, TEXT in its output
judged() {
  local g=pass; [ "$3" = 0 ] || g=fail
  if [ "$g" = "$2" ] && { [ -z "${4:-}" ] || grep -qF -- "$4" "$t/out"; }; then ok "$1: $2"
  else no "$1: $g, not $2${4:+ with \"$4\"}: $(tail -2 "$t/out" | tr '\n' ' ')"; fi
}

# ---- 1. the coverages
eval "$(sed -n '/^coverage_there() {/,/^}/p' "$here/bin/repr-asm")"
printf '#!/bin/bash\ncat "%s"\n' "$t/claims" > "$t/exe"; chmod +x "$t/exe"
for e in a64i x86i; do
  arch=arm64; [ $e = a64i ] || arch=amd64
  cut_lines "$here/bin/repr-asm" "\"\$${e}_exe\" claimed > " 'judge=(-e' | sed '$d' > "$t/piece-$e"
  [ -s "$t/piece-$e" ] || { no "$e: its coverage isn't found in bin/repr-asm"; continue; }
  coverage() { # CLAIMED EXECUTED RECORD (- for none)
    case_n=$((case_n + 1)); work=$t/case$case_n/work root=$t/case$case_n/root; mkdir -p "$work" "$root/test/asm"
    printf "$1" > "$t/claims"; printf "$2" > "$work/p.cov"
    [ "$3" = - ] || printf "$3" > "$root/test/asm/$e-coverage-$arch.txt"
    fails=0 record= only= a64i_exe=$t/exe x86i_exe=$t/exe
    . "$t/piece-$e" > "$t/out" 2>&1
  }
  rec='# a note\nalu 1 of 2 executed; sub\nall 1 of 2 executed\n'
  coverage 'add alu\nsub alu\n' 'add\n' "$rec"; judged "$e, as recorded" pass $fails
  coverage 'add alu\nsub alu\nmul alu\n' 'add\n' "$rec"; judged "$e, an instruction no longer executed" fail $fails 'executed when recorded, not now: mul'
  coverage 'add alu\nsub alu\n' '' "$rec"; judged "$e, nothing executed" fail $fails
  coverage '' 'add\n' "$rec"; judged "$e, nothing claimed" fail $fails
  coverage 'add alu\nsub alu\n' 'add\n' ''; judged "$e, an empty record" fail $fails
  coverage 'add alu\nsub alu\n' 'add\n' -; judged "$e, no record" fail $fails
done
# object-check's own files, object-roundtrip's names
work=$t/obj; mkdir -p "$work/x" "$t/lists"; printf 'a\tA\nb\tB\n' > "$work/list"; printf 'a\nz\n' > "$work/x/files.txt"
grep -F '> "$work/list.own"' "$here/bin/repr-asm" > "$t/piece-own"
grep -F 'unknown=$(awk' "$here/bin/repr-asm" | grep -F '"$lists/$c.list" "$work/$c/files.txt")' > "$t/piece-names"
[ -s "$t/piece-own" ] && [ -s "$t/piece-names" ] || no "object-check's or object-roundtrip's line isn't found"
own() { printf "$1" > "$work/by-record.txt"; : > "$work/by-roundtrip.txt"; . "$t/piece-own"; cut -f1 "$work/list.own" | tr '\n' ' '; }
o=$(own 'a\n'); [ "$o" = "b " ] && ok "object-check: a file no judge names is its own" || no "object-check: own files '$o', not 'b '"
o=$(own ''); [ "$o" = "a b " ] && ok "object-check: with no file named, all are" || no "object-check: with no file named, own files '$o', not 'a b '"
names() { local lists=$t/lists c=x unknown=; printf "$1" > "$lists/x.list"; . "$t/piece-names"; echo $unknown; }
o=$(names 'a\tA\n'); [ "$o" = z ] && ok "object-roundtrip: a name not in the list is refused" || no "object-roundtrip: refuses '$o', not z"
o=$(names ''); [ "$o" = "a z" ] && ok "object-roundtrip: every name, the list empty" || no "object-roundtrip: the list empty, refuses '$o', not a and z"

# ---- 2. cppi's pin of the runtime's IR
{ echo 'pin_piece() ('; cut_lines "$here/bin/cppi" "our route: the oracle's IR of the units" 'elif ! cmp -s "$rt/ir.sha256"' | sed '$d'; echo ')'; } > "$t/piece-pin"
if grep -q ir.sha256 "$t/piece-pin"; then . "$t/piece-pin"; else no "cppi: its lines aren't found"; pin_piece() { :; }; fi
root=$t/root rt=$t/rt; mkdir -p "$root/test/cpp/runtime" "$rt"
pin() { printf "$1" > "$root/test/cpp/runtime/ir.sha256"; printf "$2" > "$rt/ir.sha256"; pin_piece > "$t/out" 2>&1; }
pin '11  u\n22  v\n' '11  u\n'; judged "cppi, the oracle's unit at the pin" pass $?
pin '11  u\n22  v\n' ''; judged "cppi, no unit by the oracle" pass $?
pin '11  u\n' '33  u\n'; judged "cppi, a unit differs" fail $? 'the IR differs'
pin '' '33  u\n'; judged "cppi, an empty pin" fail $? 'the IR differs'

# ---- 3. repr-c's headers list
eval "$(sed -n '/^host_pack_list_check() {/,/^}/p' "$here/bin/repr-c")"
oracle_manifest() { echo "$t/man"; }
headers_pin=x host_dir=$t/host; mkdir -p "$host_dir"
pack() { printf "$1" > "$t/man"; printf "$2" > "$host_dir/headers.sha256"; host_pack_list_check > "$t/out" 2>&1; }
pack '/a.h\ttree\t11\n' '11  /a.h\n'; judged "repr-c, the header at its digest" pass $?
pack '/a.h\ttree\t11\n' '22  /a.h\n'; judged "repr-c, another digest" fail $? "not the pack's: /a.h"
pack '' '22  /a.h\n'; judged "repr-c, an empty manifest" fail $?
pack '/a.h\ttree\t11\n' ''; judged "repr-c, an empty headers list" fail $?

# ---- 4. the Go programs' controls: `sub` and `tool/run` ran; the reference `other` has another want, `gone` none
root=$t/root gw=$t/gw td=$t/root/test/asm/rv64i-go csi=rv64i nonly= rv64i_exe=false a64i_exe=false exe=false
mkdir -p "$gw/sub" "$gw/tool/a64i/.out" "$gw/tool/rv64i/.out" "$root/bin/lib"
echo 1 > "$gw/sub/a64i.out"; echo 1 > "$gw/sub/rv64i.out"
for r in a64i rv64i; do
  mkdir -p "$root/test/asm/$r-go/other/want" "$root/test/asm/$r-go/gone/want"; echo 2 > "$root/test/asm/$r-go/other/want.txt"
  for x in out err status files; do echo 1 > "$gw/tool/$r/.out/run.$x"; echo 2 > "$root/test/asm/$r-go/other/want/run.$x"; done
done
# each piece its loop whole
cut_lines "$here/bin/repr-asm" 'control_outcome() {' 'done < "$root/test/asm/controls-a64i-go.txt"' > "$t/loop-a64i"
{ cut_lines "$here/bin/lib/rv64i/go-check.bash" 'control_outcome() {' '  done < "$cf"'; echo done; } > "$t/loop-rv64i"
cut_lines "$here/test/asm/rv64i-go/check.bash" 'control_outcome() {' 'done < "$root/test/asm/controls-rv64i-go.txt"' > "$t/loop-rv64i-light"
for p in a64i rv64i rv64i-light; do
  controls() { bad=0 ran=" sub  tool "; printf "$1" > "$root/test/asm/controls-${p%-light}-go.txt"; . "$t/loop-$p" > "$t/out" 2>&1; }
  grep -q control_outcome "$t/loop-$p" || { no "$p: its loop isn't found"; continue; }
  controls 'c1 sub other\nc2 left other\n'; judged "$p, a control that fails as it must" pass $bad 'control c1: fails as it must'
  controls 'c1 sub gone\n'; judged "$p, a reference with no want" fail $bad 'FAIL: control c1: its reference gone has no want.txt'
  [ $p = rv64i-light ] && continue
  controls 'c1 tool/run other/run\n'; judged "$p, a tool's control" pass $bad 'control c1: fails as it must'
  controls 'c1 tool/run gone/run\n'; judged "$p, a tool's reference with no want" fail $bad 'FAIL: control c1: its reference gone/run'
  controls 'c1 tool/none other/run\n'; judged "$p, a tool's run that isn't there" fail $bad 'FAIL: control c1: tool/none did not run'
done
[ $bad_n = 0 ] && echo "nothing-compared-test: ok" || echo "nothing-compared-test: $bad_n failed"
[ $bad_n = 0 ]
