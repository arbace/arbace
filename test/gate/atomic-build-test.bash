#!/bin/bash
# bin/lib/atomic-build.bash, an executable built whole into its place (flat-build-atomic-1224; built as recommended, not ruled by the
# user), on its first builder:
# bin/lib/core/flat-build in a made-up checkout under $TMPDIR, its repr-go a stub, its Go toolchain a stub whose build writes its
# -o file in two halves 0.3 s apart (as a copy onto that path writes it) and counts its builds:
#   1. two builders at once (--ensure, nothing built yet): one build, both status 0, the file whole: its sha256 a single build's;
#   2. a rebuild while a reader holds the old executable open and another reads it mid-build: the open one reads the old file
#      whole (a rename keeps its inode), the mid-build one the old file too, the new one a single build's;
#   3. a source changed during the build: status 1, the old executable kept whole and keyless; ab_read beside a builder refused
#      naming the lock after AB_READ_WAIT, two readers at once, its lock ended with its command; a dead build's private file removed; a sweep by
#      liveness (a live build's files kept, a dead one's removed, a suffix not a PID kept);
#   4. the mutants, each of which the control must catch: AB_MUTANT=in-place (the build written onto flatrun itself: the
#      mid-build and the open readers see the new or half a file) and no-lock (the build's lock not taken: two builds).
# Seconds, no build (8 s here).
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
# Usage: test/gate/atomic-build-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
root=$here; . "$here/bin/lib/tmpdir.bash"; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/atomic-build-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }

