#!/bin/bash
# bin/lib/workdir.bash's arbace_work_clear, the guard on a check's --work (2026-12-17, the user's ruling: guard every --work), for
# each TOOL of bin/lib/workdir-places.txt: a directory that holds something its checks did not put there is refused and kept (the
# negative control), an absent, empty or marked one cleared and marked, one holding a run's generic file (files.tsv) refused,
# TOOL's own places cleared as they are, a DIR judged where it resolves (a fabricated tool's controls: .., trailing slashes,
# links), arbace_work_take refusing alike; no `script` of the data removes "$work" or under it another way
# (test/gate/workdir-scan.awk: also any directory an option or the arguments name, $out, $dest...), each `site` calls the
# guard and is scanned alike; repr-asm's object-roundtrip refuses a foreign --work before it reads
# or builds anything (its control end to end); and test/js/workdir-test.bash runs within it (bin/gate-tests runs
# test/gate/*-test.bash alone). No build: seconds.
# Usage: test/gate/workdir-test.bash
# needs: exe (repr-asm's control loads its libraries; the guard refuses before any tool runs)
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/workdir.bash" || exit 2
places=$root/bin/lib/workdir-places.txt
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }
w=$(mktemp -d "$TMPDIR/workdir-test.XXXXXX")
owns=()
trap 'rm -rf "$w" "${owns[@]}"' EXIT

tools=$(awk '$1 !~ /^#/ && NF >= 3 { print $1 }' "$places" | sort -u)
[ -n "$tools" ] && ok "places: $(echo $tools)" || bad "no tool in $places"
for t in $tools; do
  # the negative control: a --work naming a directory that holds something else
  mkdir -p "$w/$t/other" && echo keep > "$w/$t/other/tarball.tar.gz"
  if arbace_work_clear "$t" "$w/$t/other" 2> "$w/err"; then bad "$t: a directory holding another's file was cleared"
  elif [ -f "$w/$t/other/tarball.tar.gz" ] && grep -q "^$t: .*not a check.s work directory" "$w/err"; then ok "$t: control: a directory holding another's file refused, its file kept"
  else bad "$t: refused, but the file is gone or the message is not the guard's: $(cat "$w/err")"; fi
  # another tool's mark is not this one's
  for o in $tools; do [ "$o" = "$t" ] && continue
    mkdir -p "$w/$t/marked-$o" && : > "$w/$t/marked-$o/.$o-work" && echo x > "$w/$t/marked-$o/f"
    if arbace_work_clear "$t" "$w/$t/marked-$o" 2> /dev/null; then bad "$t: a directory marked by $o was cleared"; else ok "$t: a directory marked by $o refused"; fi
  done
  # the negative control of REVIEW-tools-1217 W2: a generic name another tool or an agent's scratch also holds (main's
  # .tmp/origins-1214 holds files.tsv beside its reports) makes no directory outside TOOL's own places TOOL's
  for f in files.tsv rows.tsv objrt.tsv; do
    mkdir -p "$w/$t/generic-$f" && : > "$w/$t/generic-$f/$f" && echo keep > "$w/$t/generic-$f/REPORT.md"
    if arbace_work_clear "$t" "$w/$t/generic-$f" 2> /dev/null; then bad "$t: a directory holding $f and a report was cleared"
    elif [ -f "$w/$t/generic-$f/REPORT.md" ]; then ok "$t: control: a directory holding $f and a report refused, kept"
    else bad "$t: a directory holding $f: refused, but its report is gone"; fi
  done
  # arbace_work_take: the same refusal, a marked directory kept as it is (a check's cache in its work: REVIEW-tools-1217 W3)
  if arbace_work_take "$t" "$w/$t/other" 2> /dev/null; then bad "$t: take: a directory holding another's file taken"
  elif [ -f "$w/$t/other/tarball.tar.gz" ]; then ok "$t: control: take refuses a directory holding another's file, kept"; else bad "$t: take: file gone"; fi
  mkdir -p "$w/$t/cache" && : > "$w/$t/cache/.$t-work" && echo x > "$w/$t/cache/trace" && arbace_work_take "$t" "$w/$t/cache" \
    && [ -f "$w/$t/cache/trace" ] && ok "$t: take: a marked directory kept, nothing removed" || bad "$t: take: a marked directory"
  # absent, empty, marked: cleared and marked
  arbace_work_clear "$t" "$w/$t/absent" && [ -e "$w/$t/absent/.$t-work" ] && ok "$t: an absent directory made and marked" || bad "$t: an absent directory"
  mkdir -p "$w/$t/empty" && arbace_work_clear "$t" "$w/$t/empty" && [ -e "$w/$t/empty/.$t-work" ] && ok "$t: an empty directory marked" || bad "$t: an empty directory"
  echo x > "$w/$t/absent/rows.out" && arbace_work_clear "$t" "$w/$t/absent" && [ ! -e "$w/$t/absent/rows.out" ] && [ -e "$w/$t/absent/.$t-work" ] \
    && ok "$t: a marked directory (an earlier run's) cleared" || bad "$t: a marked directory"
  while read -r tt k p _; do
    [ "$tt" = "$t" ] || continue
    case $k in
      own) d=$root/$p/workdir-test.$$; owns+=("$d"); mkdir -p "$d" && echo x > "$d/f" && arbace_work_clear "$t" "$d" && [ ! -e "$d/f" ] \
             && ok "$t: under $p: cleared" || bad "$t: under $p" ;;
      script) l=$(awk -f "$root/test/gate/workdir-scan.awk" $root/$p 2>&1)
              [ -z "$l" ] && ok "$t: $p: no rm -rf of \"\$work\" or under it but by the guard" || bad "$t: $p removes \$work without the guard: $l" ;;
      site) n=$(grep -c "arbace_work_clear $t \"\\\$work\"" "$root/$p")
            [ "$n" -ge 1 ] && ok "$t: $p calls the guard ($n)" || bad "$t: $p does not call arbace_work_clear $t"
            l=$(awk -f "$root/test/gate/workdir-scan.awk" "$root/$p" 2>&1)
            [ -z "$l" ] && ok "$t: $p: no rm -rf of a directory its caller names but by the guard" || bad "$t: $p removes a caller's directory without the guard: $l" ;;
    esac
  done < <(grep -v '^#' "$places")
