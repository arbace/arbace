#!/bin/bash
# Go's build cache under a build, and one that isn't ours (2026-12-30, 16:00 UTC: a first command in a fresh clone trimmed the host's cache
# while another checkout's build was in its prepare step, between two go builds):
#   1. bin/arbace-go holds the cache (gocache_held) through a build's every step, in each building mode: beside a step in which no go
#      process runs, a build's trim and the gate's prune both leave it alone; once the build ended both would trim it;
#   2. a bin/seed --build is seen by caches_go_busy, whatever its checkout;
#   3. a fresh clone's first command removes nothing from a cache outside the checkout, and says so when the disk is short; one
#      inside it is trimmed; the gate's rule holds the user's only where git config arbace.trimUserGoCache says so.
# On made-up checkouts, a stub for go and made-up caches under TMPDIR (some MB, left there), never Go's own; ARBACE_GOCACHE_TRIM_DRY=1
# and the prune's --dry-run throughout: nothing is removed even by a tree that fails.
# Usage: test/gate/gocache-held-test.bash   (seconds)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/gocache-held.XXXXXX") || exit 2
export GIT_CEILING_DIRECTORIES=$t ARBACE_GOCACHE_TRIM_DRY=1 ARBACE_GOROOT=$t/goroot HOME=$t/home ARBACE_SEED_OFFLINE=1
# toy numbers: 12 MiB held, 4 MiB free, 8 MiB to leave: a cap of 8 MiB, 4 files over it
export GATE_CACHES_FREE_KIB=4096 ARBACE_GOCACHE_MAX_GIB=1 ARBACE_GOCACHE_FREE_GIB=0.0078125 ARBACE_GOCACHE_MIN_GIB=0
unset ARBACE_GOCACHE_KEEP_MIN GATE_CACHES_GOCACHE GATE_CACHES_GO_BUSY GATE_CACHES_MAIN GATE_CACHES GOCACHE XDG_CACHE_HOME ARBACE_HOST_EXE J2G_GO_EXE ARBACE_VERSION
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
now=$(date +%s)
cache() { local i; mkdir -p "$1"; for i in 01 02 03 04 05 06 07 08 09 10 11 12; do mkdir -p "$1/$i"; head -c 1048576 /dev/zero > "$1/$i/f"; touch -d "@$(( now - 10#$i * 36000 ))" "$1/$i/f"; done; }
mkdir -p "$t/goroot/bin" "$HOME"
printf '#!/bin/bash\n[ "$1 $2" = "env GOCACHE" ] && echo "${GOCACHE:-$HOME/.cache/go-build}"\n' > "$t/goroot/bin/go"; chmod +x "$t/goroot/bin/go"
cache "$HOME/.cache/go-build"; cache "$t/clone/.tmp/go-build"
user=$HOME/.cache/go-build own=$t/clone/.tmp/go-build
r=$t/clone; cp -a "$here/bin" "$here/VERSION" "$r/"; git -C "$r" init -q

# ---- 3. the first command of a fresh clone (it ends without a stage 0: nothing is fetched)
first() { (cd "$r" && env GATE_CACHES_GO_BUSY=0 "$@" bin/arbace-go -e '(+ 1 2)') > "$t/first.out" 2>&1; }
first
grep -q 'would remove' "$t/first.out" && bad "a fresh clone's first command trims the user's cache: $(grep 'would remove' "$t/first.out")" || ok "a fresh clone's first command removes nothing from the user's cache"
grep -qF "$user is not Arbace's own: left alone" "$t/first.out" && ok "... and says that the disk is short" || bad "no line of the short disk: $(head -3 "$t/first.out" | tr '\n' ' ')"
first GATE_CACHES_FREE_KIB=104857600
grep -q 'would remove\|disk is short' "$t/first.out" && bad "a free disk: $(head -2 "$t/first.out")" || ok "a free disk: no line of it"
first GOCACHE="$own"
grep -q 'would remove 4 entries' "$t/first.out" && ok "a cache inside the checkout: trimmed to its cap" || bad "the checkout's own cache: $(head -3 "$t/first.out" | tr '\n' ' ')"

