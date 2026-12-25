#!/bin/bash
# bin/lib/host.bash reads the seed through ARBACE_SEED_GO, as bin/seed does (GTS120), and by its pin alone (GG1).
# Usage: test/gate/host-seed-test.bash
# Also (queue 655): bin/gate's stage0 pre-step under the heavy lock only when it builds (bin/gate's stage0-heavy block run on a
# fabricated stage 0, kept and not, a fake heavy command that notes itself, a fake build; no real build), its :mem-gib bin/gate's
# stage0_mem_gib, test/gate/steps.edn's.
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/host-seed-test
rm -rf "$T"; mkdir -p "$T"
# the fake root a repository of its own: under the checkout's .tmp/, git's common dir would be the checkout's,
# and GTS82 (a) (arbace_host_exe in a linked worktree) would take it for a linked worktree and refuse
git init -q "$T" || { echo "FAIL git init $T"; exit 1; }
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
mkdir -p "$T/bin/lib"; cp "$here"/bin/lib/*.bash "$T/bin/lib/"
r=$T
a=$(root=$T bash -c '. "$root/bin/lib/host.bash"; arbace_host_arch') # the host's architecture, as host.bash names it
# 12. (queue 655) bin/gate's stage0 pre-step takes the heavy lock only when it builds: bin/gate's block between its
# "stage0-heavy" markers run in a fake root (bin/seed, its library and a fabricated seed and pin: bin/seed --kept answers),
# its stage0 command a fake build that notes its environment, GATE_HEAVY_CMD a fake lock that notes itself and HEAVY_MEM_GIB
s=$TMPDIR/host-seed-test-s0
rm -rf "$s"; git init -q "$s" || { echo "FAIL git init $s"; exit 1; }
mkdir -p "$s/bin/lib" "$s/seed"; cp "$here"/bin/lib/*.bash "$s/bin/lib/"; cp "$here/bin/seed" "$s/bin/"
echo fake-seed > "$s/seed/arbace-seed-go.tar.xz"
(cd "$s/seed" && sha256sum arbace-seed-go.tar.xz > arbace-seed-go.tar.xz.sha256)
cp "$here/seed/goroot.sha256" "$s/seed/"
printf '#!/bin/bash\necho "lock HEAVY_MEM_GIB=${HEAVY_MEM_GIB:-}" >> "%s"\nexec "$@"\n' "$s/lock.log" > "$s/fakelock"; chmod +x "$s/fakelock"
sed -n '/^# --- stage0-heavy begin/,/^# --- stage0-heavy end/p' "$here/bin/gate" > "$s/block.bash"
s0run() {  # s0run CASE [VAR=VALUE...]: the block once, its log in $s/CASE.log, the fake build's environment in $s/logs-CASE/stage0.log
  local c=$1; shift
  : > "$s/lock.log"
  ( for v in $(compgen -e); do case $v in GATE_*|HEAVY_*|ARBACE_HEAVY_*|ARBACE_SEED_*) unset "$v" ;; esac; done
    unset audit_all audit_step step_lane
    root=$s logs=$s/logs-$c start=$(date +%s) status=0; mkdir -p "$logs"; : > "$logs/mem.tsv"
    GATE_HEAVY_CMD=$s/fakelock
    for kv in "$@"; do export "${kv?}"; done
    . "$here/bin/lib/gate-run.bash"
    stage0_cmd=(bash -c 'echo "bin/seed: stage 0 kept: fake held=${ARBACE_HEAVY_HELD:-} mem=${GATE_STEP_MEM_GIB:-} force=${ARBACE_SEED_FORCE:-}"')
    . "$s/block.bash"
  ) > "$s/$c.log" 2>&1
  cp "$s/lock.log" "$s/$c.lock"
}
# not kept (no executable): the lock, at 32 GiB, ARBACE_HEAVY_HELD=1 and the admission inside
s0run build
if [ "$(cat "$s/build.lock")" = "lock HEAVY_MEM_GIB=32" ] && grep -q 'held=1 mem=32' "$s/logs-build/stage0.log" \
   && grep -q 'stage0 builds (bin/seed: .*has no .*/arbace): under the heavy lock' "$s/build.log"; then
  ok "stage0 to build: under GATE_HEAVY_CMD, HEAVY_MEM_GIB 32, ARBACE_HEAVY_HELD=1 inside"