done

# a fabricated tool (ARBACE_WORK_PLACES) whose own place is scratch under the checkout, for the controls that would empty a
# place before their fix (REVIEW-tools-1217): a DIR is judged where it resolves, never by its text
fk=wdtest fr=$root/.tmp/workdir-test.$$; owns+=("$fr")
printf '%s own %s\n' "$fk" "${fr#"$root/"}/own" > "$w/places.txt"
wclear() { ARBACE_WORK_PLACES=$w/places.txt arbace_work_clear "$fk" "$1"; }
fresh() { rm -rf "$fr"; mkdir -p "$fr/own/run" "$fr/decoy/inner" && echo keep > "$fr/decoy/keep" && echo keep > "$fr/decoy/inner/keep" \
  && echo x > "$fr/own/run/f" && ln -s "$fr/decoy" "$fr/own/l"; }
refused() { # NAME DIR FILE...: DIR refused (status 2), every FILE kept
  local n=$1 d=$2 rc f gone=; shift 2; fresh
  wclear "$d" 2> "$w/err"; rc=$?
  for f; do [ -e "$f" ] || gone="$gone ${f#"$fr/"}"; done
  [ $rc = 2 ] && [ -z "$gone" ] && ok "$fk: control: $n refused, kept" || bad "$fk: $n: status $rc, gone:${gone:- none} ($(head -1 "$w/err"))"
}
refused "a .. out of the place (own/../decoy)" "$fr/own/../decoy" "$fr/decoy/keep"
refused "the place itself with a trailing slash" "$fr/own/" "$fr/own/run/f"
refused "the place itself" "$fr/own" "$fr/own/run/f"
refused "the place itself by a .. (own/run/..)" "$fr/own/run/.." "$fr/own/run/f"
refused "a symbolic link under the place" "$fr/own/l" "$fr/own/l" "$fr/decoy/keep"
refused "a symbolic link under the place, with a trailing slash" "$fr/own/l/" "$fr/decoy/keep"
refused "a path through a symbolic link under the place (own/l/inner)" "$fr/own/l/inner" "$fr/decoy/inner/keep"
refused "a file, not a directory" "$fr/decoy/keep" "$fr/decoy/keep"
fresh; wclear "$fr/own/run/" && [ ! -e "$fr/own/run/f" ] && [ -e "$fr/own/run/.$fk-work" ] && ok "$fk: under its place with a trailing slash: cleared" \
  || bad "$fk: under its place with a trailing slash"
