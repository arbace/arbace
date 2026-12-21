#!/bin/bash
# repr/js's round-trip judge held to queue 871's rules (test/judges/lib.bash): arbace.repr.js.check judge over a fabricated work
# directory (the plan's cases.tsv and the passes' rows: a, the read and print; b, the print read again; s and sb, the strip and its
# print read again) of a corpus x with no negative control, its known file and its record; rule 1 over passes a and b themselves,
# whose sides are the reader's dumps (WORK/dump/ID.dump, the original's; WORK/relines/ID.dump, the print's read again): an empty
# dump is refused by the dump's reader (EOF), a crash row, never equal. JUDGES_BASE=REV: the cases against REV's
# arbace/repr/js/check.ae.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/js/check.ae
w=$scratch/js
tabs() { tr ' ' '\t'; }
work() { # the cases a.js and b.js of corpus x, both expected to read; ROWS-A ROWS-B ROWS-S ROWS-SB as lines "ID STATUS DETAIL"
  rm -rf "$w"; mkdir -p "$w/a" "$w/b" "$w/s" "$w/sb"
  printf '1 x a.js script %s ok -\n2 x b.js script %s ok -\n' "$w/a.js" "$w/b.js" | tabs > "$w/cases.tsv"
  printf '%b' "$1" | tabs > "$w/a/0.tsv"; printf '%b' "$2" | tabs > "$w/b/0.tsv"
  printf '%b' "$3" | tabs > "$w/s/0.tsv"; printf '%b' "$4" | tabs > "$w/sb/0.tsv"; : > "$w/classed.tsv"
}
judge_rc() { # KNOWN RECORD: the judge's exit status
  echo "$1" > "$w/known.edn"; echo "$2" > "$w/record.edn"
  (cd "$here" && ae -m arbace.repr.js.check judge "$w" "$w/known.edn" "$w/record.edn" check > "$w/out" 2>&1); echo $?
}
# rule 1: the original's dump empty (pass a), the print's reread dump empty (pass b)
mkdir -p "$w/r1/dump" "$w/r1/relines" "$w/r1/a" "$w/r1/b"; printf 'var x = 1;\n' > "$w/r1/x.js"; : > "$w/r1/dump/1.dump"; : > "$w/r1/relines/2.dump"
printf '1 x x.js script %s ok -\n' "$w/r1/x.js" | tr ' ' '\t' > "$w/r1/shard"
ae -m arbace.repr.js.check a "$w/r1/shard" "$w/r1" > /dev/null 2>&1
s=$(cut -f2 "$w/r1/a/shard.tsv" 2>/dev/null)
judge "rule 1, pass a: an empty dump of the original is $s, not printed" "$([ -n "$s" ] && [ "$s" != printed ]; echo $?)"
printf '2\tprinted\t\tD\n' > "$w/r1/a/shard.tsv"
ae -m arbace.repr.js.check b "$w/r1/shard" "$w/r1" > /dev/null 2>&1
s=$(cut -f2 "$w/r1/b/shard.tsv" 2>/dev/null)
judge "rule 1, pass b: an empty dump of the print read again is $s, not a pass" "$([ -n "$s" ] && [ "$s" != pass ]; echo $?)"
rec='{:by-corpus {"x" {"pass/read" 2}} :classed {} :known 0}'
work '1 printed\n2 printed\n' '1 pass\n2 pass\n' '' ''
judge "control: both cases read and round trip" "$([ "$(judge_rc '{:known {}}' "$rec")" = 0 ]; echo $?)"
# rule 2: pass a died before b.js (no row of it in a's rows, nor in b's)
work '1 printed\n' '1 pass\n' '' ''
judge "rule 2: a planned case with no row fails (held: the judge iterates the plan's cases)" "$([ "$(judge_rc '{:known {}}' "$rec")" = 1 ]; echo $?)"
# rule 3, :known: b.js known (rejected where it should read, recorded as fail/rejected), now dead in pass a
rec='{:by-corpus {"x" {"pass/read" 1 "fail/rejected" 1}} :classed {} :known 1}'
work '1 printed\n2 rejected SyntaxError: m\n' '1 pass\n' '' ''
judge "control: b.js known and rejected as recorded passes" "$([ "$(judge_rc '{:known {"x:b.js" "r"}}' "$rec")" = 0 ]; echo $?)"
work '1 printed\n' '1 pass\n' '' ''
judge "rule 3, :known: b.js known and now with no row fails (held: the record's counts by verdict and outcome)" \
  "$([ "$(judge_rc '{:known {"x:b.js" "r"}}' "$rec")" = 1 ]; echo $?)"
# rule 3, :strip-known: a.js known as a stripped print JavaScript rejects (reread), now refused by both strippers (strip-error)
rec='{:by-corpus {"x" {"pass/read" 2}} :classed {} :known 0 :strip {"known" 1 "pass" 1}}'
sk='{:known {} :strip-known {"x:a.js" {:status "reread" :reason "r"}}}'
work '1 printed\n2 printed\n' '1 pass\n2 pass\n' '1 stripped\n2 stripped\n' '1 reread SyntaxError: m 1\n2 pass\n'
judge "control: a.js known as reread and reread passes" "$([ "$(judge_rc "$sk" "$rec")" = 0 ]; echo $?)"
work '1 printed\n2 printed\n' '1 pass\n2 pass\n' '1 strip-error m\n2 stripped\n' '2 pass\n'
judge "rule 3, :strip-known: a.js known as reread and now a strip-error fails" "$([ "$(judge_rc "$sk" "$rec")" = 1 ]; echo $?)"
judge "rule 3, :strip-known: a row naming no status (its reason alone) does not hide a strip-error" \
  "$([ "$(judge_rc '{:known {} :strip-known {"x:a.js" "r"}}' "$rec")" = 1 ]; echo $?)"
# F4 (queue 871's round 3; decision (a)'s addition, the user 2026-12-21): a :strip-known row may name the strip's message (:detail,
# a regular expression): a.js known as reread by an older message is not excused when the stripped print is rejected otherwise
work '1 printed\n2 printed\n' '1 pass\n2 pass\n' '1 stripped\n2 stripped\n' '1 reread SyntaxError: m 1\n2 pass\n'
judge "F4, :strip-known: a.js known as reread with another message's :detail does not hide this rejection" \
  "$([ "$(judge_rc '{:known {} :strip-known {"x:a.js" {:status "reread" :reason "r" :detail "Unexpected token"}}}' "$rec")" = 1 ] && grep -q 'known with :detail' "$w/out"; echo $?)"
judge "control: a.js known as reread with its message's :detail passes" \
  "$([ "$(judge_rc '{:known {} :strip-known {"x:a.js" {:status "reread" :reason "r" :detail #"^SyntaxError"}}}' "$rec")" = 0 ]; echo $?)"
judges_end
