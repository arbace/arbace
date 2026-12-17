#!/bin/bash
# bin/lib/jsi/workdir.bash's jsi_work_clear, the JavaScript crop's guard on a check's work directory (2026-12-17, the user's
# ruling: every check of the crop that clears a --work clears it there): a directory that holds something a check did not put
# there is refused and kept (the negative control), an absent, empty or marked one cleared and marked, the crop's own places
# (.tmp/jsi, .tmp/repr-js) cleared as they are, a DIR judged where it resolves; and no script of the crop removes a work directory another way. No build, no
# tool: seconds. Usage: test/js/workdir-test.bash
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/jsi/workdir.bash" || exit 2
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }
w=$(mktemp -d "$TMPDIR/workdir-test.XXXXXX")
own=$root/.tmp/repr-js/workdir-test.$$ decoy=$root/.tmp/workdir-test-decoy.$$
trap 'rm -rf "$w" "$own" "$decoy"' EXIT

# the negative control: a --work naming a directory that holds something else
mkdir -p "$w/other" && echo keep > "$w/other/tarball.tar.gz"
if jsi_work_clear "$w/other" 2> "$w/err"; then bad "a directory holding another's file was cleared"
elif [ -f "$w/other/tarball.tar.gz" ] && grep -q 'not a check.s work directory' "$w/err"; then ok "control: a directory holding another's file refused, its file kept"
else bad "refused, but the file is gone or the message is not the guard's: $(cat "$w/err")"; fi

# absent, empty, marked: cleared and marked
jsi_work_clear "$w/absent" && [ -e "$w/absent/.jsi-work" ] && ok "an absent directory made and marked" || bad "an absent directory"
mkdir -p "$w/empty" && jsi_work_clear "$w/empty" && [ -e "$w/empty/.jsi-work" ] && ok "an empty directory marked" || bad "an empty directory"
echo x > "$w/absent/rows.out" && jsi_work_clear "$w/absent" && [ ! -e "$w/absent/rows.out" ] && [ -e "$w/absent/.jsi-work" ] \
  && ok "a marked directory (an earlier run's) cleared" || bad "a marked directory"
# REVIEW-tools-1217 W2: files.tsv or rows.tsv, generic names, make no directory outside the crop's places its own
mkdir -p "$w/old" && : > "$w/old/files.tsv" && echo keep > "$w/old/REPORT.md"
jsi_work_clear "$w/old" 2> /dev/null; rc=$?
[ $rc = 2 ] && [ -f "$w/old/REPORT.md" ] && ok "control: a directory holding files.tsv and a report refused, kept" || bad "a directory with files.tsv: status $rc"

# the crop's own places: repr-js's as jsi's
mkdir -p "$own" && echo x > "$own/f" && jsi_work_clear "$own" && [ ! -e "$own/f" ] && ok "under .tmp/repr-js: cleared" || bad "under .tmp/repr-js"

# the crop's own places as a DIR resolves, not by its text (REVIEW-tools-1217 W1): a .. out of .tmp/repr-js, a link under it to a
# directory elsewhere, with a trailing slash; both refused, the decoy's file kept (test/gate/workdir-test.bash: the place itself)
mkdir -p "$decoy" "$own" && echo keep > "$decoy/keep" && ln -sfn "$decoy" "$own/l"
jsi_work_clear "$root/.tmp/repr-js/../workdir-test-decoy.$$" 2> /dev/null; rc=$?
[ $rc = 2 ] && [ -f "$decoy/keep" ] && ok "control: a .. out of .tmp/repr-js refused, its file kept" || bad "a .. out of .tmp/repr-js: status $rc"
jsi_work_clear "$own/l/" 2> /dev/null; rc=$?
[ $rc = 2 ] && [ -f "$decoy/keep" ] && ok "control: a link under .tmp/repr-js (a trailing slash) refused, its target kept" || bad "a link under .tmp/repr-js: status $rc"
rm -rf "$own"

# repr-js roundtrip's lists, WORK.lists, a sibling of its --work: guarded as a --work is (the coordinator, 2026-12-17). JSI_EXE
# stands for jsi (no build); the guard refuses before any tool runs
mkdir -p "$w/rt.lists" && echo keep > "$w/rt.lists/files.tsv" && echo '1;' > "$w/rt.js"
JSI_EXE=/bin/false "$root/bin/repr-js" roundtrip --work "$w/rt" "$w/rt.js" > "$w/rt.out" 2>&1; rc=$?
[ $rc = 2 ] && [ "$(cat "$w/rt.lists/files.tsv")" = keep ] && grep -q 'not a check.s work directory' "$w/rt.out" \
  && ok "control: repr-js roundtrip refuses a foreign WORK.lists, its file kept" \
  || bad "repr-js roundtrip on a foreign WORK.lists: status $rc, files.tsv $(head -c 40 "$w/rt.lists/files.tsv"), $(tail -1 "$w/rt.out")"

# bin/js page's OUT, the page it replaces: guarded as a --work is (the coordinator, 2026-12-17); refused before jsi or a tool runs
mkdir -p "$w/app" "$w/pgout" && echo '{:entry "main.js"}' > "$w/app/page.edn" && echo '1;' > "$w/app/main.js" && echo keep > "$w/pgout/index.html"
JSI_EXE=/bin/false "$root/bin/js" page "$w/app" "$w/pgout" --work "$w/pgwork" > "$w/pg.out" 2>&1; rc=$?
[ $rc = 2 ] && [ "$(cat "$w/pgout/index.html")" = keep ] && [ ! -e "$w/pgwork" ] && grep -q 'not a check.s work directory' "$w/pg.out" \
  && ok "control: bin/js page refuses a foreign OUT before it builds, its file kept" || bad "bin/js page on a foreign OUT: status $rc, $(tail -1 "$w/pg.out")"

# every work directory of the crop's scripts cleared by the guard
# (test/gate/workdir-scan.awk: "$work" whole, or under it in a block that neither guards it nor is given it; REVIEW-tools-1217 W3)
left=$(awk -f "$root/test/gate/workdir-scan.awk" "$root"/bin/jsi "$root"/bin/repr-js "$root"/bin/js "$root"/bin/lib/jsi/*.bash "$root"/bin/lib/repr-js/*.bash 2>&1)
[ -z "$left" ] && ok "no script of the crop removes \$work or under it but by the guard" || bad "removed without the guard: $left"
n=$(cat "$root"/bin/lib/jsi/*.bash "$root"/bin/lib/repr-js/*.bash | grep -c 'jsi_work_clear "\$work"')
[ "$n" -ge 19 ] && ok "jsi_work_clear at $n sites" || bad "jsi_work_clear at $n sites (19 expected at least)"

[ $fail = 0 ] && echo "workdir-test: ok" || echo "workdir-test: FAILED"
exit $fail