# ---- 1. a build in a step without go: its functions are stubs that wait
sed -i '/^case \${1:-} in$/i\
step() { local s; read -r s < "$root/step"; : > "$s.in"; for _ in $(seq 1 300); do [ -e "$s.go" ] && return 0; sleep 0.1; done; return 1; }\
build() { step && mkdir -p "$dir/$arch" && printf "#!/bin/bash\\n" > "$dir/$arch/arbace" && chmod +x "$dir/$arch/arbace"; }; build_tests() { step; }; build_java() { step; }; build_program() { step; }; fixpoint() { step; }; image() { step; }' "$r/bin/arbace-go"
grep -q '^step() ' "$r/bin/arbace-go" || bad "the stubs are not in bin/arbace-go: its dispatch has another first line"
printf '[\n %s\n]\n' "$(grep -F ':path "{gocache}"' "$here/test/gate/caches.edn" | sed 's/:size 40/:size 1/; s/:free-gib 35/:free-gib 0.0078125/; s/:min-gib 8/:min-gib 0/')" > "$t/table.edn"
export GATE_CACHES_GO_BUSY=0 # (of the host's own go processes nothing here)
prune() { GOCACHE=$1 GATE_CACHES=$t/table.edn bash -c 'root=$1 logs=$2; . "$1/bin/lib/gate-cache.bash"; . "$1/bin/lib/gate-run.bash"; caches_prune --dry-run cheap' x "$here" "$t" 2>&1; }
trim() { GOCACHE=$1 GATE_CACHES_MAIN=$r bash -c 'root=$1; . "$1/bin/lib/gocache.bash"; gocache_trim "$2"' x "$here" "$t/goroot/bin/go" 2>&1; }
n=0
beside() { # beside ARG...: bin/arbace-go ARG... in its step, and both trims beside it
  local st p; n=$((n + 1))
  echo "$t/$n" > "$r/step"
  (cd "$r" && GOCACHE=$own exec bin/arbace-go "$@") > "$t/build.$n" 2>&1 & p=$!
  for _ in $(seq 1 200); do [ -e "$t/$n.in" ] && break; sleep 0.1; done
  [ -e "$t/$n.in" ] || { bad "$1: the build did not reach its step: $(tail -2 "$t/build.$n")"; : > "$t/$n.go"; wait $p; return; }
  trim "$own" > "$t/trim.$n"; prune "$own" > "$t/prune.$n"; : > "$t/$n.go"; wait $p; st=$?
  if [ $st = 0 ] && grep -q 'left alone' "$t/trim.$n" && ! grep -q 'would remove' "$t/trim.$n" && grep -q 'left alone' "$t/prune.$n" && ! grep -q 'would remove [1-9]' "$t/prune.$n"; then
    ok "$1, between two go steps: neither trim touches the cache"
  else bad "$1, between two go steps (status $st): $(grep -h 'would remove' "$t/trim.$n" "$t/prune.$n" | tr '\n' ' ')"; fi
}
beside -e 1; beside --build; beside --build-tests; beside --build-java; beside --build-program x; beside --fixpoint; beside --image
trim "$own" > "$t/trim.after"; prune "$own" > "$t/prune.after"
grep -q 'would remove 4 entries' "$t/trim.after" && ok "no build: a build's trim takes the 4 over the cap" || bad "no build, a build's trim: $(cat "$t/trim.after")"
grep -q 'would remove 4 entries' "$t/prune.after" && ok "no build: the gate's prune does too" || bad "no build, the gate's prune: $(cat "$t/prune.after")"
# (prune asks git config of $here: the made-up clone's is asked here)
prune_at() { GOCACHE=$1 GATE_CACHES=$t/table.edn bash -c 'root=$1 logs=$2; . "$3/bin/lib/gate-cache.bash"; . "$3/bin/lib/gate-run.bash"; caches_prune --dry-run cheap' x "$r" "$t" "$r" 2>&1; }
prune_at "$user" > "$t/prune.user"
! grep -q 'would remove [1-9]' "$t/prune.user" && grep -qF "$user left alone: not Arbace's own" "$t/prune.user" && ok "a clone's gate removes nothing from the user's cache" || bad "the gate's prune of the user's cache: $(cat "$t/prune.user")"
git -C "$r" config arbace.trimUserGoCache true
prune_at "$user" > "$t/prune.user"
grep -q 'would remove 4 entries' "$t/prune.user" && ok "... and trims it where git config arbace.trimUserGoCache says so" || bad "the gate's prune, asked for: $(cat "$t/prune.user")"

# ---- 2. bin/seed by its name
unset GATE_CACHES_GO_BUSY
busy() { bash -c 'root=$1; . "$1/bin/lib/gocache.bash"; caches_go_busy' x "$here"; }
mkdir -p "$t/other/bin"; printf '#!/bin/bash\nread -r _\n' > "$t/other/bin/seed"; chmod +x "$t/other/bin/seed"
if busy; then echo "     (a stage 0 is being built on this host: bin/seed's case is not judged)"
else
  for m in --build --kept; do
    exec {w}> >(exec "$t/other/bin/seed" "$m"); p=$!; sleep 0.3
    if busy; then b=busy; else b=idle; fi
    exec {w}>&-; wait $p
    case $m$b in --buildbusy|--keptidle) ok "bin/seed $m of another checkout: $b" ;; *) bad "bin/seed $m of another checkout: $b" ;; esac
  done
fi
[ $fail = 0 ] && echo "gocache-held-test: ok"
exit $fail