else bad "stage0 to build: lock [$(cat "$s/build.lock")], $(cat "$s/build.log" "$s/logs-build/stage0.log" 2>&1 | tr '\n' ' ')"; fi
# kept (the executable, the seed's digest and the pins line bin/seed --kept names): no lock, nothing held
mkdir -p "$s/target/seed/$a"; printf '#!/bin/bash\n' > "$s/target/seed/$a/arbace"; chmod +x "$s/target/seed/$a/arbace"
cut -d' ' -f1 "$s/seed/arbace-seed-go.tar.xz.sha256" > "$s/target/seed/seed.sha256"
"$s/bin/seed" --kept "$s/target/seed" | sed -n 's/.*built from other pins (none; here: \(.*\))$/\1/p' > "$s/target/seed/pins"
# (and its executable's digest beside them, seed-audit-1223)
digests() { root=$1 bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$root/target/seed" "$(cat "$root/target/seed/pins")" "$1"' d "$a/arbace"; }
digests "$s"
"$s/bin/seed" --kept "$s/target/seed" > "$s/kept.txt" 2>&1 || bad "the fabricated stage 0 is not kept: $(cat "$s/kept.txt")"
s0run kept
if [ ! -s "$s/kept.lock" ] && grep -q 'held= mem= force=$' "$s/logs-kept/stage0.log" && ! grep -q 'stage0 builds' "$s/kept.log"; then
  ok "stage0 kept: no lock, nothing held"
else bad "stage0 kept: lock [$(cat "$s/kept.lock")], $(cat "$s/kept.log" "$s/logs-kept/stage0.log" 2>&1 | tr '\n' ' ')"; fi
# kept by its pins, its executable other bytes than it was made with (bin/lib/seed-go.bash's seed_go_exes_whole, here one that says
# so, seed-audit-1223's in the tree): built again under the lock, ARBACE_SEED_FORCE=1 for the build; whole: kept as above
cp "$s/bin/lib/seed-go.bash" "$s/seed-go.keep"
repin() { rm -f "$s/target/seed/pins"; "$s/bin/seed" --kept "$s/target/seed" | sed -n 's/.*built from other pins (none; here: \(.*\))$/\1/p' > "$s/target/seed/pins"; digests "$s"; } # (the pins hold seed-go.bash's digest, and the executables' digests name the pins line)
printf 'seed_go_exes_whole() { echo "$1/x is not the executable that was made there"; return 1; }\n' >> "$s/bin/lib/seed-go.bash"
repin; s0run damaged
if [ "$(cat "$s/damaged.lock")" = "lock HEAVY_MEM_GIB=32" ] && grep -q 'held=1 mem=32 force=1' "$s/logs-damaged/stage0.log" \
   && grep -q 'stage0 is damaged (.*/x is not the executable that was made there): built again' "$s/damaged.log"; then ok "a damaged stage 0: built again under the lock, forced"
else bad "a damaged stage 0: lock [$(cat "$s/damaged.lock")], $(cat "$s/damaged.log" "$s/logs-damaged/stage0.log" 2>&1 | tr '\n' ' ')"; fi
cp "$s/bin/lib/seed-go.bash" "$s/seed-go.damaged"; cp "$s/seed-go.keep" "$s/bin/lib/seed-go.bash"
printf 'seed_go_exes_whole() { return 0; }\n' >> "$s/bin/lib/seed-go.bash"
repin; s0run whole
if [ ! -s "$s/whole.lock" ] && grep -q 'held= mem= force=$' "$s/logs-whole/stage0.log"; then ok "a whole one: kept, no lock"; else bad "a whole stage 0: $(cat "$s/whole.log" | tr '\n' ' ')"; fi
# the mutant: the digests not asked
cp "$s/seed-go.damaged" "$s/bin/lib/seed-go.bash"; cp "$s/block.bash" "$s/block.keep"
sed -i 's/^elif ! s0_why=.*MUTANT:stage0-whole$/elif false; then/' "$s/block.bash"; repin; s0run mutant
if ! cmp -s "$s/block.bash" "$s/block.keep" && [ ! -s "$s/mutant.lock" ]; then ok "mutant (the digests not asked): a damaged stage 0 is used, which the control above refuses"
else bad "the mutant is not one: $(cat "$s/mutant.log" | tr '\n' ' ')"; fi
cp "$s/block.keep" "$s/block.bash"; cp "$s/seed-go.keep" "$s/bin/lib/seed-go.bash"; repin
# kept, but ARBACE_SEED_FORCE=1 (bin/seed --build builds then): the lock
s0run force ARBACE_SEED_FORCE=1
[ "$(cat "$s/force.lock")" = "lock HEAVY_MEM_GIB=32" ] && grep -q 'held=1 mem=32' "$s/logs-force/stage0.log" \
  && ok "stage0 kept but ARBACE_SEED_FORCE=1: under the lock" || bad "ARBACE_SEED_FORCE=1: lock [$(cat "$s/force.lock")], $(cat "$s/force.log")"
# to build under GATE_HEAVY_CMD=env (the caller holds the lock; --concurrent's lanes): no lock taken again, held inside
rm -f "$s/target/seed/$a/arbace"
s0run held GATE_HEAVY_CMD=env
grep -q 'held=1 mem=32' "$s/logs-held/stage0.log" && [ ! -s "$s/held.lock" ] \
  && ok "stage0 to build under GATE_HEAVY_CMD=env: no lock taken, ARBACE_HEAVY_HELD=1" || bad "GATE_HEAVY_CMD=env: lock [$(cat "$s/held.lock")], $(cat "$s/held.log" "$s/logs-held/stage0.log" 2>&1 | tr '\n' ' ')"
# bin/gate's stage0_mem_gib is test/gate/steps.edn's stage0 :mem-gib (and stage0 is :heavy true there)
m_gate=$(sed -n 's/^stage0_mem_gib=\([0-9]*\)$/\1/p' "$here/bin/gate")
m_tab=$(awk '/\{:name stage0 / {f = 1} f && /\{:name / && !/\{:name stage0 / {exit} f' "$here/test/gate/steps.edn" | sed -n 's/.*:heavy true :mem-gib \([0-9]*\).*/\1/p')
[ -n "$m_gate" ] && [ "$m_gate" = "$m_tab" ] && ok "bin/gate's stage0_mem_gib $m_gate is steps.edn's stage0 :heavy true :mem-gib" \
  || bad "bin/gate's stage0_mem_gib '${m_gate}', steps.edn's stage0 :mem-gib '${m_tab}'"
# 10. the host reads bin/seed's variable, ARBACE_SEED_GO (relative to the checkout like bin/seed's)
mkdir -p "$r/target/seed/$a"; printf '#!/bin/bash\n' > "$r/target/seed/$a/arbace"; chmod +x "$r/target/seed/$a/arbace"
echo abc > "$r/target/seed/seed.sha256"; : > "$r/alt.tar.xz"; echo "abc  alt.tar.xz" > "$r/alt.tar.xz.sha256"
# (of this checkout's Go pin, its executable's digest beside it: seed-audit-1223; the other cases are seed-build-test's)
mkdir -p "$r/seed"; cp "$here/seed/goroot.sha256" "$r/seed/"; echo "abc $(sha256sum < "$r/seed/goroot.sha256" | cut -c1-64) scripts /goroot $a" > "$r/target/seed/pins"; digests "$r"
# without the caller's ARBACE_HOST_EXE (the gate's steps have one): the case is the seed's choice
got=$(env -u ARBACE_HOST_EXE root=$r ARBACE_SEED_GO=alt.tar.xz bash -c ". '$r/bin/lib/host.bash'; arbace_host_exe" 2>&1)
[ "$got" = "$r/target/seed/$a/arbace" ] && ok "host.bash: ARBACE_SEED_GO names the seed" || bad "host.bash gave: $got"
# 11. GG1 (doc/GREAT-GREAT-SURVEY.md §2.2): no archive in the tree, the pin alone names the seed; a stage 0 of it is taken,
# nothing built or fetched
mkdir -p "$r/seed"; echo "abc  arbace-seed-go.tar.xz" > "$r/seed/arbace-seed-go.tar.xz.sha256"
got=$(env -u ARBACE_HOST_EXE -u ARBACE_SEED_GO root=$r bash -c ". '$r/bin/lib/host.bash'; arbace_host_exe" 2>&1)
[ "$got" = "$r/target/seed/$a/arbace" ] && ok "host.bash: the pin alone names the seed (no archive in the tree)" || bad "host.bash with the pin alone gave: $got"

# 13. (small-cures-1222) the writers of a provenance that names javac's tool refuse an absent or stale tool before anything is
# written, by name, with a non-zero status (bin/clojure-tests --java-fixtures update wrote :host "" and exited 0): a fabricated
# checkout, the committed provenance planted
w=$TMPDIR/host-seed-test-javac
rm -rf "$w"; git init -q "$w" || { echo "FAIL git init $w"; exit 1; }
mkdir -p "$w/bin/lib/repr-java" "$w/test/java-fixtures" "$w/jdk/javac"
cp "$here/bin/clojure-tests" "$here/bin/jrt-convert" "$w/bin/"; cp "$here"/bin/lib/*.bash "$w/bin/lib/"
cp "$here"/bin/lib/repr-java/*.bash "$w/bin/lib/repr-java/"
echo committed > "$w/test/java-fixtures/provenance.edn"; echo committed > "$w/jdk/provenance.edn"
printf '#!/bin/sh\n' > "$w/stale-javac"; chmod +x "$w/stale-javac"; echo old-key > "$w/stale-javac.key"
refused() { # refused NAME EXE WHY PROVENANCE CMD...
  local name=$1 exe=$2 why=$3 prov=$4 st=0; shift 4
  (cd "$w" && env -u CLOJURE_SRC -u REPR_JAVA_STALE_OK REPR_JAVA_EXE="$exe" GATE_JAVAC_KEY=new-key \
     GATE_JAVAC_KEY_ROOT="$(cd "$w" && pwd -P)" "$@") > "$w/out" 2>&1 || st=$?
  if [ $st != 0 ] && grep -q "$why" "$w/out" && grep -q 'update: refused' "$w/out" && [ "$(cat "$w/$prov")" = committed ]; then
    ok "$name: refused by name (status $st), $prov left"
  else bad "$name: status $st, $prov $(head -1 "$w/$prov"): $(tail -3 "$w/out" | tr '\n' ' ')"; fi
}
for t in "bin/clojure-tests test/java-fixtures/provenance.edn --java-fixtures update" "bin/jrt-convert jdk/provenance.edn update"; do
  set -- $t; cmd=$1 prov=$2; shift 2
  refused "$cmd update, no javac tool" "$w/none" 'no javac tool executable' "$prov" "$cmd" "$@"
  refused "$cmd update, a stale javac tool" "$w/stale-javac" "not built from the checkout" "$prov" "$cmd" "$@"
done

# 14. (small-cures-1222) a linked worktree with no stage 0 and no ARBACE_HOST_EXE: host.bash says what to export before
# anything runs (bin/jrt overlay goes through it), and the two helpers that name a stage 0 of their own say it too
m=$TMPDIR/host-seed-test-wt
rm -rf "$m"; mkdir -p "$m/main/bin/lib/oi" "$m/main/seed" && git init -q "$m/main" || { echo "FAIL git init $m/main"; exit 1; }
cp "$here"/bin/lib/*.bash "$m/main/bin/lib/"; cp "$here/bin/jrt" "$m/main/bin/"; cp "$here/bin/lib/oi/phrase-native" "$here/bin/lib/oi/ocamlrun" "$m/main/bin/lib/oi/"
printf '#!/bin/sh\necho "bin/seed: fake: not this seed" >&2\nexit 1\n' > "$m/main/bin/seed"; chmod +x "$m/main/bin/seed"
git -C "$m/main" add -A && git -C "$m/main" -c user.name=t -c user.email=t@t.invalid commit -qm t && git -C "$m/main" worktree add -q "$m/wt" 2> "$m/wt.err" \
  || { echo "FAIL the fabricated worktree: $(cat "$m/wt.err")"; exit 1; }
nohost() { (cd "$m/wt" && env -u ARBACE_HOST_EXE -u REPR_GO_EXE -u ARBACE_SEED_BUILD -u ARBACE_SEED_GO -u ARBACE_SEED_PIN -u JRT_WORK "$@") > "$m/o" 2>&1; echo $?; }
st=$(nohost bin/jrt overlay)
[ "$st" != 0 ] && grep -q 'linked worktree with no stage 0' "$m/o" && grep -q 'set ARBACE_HOST_EXE=/path/to/arbace' "$m/o" && [ ! -e "$m/wt/.tmp/jrt/overlay/overlay.json" ] \
  && ok "bin/jrt overlay in a worktree with no stage 0: what to set, before anything is printed" || bad "jrt overlay: status $st, $(tail -4 "$m/o" | tr '\n' ' ')"
for h in "phrase-native $m 1" "ocamlrun ocamlc -warn-help"; do
  set -- $h; n=$1; shift
  st=$(echo | nohost "bin/lib/oi/$n" "$@")
  [ "$st" = 2 ] && grep -q "^$n: no executable .*export ARBACE_HOST_EXE=/path/to/arbace" "$m/o" \
    && ok "$n with no stage 0: what to export" || bad "$n: status $st, $(head -c 300 "$m/o")"
done

# 15. a package of bin/jrt's overlay that does not print leaves no overlay.json and no key (the function itself, its callers' $(...) without
# set -e, and a bin/repr-go that fails): until small-cures-1222's landing the broken overlay was written, keyed and used from then on
o=$m/ovl; mkdir -p "$o/bin"; printf '#!/bin/sh\necho "no such form" >&2\nexit 1\n' > "$o/bin/repr-go"; chmod +x "$o/bin/repr-go"
sed -n '/^make_overlay()/,/^}/p' "$here/bin/jrt" > "$o/fn"
st=0; (cd "$o" && bash -c 'set -euo pipefail; . ./fn; overlay_key() { echo k; }; work=$PWD/w overlay_pkgs="runtime reflect" goroot=/g; ovl=$(make_overlay); echo "went on with $ovl"') > "$o/out" 2>&1 || st=$?
[ -s "$o/fn" ] && [ "$st" != 0 ] && grep -q 'runtime does not print' "$o/out" && [ ! -e "$o/w/overlay/overlay.json" ] && [ ! -e "$o/w/overlay/overlay.key" ] \
  && ok "bin/jrt: a package that does not print keeps no overlay" || bad "bin/jrt's failed overlay: status $st, $(tail -3 "$o/out" | tr '\n' ' '), $(ls "$o/w/overlay" 2>&1 | tr '\n' ' ')"

# 16. host-link-1224: a tool's host (repr/go's, j2g's) is a hard link of the executable, one inode, not a copy of 0.85 GB a worktree;
# another executable in the seed's place (its directory removed and written again, as bin/seed --build does, or renamed over, as go
# build does) leaves the old link's file whole, and running, until the next call links the new one; a copy of a time before is made a link;
# where no link can be, a copy, not written again while it is the executable's; and no tool copies its host by itself
k=$T/link; rm -rf "$k"; mkdir -p "$k/seed" "$k/w"
printf '#!/bin/sh\necho one; read x; echo "one $x"\n' > "$k/seed/arbace"; chmod +x "$k/seed/arbace"
held() { root=$T PATH=$1$PATH bash -c 'set -euo pipefail; . "$root/bin/lib/host.bash"; arbace_host_held "$1" "$2"' - "$k/seed/arbace" "$k/w/h" 2>&1; }
ino() { stat -c %i "$1"; }
held "" && [ "$(ino "$k/w/h/arbace")" = "$(ino "$k/seed/arbace")" ] && ok "a host is the executable's inode" || bad "a host is not the executable's inode"
i=$(ino "$k/w/h/arbace"); mkfifo "$k/in"; "$k/w/h/arbace" < "$k/in" > "$k/out" & lp=$!; exec 7> "$k/in"
rm -rf "$k/seed"; mkdir "$k/seed"; printf '#!/bin/sh\necho two\n' > "$k/seed/arbace"; chmod +x "$k/seed/arbace"
[ "$(ino "$k/w/h/arbace")" = "$i" ] && grep -q 'echo one' "$k/w/h/arbace" && ok "a new seed leaves the old link alone" || bad "a new seed changed the old link"
held "" && [ "$("$k/w/h/arbace")" = two ] && [ "$(ino "$k/w/h/arbace")" = "$(ino "$k/seed/arbace")" ] && ok "the next call links the new seed" || bad "the next call did not link the new seed"
echo on >&7; exec 7>&-; wait $lp; [ "$(tr '\n' ' ' < "$k/out")" = "one one on " ] && ok "a run of the old link ends as it began" || bad "a run of the old link: $(tr '\n' ' ' < "$k/out")"
printf '#!/bin/sh\necho three\n' > "$k/seed/new"; chmod +x "$k/seed/new"; mv -f "$k/seed/new" "$k/seed/arbace"
[ "$("$k/w/h/arbace")" = two ] && held "" && [ "$("$k/w/h/arbace")" = three ] && ok "a rename over the executable: the same" || bad "a rename over the executable"
rm "$k/w/h/arbace"; cp "$k/seed/arbace" "$k/w/h/arbace"; held "" && [ "$(ino "$k/w/h/arbace")" = "$(ino "$k/seed/arbace")" ] && ok "a copy of before made a link" || bad "a copy of before is not made a link"
mkdir -p "$k/noln"; printf '#!/bin/sh\nexit 1\n' > "$k/noln/ln"; chmod +x "$k/noln/ln"; rm "$k/w/h/arbace"
held "$k/noln:" && i=$(ino "$k/w/h/arbace") && [ "$i" != "$(ino "$k/seed/arbace")" ] && cmp -s "$k/w/h/arbace" "$k/seed/arbace" && held "$k/noln:" && [ "$(ino "$k/w/h/arbace")" = "$i" ] \
  && ok "no link possible: a copy, kept at the next call" || bad "no link possible: no copy, or one written again"
[ "$(ls "$k/w/h" | tr '\n' ' ')" = "arbace lock " ] && ok "nothing else left beside it" || bad "left beside it: $(ls "$k/w/h" | tr '\n' ' ')"
l=$(cd "$here" && grep -nE '\bcp [^|;]*"\$(exe|host)" ' bin/j2g bin/lib/repr-go-host.bash bin/repr-go bin/goi bin/jrt)
[ -z "$l" ] && ok "no tool copies its host by itself" || bad "a tool copies its host: $l"

exit $fail
