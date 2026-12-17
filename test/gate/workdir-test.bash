#!/bin/bash
# bin/lib/workdir.bash's arbace_work_clear, the guard on a check's --work (2026-12-17, the user's ruling: guard every --work), for
# each TOOL of bin/lib/workdir-places.txt: a directory that holds something its checks did not put there is refused and kept (the
# negative control), an absent, empty or marked one cleared and marked, one holding an earlier run's file cleared, TOOL's own
# places cleared as they are; no `script` of the data removes "$work" another way, each `site` calls the guard; and repr-asm's
# object-roundtrip refuses a foreign --work before it reads or builds anything (its control end to end); and test/js/workdir-test.bash
# runs within it (bin/gate-tests runs test/gate/*-test.bash alone). No build: seconds.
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
  # absent, empty, marked: cleared and marked
  arbace_work_clear "$t" "$w/$t/absent" && [ -e "$w/$t/absent/.$t-work" ] && ok "$t: an absent directory made and marked" || bad "$t: an absent directory"
  mkdir -p "$w/$t/empty" && arbace_work_clear "$t" "$w/$t/empty" && [ -e "$w/$t/empty/.$t-work" ] && ok "$t: an empty directory marked" || bad "$t: an empty directory"
  echo x > "$w/$t/absent/rows.out" && arbace_work_clear "$t" "$w/$t/absent" && [ ! -e "$w/$t/absent/rows.out" ] && [ -e "$w/$t/absent/.$t-work" ] \
    && ok "$t: a marked directory (an earlier run's) cleared" || bad "$t: a marked directory"
  while read -r tt k p _; do
    [ "$tt" = "$t" ] || continue
    case $k in
      earlier) d=$w/$t/earlier-${p//\//_}; mkdir -p "$d" && : > "$d/$p" && echo x > "$d/a" && arbace_work_clear "$t" "$d" && [ ! -e "$d/a" ] \
                 && ok "$t: an earlier run's from before the mark ($p) cleared" || bad "$t: a directory with $p" ;;
      own) d=$root/$p/workdir-test.$$; owns+=("$d"); mkdir -p "$d" && echo x > "$d/f" && arbace_work_clear "$t" "$d" && [ ! -e "$d/f" ] \
             && ok "$t: under $p: cleared" || bad "$t: under $p" ;;
      script) l=$(grep -n 'rm -rf "\$work"' $root/$p)
              [ -z "$l" ] && ok "$t: $p: no rm -rf \"\$work\" but by the guard" || bad "$t: $p removes \$work without the guard: $l" ;;
      site) n=$(grep -c "arbace_work_clear $t \"\\\$work\"" "$root/$p")
            [ "$n" -ge 1 ] && ok "$t: $p calls the guard ($n)" || bad "$t: $p does not call arbace_work_clear $t" ;;
    esac
  done < <(grep -v '^#' "$places")
done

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