fresh; wclear "$fr/own/run/../new" && [ -e "$fr/own/new/.$fk-work" ] && ok "$fk: a .. that stays under its place: cleared" || bad "$fk: a .. under its place"

# test/gate/workdir-scan.awk's control: a fabricated script, each removal the scan must flag (#flag) and each it must leave
# (#keep); a caller-named variable is `work` or one an option or the arguments set (REVIEW-tools-1217 W3; the coordinator,
# 2026-12-17: every --work, every --out)
cat > "$w/scan-fixture.bash" <<'FIX'
whole() { rm -rf "$work"; } #flag
under() { local work=$2; rm -rf "$work/runs"; } #flag
main() { case $1 in --out) out=$2 ;; --dest) dest=$(realpath -m "$2") ;; esac
  rm -rf "$out" #flag
  rm -rf "$dest/x" #flag
  rm -rf "$work.lists/units" #flag
}
pos() { dir=${args[0]}; rm -rf "${dir}" ; } #flag
guarded() { jsi_work_clear "$work" || return 2; rm -rf "$work/runs"; } #keep
taken() { jsi_work_take "$work" || return 2; rm -rf "$work/runs" "$work/progs"; } #keep
helper() { local work=$1; rm -rf "$work/progs"; } #keep
resolved() { out=$(arbace_work_resolve jsi "$out") || return 2; rm -rf "$out"; } #keep
sibling() { jsi_work_clear "$work.lists" || exit 2; rm -rf "$work.lists/units"; } #keep
fixed() { work=$root/.tmp/repr-asm/x; rm -rf "$work"; } #keep
internal() { local o=$work/runs/a; rm -rf "$o"; } #keep
unclosed() { case $1 in --out) out=$2 ;; esac; rm -rf "$out" #flag
FIX
want=$(grep -n '#flag' "$w/scan-fixture.bash" | cut -d: -f1 | tr '\n' ' ')
got=$(awk -f "$root/test/gate/workdir-scan.awk" "$w/scan-fixture.bash" | sed 's|^[^:]*:\([0-9]*\):.*|\1|' | sort -n | tr '\n' ' ')
[ "$got" = "$want" ] && ok "control: test/gate/workdir-scan.awk flags lines $want of its fixture, no other" \
  || bad "test/gate/workdir-scan.awk on its fixture: flagged lines ${got:-none}, want $want"

# repr-asm's object-roundtrip end to end: a foreign --work refused, its file kept (no build: the guard comes first)
if [ -n "${ARBACE_HOST_EXE:-}" ]; then
  mkdir -p "$w/asm-foreign" && echo keep > "$w/asm-foreign/tarball.tar.gz"
  "$root/bin/repr-asm" --arch arm64 object-roundtrip --work "$w/asm-foreign" musl > "$w/asm.out" 2>&1; rc=$?
  [ $rc = 2 ] && [ -f "$w/asm-foreign/tarball.tar.gz" ] && grep -q 'not a check.s work directory' "$w/asm.out" \
    && ok "repr-asm --arch arm64 object-roundtrip: a foreign --work refused (status 2), its file kept" \
    || bad "repr-asm object-roundtrip on a foreign --work: status $rc, $(tail -2 "$w/asm.out")"
else
  echo "skip repr-asm's end-to-end control: ARBACE_HOST_EXE unset"
fi

# the JavaScript crop's own (test/js/workdir-test.bash: jsi_work_clear's sites in its scripts), run here so that bin/gate-tests runs it
if bash "$root/test/js/workdir-test.bash" > "$w/js.out" 2>&1; then ok "test/js/workdir-test.bash: $(tail -1 "$w/js.out")"
else bad "test/js/workdir-test.bash: $(grep '^FAIL' "$w/js.out" | head -3)"; fi

[ $fail = 0 ] && echo "workdir-test: ok" || echo "workdir-test: FAILED"
exit $fail