# the made-up checkout: flat-build and what it reads, the sources its key hashes, the stubs
r=$t/root; mkdir -p "$r/bin/lib/core" "$r/tools/flatrun" "$r/arbace/repr/go" "$r/go/arbace" "$t/goroot/bin"; echo v > "$r/VERSION"
cp "$here/bin/lib/core/flat-build" "$r/bin/lib/core/"; cp "$here/bin/lib/tmpdir.bash" "$here/bin/lib/root-guard.bash" "$here/bin/lib/atomic-build.bash" "$here/bin/lib/repr-go-host.bash" "$r/bin/lib/" # (repr-go-host: build_key_held)
echo 'package main' > "$r/tools/flatrun/main.go"; : > "$r/arbace/repr/go.ae"; : > "$r/arbace/repr/go/x.ae"
for p in crt ci emu x86i cix86 a64i coreread coreflat corecheck; do mkdir -p "$r/go/arbace/$p"; : > "$r/go/arbace/$p.ae"; : > "$r/go/arbace/$p/x.ae"; done
printf '#!/bin/bash\n# print ... SRC DIR: one file in DIR\nmkdir -p "${@: -1}"; echo "package p" > "${@: -1}/x.go"\n' > "$r/bin/repr-go"
echo go1.27.1 > "$t/goroot/VERSION"
cat > "$t/goroot/bin/go" <<'EOF'
#!/bin/bash
# build ... -o OUT PKG: OUT written in two halves, $FB_COUNT.mid made between them and the second half written 0.3 s after it, the
# build counted in $FB_COUNT
o=; while [ $# -gt 0 ]; do [ "$1" = -o ] && o=$2; shift; done
echo build >> "$FB_COUNT"
[ -z "${FB_TOUCH:-}" ] || echo "// changed" >> "$FB_TOUCH"   # a source changed during the build
{ printf 'flatrun, the first half\n'; : > "$FB_COUNT.mid"; sleep 0.3; printf 'flatrun, the second half\n'; } > "$o"; chmod +x "$o"
EOF
chmod +x "$r/bin/repr-go" "$t/goroot/bin/go"
want=$(printf 'flatrun, the first half\nflatrun, the second half\n' | sha256sum | cut -c1-64)
old=$(printf 'the old flatrun\n' | sha256sum | cut -c1-64)
out=$r/.tmp/core-flat
fb() { env ARBACE_GOROOT="$t/goroot" FB_COUNT="$t/count" ${m:+AB_MUTANT=$m} bash "$r/bin/lib/core/flat-build" "$@"; }
# midway: until the build under way has written half its file (at most 20 s)
midway() { local i=0; while [ ! -e "$t/count.mid" ] && [ $i -lt 400 ]; do sleep 0.05; i=$((i+1)); done; }
sha() { sha256sum "$1" 2>/dev/null | cut -c1-64; }

# control MUTANT: the verdicts of 1 and 2, one line each, "ok ..." or "bad ..."
control() {
  local m=$1 a b sa sb n mid held
  rm -rf "$out"; : > "$t/count"
  rm -f "$t/count.mid"; fb --ensure > "$t/a.out" 2>&1 & a=$!; midway
  fb --ensure > "$t/b.out" 2>&1 & b=$!
  wait $a; sa=$?; wait $b; sb=$?; n=$(grep -c . "$t/count")
  if [ $sa = 0 ] && [ $sb = 0 ] && [ "$n" = 1 ] && [ "$(sha "$out/flatrun")" = "$want" ] && grep -q '^kept ' "$t/b.out"
  then echo "ok two builders at once: one build, the second kept it, the file a single build's"
  else echo "bad two builders at once: status $sa and $sb, $n builds, the file $(sha "$out/flatrun" | cut -c1-12) (a single build's ${want:0:12}), the second: $(tail -1 "$t/b.out")"; fi
  printf 'the old flatrun\n' > "$out/flatrun"; : > "$t/count"
  exec 3< "$out/flatrun"
  rm -f "$t/count.mid"; fb > "$t/c.out" 2>&1 & a=$!; midway; mid=$(sha "$out/flatrun"); wait $a; sa=$?
  held=$(sha256sum <&3 | cut -c1-64); exec 3<&-
  if [ $sa = 0 ] && [ "$held" = "$old" ] && [ "$mid" = "$old" ] && [ "$(sha "$out/flatrun")" = "$want" ]
  then echo "ok a rebuild: the reader holding the old file and one reading it mid-build read it whole, the new file a single build's"
  else echo "bad a rebuild: status $sa; held open ${held:0:12}, read mid-build ${mid:0:12} (the old ${old:0:12}); the new $(sha "$out/flatrun" | cut -c1-12) (${want:0:12})"; fi
}

v=$(control "")
grep -q '^bad' <<< "$v" && { bad "flat-build:"; sed 's/^/     /' <<< "$v"; } || while read -r l; do ok "${l#ok }"; done <<< "$v"
leftover=$(find "$out" -name 'flatrun.new.*' | wc -l)
[ "$leftover" = 0 ] && ok "no build's own file left beside flatrun" || bad "$leftover of the builds' own files left beside flatrun"
# a source changed during the build: its key asked again fails, the old executable stays whole and keyless
m=; printf 'the old flatrun\n' > "$out/flatrun"; rm -f "$out/key"; : > "$t/count"
cp "$r/tools/flatrun/main.go" "$t/main.go.orig"
FB_TOUCH=$r/tools/flatrun/main.go fb > "$t/d.out" 2>&1; st=$?
cp "$t/main.go.orig" "$r/tools/flatrun/main.go"
if [ $st = 1 ] && [ "$(sha "$out/flatrun")" = "$old" ] && [ ! -e "$out/key" ] && grep -q 'a source changed during the build' "$t/d.out"
then ok "a source changed during the build: status 1, the old executable kept whole, no key"
else bad "a source changed during the build: status $st, the file $(sha "$out/flatrun" | cut -c1-12) (the old ${old:0:12}), key $([ -e "$out/key" ] && echo written || echo none)"; fi
# ab_read: a reader beside a builder refused naming the lock after AB_READ_WAIT; two readers at once; the lock ends with the reader's
# command (the same shell then takes the builder's lock at once); a dead build's private file removed by the next build
( export root=$r; . "$r/bin/lib/atomic-build.bash"; ab_lock "$t/x.lock" builder; : > "$t/x.held"; sleep 1.5 ) & h=$!; while [ ! -e "$t/x.held" ]; do sleep 0.05; done
v=$(export root=$r AB_READ_WAIT=1; . "$r/bin/lib/atomic-build.bash"; ab_read "$t/x.lock" reader echo read 2>&1); st=$?
wait $h
[ $st = 1 ] && [ "$v" = "reader: $t/x.lock held by a builder for more than 1 s, not read (AB_READ_WAIT)" ] && ok "a reader beside a builder: refused naming the lock after AB_READ_WAIT" ||
  bad "a reader beside a builder: status $st, $v"
v=$(export root=$r AB_READ_WAIT=1; . "$r/bin/lib/atomic-build.bash"; ab_read "$t/x.lock" reader ab_read "$t/x.lock" reader2 echo read 2>&1); st=$?
[ "$v" = read ] && ok "two readers at once share the lock" || bad "two readers: status $st, $v"
v=$(export root=$r AB_READ_WAIT=1 AB_LOCK_WAIT=1; . "$r/bin/lib/atomic-build.bash"; ab_read "$t/x.lock" reader true && ab_lock "$t/x.lock" builder && echo built 2>&1); st=$?
[ "$v" = built ] && ok "the reader's lock ends with its command: the builder's lock taken after it in the same shell" || bad "a reader's lock lingered: status $st, $v"
m=; dead=$(sh -c 'echo $$'); : > "$out/flatrun.new.$dead"; : > "$t/count"; sed -i 's|^package main.*|package main // again|' "$r/tools/flatrun/main.go"
fb > "$t/e.out" 2>&1; st=$?
[ $st = 0 ] && [ ! -e "$out/flatrun.new.$dead" ] && ok "a dead build's private file removed by the next build" || bad "a dead build's private file: status $st, $(ls "$out" | tr '\n' ' ')"
# ab_sweep by liveness (a656's F2 and F3 on c981c1f016): a live process's OUT.new.PID and its day-old NAME.new.PID stay, a dead
# one's both go; a day-old NAME.new.1.log, whose suffix is no PID, stays
( exec sleep 30 ) & live=$!
sw=$t/sweep; mkdir -p "$sw"; dead=$(sh -c 'echo $$')
for p in $live $dead; do : > "$sw/flatrun.new.$p"; : > "$sw/other.new.$p"; touch -d '2 days ago' "$sw/other.new.$p"; done
: > "$sw/other.new.1.log"; touch -d '2 days ago' "$sw/other.new.1.log"
( export root=$r; . "$r/bin/lib/atomic-build.bash"; ab_sweep "$sw/flatrun" )
kill $live 2>/dev/null; wait $live 2>/dev/null
v=$(cd "$sw" && ls | sed "s/\.$live\$/.LIVE/; s/\.$dead\$/.DEAD/" | LC_ALL=C sort | tr '\n' ' ')
[ "$v" = "flatrun.new.LIVE other.new.1.log other.new.LIVE " ] && ok "a sweep by liveness: a live build's files stay, a dead one's go, a suffix not a PID stays" ||
  bad "a sweep by liveness: left $v(want flatrun.new.LIVE other.new.1.log other.new.LIVE)"
for m in in-place no-lock; do
  v=$(control "$m")
  if grep -q '^bad' <<< "$v"; then ok "the mutant $m caught: $(grep '^bad' <<< "$v" | head -1 | sed 's/^bad //')"
  else bad "the mutant $m not caught: $(tr '\n' ' ' <<< "$v")"; fi
done
[ $fail = 0 ] && echo "atomic-build-test: passed" || echo "atomic-build-test: FAILED"
exit $fail
