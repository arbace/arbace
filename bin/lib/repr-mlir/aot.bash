# bin/repr-mlir eval --aot, eval m2g: m2g, mliri's AOT level (queue 633, N6, ML10; doc/mlir/MLIRI.md §9, doc/mlir/MLIR-SURVEY.md §8,
# MLS13 (a), the w2g pattern of doc/wasm/WAI.md §9). Sourced by bin/lib/repr-mlir/eval.bash (its mliri_key and mliri_build) with the
# verb's arguments:
#
#   bin/repr-mlir eval --aot [--record] [--only LIST | --essential] [--keep]   (bin/repr-mlir aot ...)
#       each module of the eval programs (test/mlir/mliri-files.txt's, LIST's, or test/mlir/eval-aot-essential.txt's) compiled to Go
#       by m2g (mliridriver m2g: a file of package mliri, its regions' blocks, branches and steps written, every other op its case
#       from the table go/arbace/mliri/m2gcases.ae with its slots made constants) and built with the driver by TamaGo's go into its
#       AOT program (its runs share it), cached by the module's text and mliri's key in the worktrees' shared MAIN/.tmp/mliri-aot (N10); each run run by the
#       program and by the interpreter (eval's driver), the AOT run judged by the test's CHECK lines, required compiled (every region
#       run compiled: MLIRI_AOT_STATS) and equal to eval's (the same verdict, the same stdout digest, the same count of each op
#       name executed, N7: both runs write their MLIRI_AOT_STATS; both runs on the driver's step clock, --step-clock: rtclock and
#       nanoTime read the op count, so a program that prints the time prints alike), against
#       test/mlir/eval-aot-results.edn (--record writes it), every non-pass eval's in eval's classes or in a class of
#       test/mlir/divergences-eval-aot.edn, eval's controls (test/mlir/controls-eval.edn) at the AOT level and m2g's
#       (test/mlir/controls-eval-aot.edn) as they must be; the table checked first (m2g check). Work in .tmp/mliri/aot/work, each
#       build's wall seconds and peak RSS in its builds.tsv; the programs in the worktrees' shared cache, MAIN/.tmp/mliri-aot
#       (N10, below; pruned by test/gate/caches.edn's row, not by a run).
#   bin/repr-mlir eval m2g gen      the case table made from mliri's printed sources (mliridriver m2g-cases: their lines are the ones the
#       driver and the programs are built from) and from mlir/linalg-named-maps.edn (the Linalg YAML ops' cases, N7: their maps and
#       index attributes Go literals, each run only when the run's table, prepare's from the pin's YAML, has the same), and
#       installed: the file read by repr/go in mode :full into go/arbace/mliri/m2gcases.ae
#   bin/repr-mlir eval m2g check    the edn's YAML ops required the pin's YAML's (as the driver reads them), the table made again
#       from mliri's printed sources and the edn and compared with the committed one, entry by entry, then the negative controls of
#       test/mlir/controls-m2g.tsv (a table's entry changed, a mliri source changed, the YAML ops' table changed: each must make
#       the check fail)
#
# Each Go build under MLIRI_AOT_GOMEMLIMIT (default 1500MiB; one build at a time, -p 1).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
aot_dir=$mliri_dir/aot
# The programs' cache (queue 633, N10; doc/mlir/MLIRI.md §13): one for every worktree, the main checkout's .tmp/mliri-aot
# (MLIRI_AOT_SHARED another; found as bin/lib/ci/musl's shared_dir finds the main checkout), KEY/PK a program, KEY aot_key (mliri's
# sources, Go's version, aot_prog's recipe, GOARCH: aot_key_full), PK its module's text and m2g's options under it; the clean
# run's clone keeps its own, .tmp/mliri/aot/progs. Every entry point that sources this file uses it: eval --aot's and the
# synthetic corpus's (bin/repr-mlir synth eval --aot, bin/lib/repr-mlir/synth.bash, whose aot_dir is its own: its module copy and
# work apart). A run holds the cache's .lock shared (aot_begin) while it runs, so the prune (test/gate/caches.edn's row, which
# takes it exclusive) never removes a program a run is about to start; a program is built under its own lock (KEY/PK.lock) into
# a directory of the builder's (PK.new.PID) and published by one rename; a published program is never removed by a run.
aot_shared=1
case $root in */.tmp/gate-clean/*) aot_shared= ;; esac
if [ -n "$aot_shared" ]; then
  aot_cmain=${root%%/.tmp/worktrees/*}
  aot_cache=${MLIRI_AOT_SHARED:-$aot_cmain/.tmp/mliri-aot}
else
  aot_cache=$mliri_dir/aot/progs
fi
aot_progs=   # $aot_cache/$aot_key, set by aot_begin
aot_results=$root/test/mlir/eval-aot-results.edn
aot_classes=$root/test/mlir/divergences-eval-aot.edn
aot_controls=$root/test/mlir/controls-eval-aot.edn
aot_essential=$root/test/mlir/eval-aot-essential.txt
m2g_controls=$root/test/mlir/controls-m2g.tsv

m2g_print=$mliri_dir/print/mod/mliri
m2g_yaml_dir=$aot_dir/yaml

# m2g's Linalg YAML cases' table (queue 633, N7): made from mlir/linalg-named-maps.edn (E1e's table of the pin's
# LinalgNamedStructuredOps.yaml) into $m2g_yaml_dir/m2g-yaml.tsv, and with the pin's sources beside it the run's table from the
# YAML itself (E2's port, prepare's), which must be the same as the driver reads them (mliridriver linalg-yaml)
m2g_yaml() {
  rm -rf "$m2g_yaml_dir"; mkdir -p "$m2g_yaml_dir"
  (cd "$root" && arbace_tool -m arbace.mlir.mliri yaml-tables "$m2g_yaml_dir" "$mlir_test") || return 1
  if [ ! -f "$m2g_yaml_dir/m2g-yaml.pin.tsv" ]; then
    echo "m2g: the YAML ops' table from mlir/linalg-named-maps.edn alone (the pin's YAML not found)"; return 0
  fi
  "$mliri_exe" linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv" > "$m2g_yaml_dir/edn.txt" || return 1
  "$mliri_exe" linalg-yaml "$m2g_yaml_dir/m2g-yaml.pin.tsv" > "$m2g_yaml_dir/pin.txt" || return 1
  if ! cmp -s "$m2g_yaml_dir/edn.txt" "$m2g_yaml_dir/pin.txt"; then
    echo "m2g: the YAML ops of mlir/linalg-named-maps.edn are not the pin's YAML's (bin/repr-mlir linalg-named check-maps):" >&2
    diff "$m2g_yaml_dir/edn.txt" "$m2g_yaml_dir/pin.txt" | head -6 >&2
    return 1
  fi
  echo "m2g: the YAML ops' table: $(grep -c . "$m2g_yaml_dir/m2g-yaml.tsv") ops, mlir/linalg-named-maps.edn's equal to the pin's YAML's"
}

m2g_check() {
  mliri_build
  m2g_yaml || return 1
  "$mliri_exe" m2g-check "$m2g_print" "$m2g_print/m2gcases.go" --linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv"
}

# the check's negative controls: each mutation must make it fail (exit status 1)
m2g_check_controls() {
  local id kind file from to rc bad=0
  while IFS=$'\t' read -r id kind file from to; do
    case $id in ''|'#'*) continue ;; esac
    rc=0
    case $kind in
      table-mutate) "$mliri_exe" m2g-check "$m2g_print" "$m2g_print/m2gcases.go" --linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv" \
                      --mutate-table "$from" "$to" > "$TMPDIR/m2g-control.out" 2>&1 || rc=$? ;;
      source-mutate) "$mliri_exe" m2g-check "$m2g_print" "$m2g_print/m2gcases.go" --linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv" \
                       --mutate-source "$file" "$from" "$to" > "$TMPDIR/m2g-control.out" 2>&1 || rc=$? ;;
      yaml-mutate) "$mliri_exe" m2g-check "$m2g_print" "$m2g_print/m2gcases.go" --linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv" \
                     --mutate-yaml "$from" "$to" > "$TMPDIR/m2g-control.out" 2>&1 || rc=$? ;;
      edn-mutate)
        # the edn's table (mlir/linalg-named-maps.edn's YAML ops) with its first FROM made TO must differ from the pin's YAML's
        local t; t=$(cat "$m2g_yaml_dir/m2g-yaml.tsv")
        [ "${t/"$from"/"$to"}" != "$t" ] || { echo "  control $id: wrong ($kind: \"$from\" not in the table)"; bad=1; continue; }
        printf '%s\n' "${t/"$from"/"$to"}" > "$TMPDIR/m2g-control.tsv"
        "$mliri_exe" linalg-yaml "$TMPDIR/m2g-control.tsv" > "$TMPDIR/m2g-control.txt" || rc=2
        [ "$rc" != 0 ] || cmp -s "$TMPDIR/m2g-control.txt" "$m2g_yaml_dir/pin.txt" || rc=1
        if [ "$rc" = 1 ]; then
          echo "  control $id: ok ($kind: the edn's table no longer the pin's YAML's: $(diff "$TMPDIR/m2g-control.txt" "$m2g_yaml_dir/pin.txt" | grep -c '^<') lines differ)"
        else
          echo "  control $id: wrong ($kind: exit $rc, the tables equal)"; bad=1
        fi
        continue ;;
      *) echo "  control $id: wrong (unknown kind $kind)"; bad=1; continue ;;
    esac
    if [ "$rc" = 1 ]; then
      echo "  control $id: ok ($kind: the check fails: $(grep -c '^  ' "$TMPDIR/m2g-control.out") entries differ)"
    else
      echo "  control $id: wrong ($kind: exit $rc: $(head -1 "$TMPDIR/m2g-control.out"))"; bad=1
    fi
  done < "$m2g_controls"
  controls_listed "m2g" "$m2g_controls" || bad=1
  return $bad
}

m2g_gen() {
  local scr=$aot_dir/gen f
  mliri_build
  rm -rf "$scr"; mkdir -p "$scr"
  cp -r "$mliri_dir/print/mod" "$scr/mod"
  m2g_yaml || return 1
  "$mliri_exe" m2g-cases "$m2g_print" "$scr/mod/mliri/m2gcases.go" --linalg-yaml "$m2g_yaml_dir/m2g-yaml.tsv"
  (cd "$scr/mod" && "$root/bin/repr-go" read --full --goos linux --goarch amd64 --out "$scr/forms" ./mliri) > "$scr/read.log" 2>&1 ||
    { tail -20 "$scr/read.log" >&2; return 1; }
  # the table's file alone (the package's other files read from the print are not their committed forms, which keep their
  # sources' text; the package's summary, go/arbace/mliri.ae, lists m2gcases.go and its two variables already)
  grep -q '"m2gcases.go"' "$root/go/arbace/mliri.ae" || { echo "m2g gen: go/arbace/mliri.ae does not list m2gcases.go" >&2; return 1; }
  cp "$scr/forms/go/arbace/mliri/m2gcases.ae" "$root/go/arbace/mliri/m2gcases.ae"
  mliri_build
  echo "m2g gen: go/arbace/mliri/m2gcases.ae written ($(grep -c '{Init: ' "$m2g_print/m2gcases.go") cases)"
}

# aot_key_full: the cache's key: mliri's (its Go forms, libm's, the driver's, Go's VERSION: mliri_key), aot_prog's recipe (its
# text: the m2g and go build lines) and the architecture built for (go env GOARCH); with -trimpath and -buildvcs=false a key's
# program is the same bytes in every worktree
aot_key_full() {
  { mliri_key; declare -f aot_prog | sha256sum; GOROOT="$goroot" GOTOOLCHAIN=local "$goroot/bin/go" env GOARCH; } | sha256sum | cut -c1-64
}

# aot_begin: a run's start: aot_key and aot_progs set, the cache's .lock held shared until the run's shell exits (the prune
# takes it exclusive, flock -n, and leaves the cache alone while a run holds it)
aot_begin() {
  aot_key=$(aot_key_full)
  aot_progs=$aot_cache/$aot_key
  mkdir -p "$aot_progs"
  exec {aot_lockfd}>>"$aot_cache/.lock"
  flock -s "$aot_lockfd"
}

# aot_hit NAME PK P OPTIONS: a program found in the cache: its use marked (the entry's mtime, the prune's least recently used)
aot_hit() {
  touch -c "$3" 2>"$TMPDIR/aot-touch.err"
  printf '%s\t%s\tcached\t-\t0\t%s\n' "$1" "$2" "$4" >> "$aot_work/builds.tsv"
  echo "$3/prog"
}

# aot_prog NAME [M2G OPTIONS...]: the program of the module gen/NAME.mlir (built unless in the cache), its path on stdout. An
# entry without its program (cut: a build killed before its rename cannot leave one, a prune or a hand can) is a miss: built
# again and put in its place under the entry's lock. A failure stays this worktree's (work/failed/PK).
aot_prog() {
  local name=$1; shift
  local pk p n rc=0 t0 t1 rss lk
  pk=$({ echo "$aot_key"; sha256sum < "$aot_work/gen/$name.mlir"; printf '%s\n' "$@"; } | sha256sum | cut -c1-32)
  p=$aot_progs/$pk
  echo "$pk" >> "$aot_work/progs.used"
  if [ -x "$p/prog" ]; then aot_hit "$name" "$pk" "$p" "$*"; return 0; fi
  [ ! -e "$aot_work/failed/$pk" ] || return 1
  # one builder a program (another worktree may be building it): its lock, then the cache again
  exec {lk}>>"$p.lock"
  flock "$lk"
  if [ -x "$p/prog" ]; then exec {lk}>&-; aot_hit "$name" "$pk" "$p" "$*"; return 0; fi
  n=$p.new.$$
  rm -rf "$n"; mkdir -p "$n"
  echo "$aot_key" > "$n/key"
  if ! "$mliri_exe" m2g "$@" "$aot_work/gen/$name.mlir" "$aot_dir/mod/mliri/zz_m2g.go" > "$n/m2g.txt" 2> "$n/m2g.err"; then
    mkdir -p "$aot_work/failed"; cp "$n/m2g.err" "$aot_work/failed/$pk"; rm -rf "$n"; exec {lk}>&-
    printf '%s\t%s\tm2g\t-\t1\t%s\n' "$name" "$pk" "$*" >> "$aot_work/builds.tsv"
    return 1
  fi
  t0=$(date +%s%N)
  (cd "$aot_dir/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${MLIRI_GOCACHE:-${GOCACHE:-$mliri_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} GOMEMLIMIT=${MLIRI_AOT_GOMEMLIMIT:-1500MiB} &&
     /usr/bin/time -v "$goroot/bin/go" build -p 1 -trimpath -buildvcs=false -o "$n/prog" ./mliridriver/) > "$n/build.log" 2>&1 || rc=$?
  t1=$(date +%s%N)
  rm -f "$aot_dir/mod/mliri/zz_m2g.go"
  rss=$(sed -n 's/.*Maximum resident set size (kbytes): *//p' "$n/build.log")
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$name" "$pk" "$(( (t1 - t0) / 1000000 ))" "${rss:--}" "$rc" "$*" >> "$aot_work/builds.tsv"
  if [ "$rc" != 0 ]; then
    mkdir -p "$aot_work/failed"; grep -v '^	' "$n/build.log" | sed -n 1,20p > "$aot_work/failed/$pk"; rm -rf "$n"; exec {lk}>&-
    return 1
  fi
  # a cut entry (no program: nothing can run it) set aside, then the rename: the one publish; should another builder have
  # published first (a rename onto a directory that holds files fails), its program is used and this one dropped
  if [ -e "$p" ] && [ ! -x "$p/prog" ]; then mv -T "$p" "$p.cut.$$" && rm -rf "$p.cut.$$"; fi
  mv -T "$n" "$p" 2>"$TMPDIR/aot-publish.err" || rm -rf "$n"
  exec {lk}>&-
  [ -x "$p/prog" ] || { mkdir -p "$aot_work/failed"; echo "m2g: $p not published" > "$aot_work/failed/$pk"; return 1; }
  echo "$p/prog"
}

# aot_prune: after a whole run, in the clean run's own cache alone, the other keys' programs; the shared cache is pruned by
# test/gate/caches.edn's row (bin/gate --prune: KEY/PK by its last use, never while a run holds .lock), never by a run, which
# would remove another worktree's programs (another key, or runs this one does not have)
aot_prune() {
  local k
  [ -z "$aot_shared" ] || return 0
  for k in "$aot_cache/"*; do
    [ -d "$k" ] && [ "${k##*/}" != "$aot_key" ] && rm -rf "$k"
  done
  return 0
}

# aot_run B PROG [ARGS...]: a run into aot/B.{out,err,code,stats}
aot_run() {
  local b=$1 prog=$2 rc=0; shift 2
  MLIRI_AOT_STATS=$aot_work/aot/$b.stats timeout "${MLIRI_TIMEOUT:-60}" "$prog" run --step-clock "$@" > "$aot_work/aot/$b.out" 2> "$aot_work/aot/$b.err" || rc=$?
  echo "$rc" > "$aot_work/aot/$b.code"
}

aot_unbuilt() {
  local b=$1 pk=$2
  : > "$aot_work/aot/$b.out"
  { echo "m2g: the program did not build"; cat "$aot_work/failed/$pk" 2>/dev/null; } > "$aot_work/aot/$b.err"
  echo 127 > "$aot_work/aot/$b.code"
}

aot_eval() {
  local record=$1 list=$2 keep=$3 full=$4 id name args b prog rc n
  aot_work=$aot_dir/work
  [ -d "$mlir_test" ] || { echo "repr-mlir eval --aot: $mlir_test missing: bin/repr-mlir corpus src" >&2; return 1; }
  mliri_build
  m2g_check > "$TMPDIR/m2g-check.out" 2>&1 || { cat "$TMPDIR/m2g-check.out" >&2; echo "repr-mlir eval --aot: the case table is not mliri's: bin/repr-mlir eval m2g gen" >&2; return 1; }
  aot_begin
  # the build's module: the printed one (each program adds its m2g file to package mliri)
  if [ "$(cat "$aot_dir/mod.key" 2>"$TMPDIR/aot-key.err")" != "$aot_key" ]; then
    rm -rf "$aot_dir/mod"; mkdir -p "$aot_dir"; cp -r "$mliri_dir/print/mod" "$aot_dir/mod"; echo "$aot_key" > "$aot_dir/mod.key"
  fi
  rm -f "$aot_dir/mod/mliri/zz_m2g.go"
  [ -n "$keep" ] || rm -rf "$aot_work"
  mkdir -p "$aot_work/gen" "$aot_work/out" "$aot_work/aot" "$aot_work/rt"
  : > "$aot_work/builds.tsv"; : > "$aot_work/progs.used"
  grep -v '^#' "$list" | sed '/^$/d' > "$aot_work/files.list"
  (cd "$root" && arbace_tool -m arbace.mlir.mliri prepare "$aot_work/files.list" "$mlir_test" "$aot_work" "$eval_controls" "$aot_controls")
  while IFS=$'\t' read -r id name args; do
    b=$(printf '%s' "$id" | tr '/#:' '___') rc=0
    # shellcheck disable=SC2086
    MLIRI_AOT_STATS=$aot_work/out/$b.stats timeout "${MLIRI_TIMEOUT:-60}" "$mliri_exe" run --step-clock $args "$aot_work/gen/$name.mlir" \
      > "$aot_work/out/$b.out" 2> "$aot_work/out/$b.err" || rc=$?
    echo "$rc" > "$aot_work/out/$b.code"
    # shellcheck disable=SC2086
    if prog=$(aot_prog "$name"); then aot_run "$b" "$prog" $args "$aot_work/gen/$name.mlir"
    else aot_unbuilt "$b" "$(tail -1 "$aot_work/progs.used")"; fi
  done < "$aot_work/runs.tsv"
  # m2g's controls: ID NAME N OPTIONS... ARGS...
  while IFS=$'\t' read -r -a f; do
    id=${f[0]} name=${f[1]} n=${f[2]}
    b=$(printf '%s' "$id" | tr '/#:' '___')
    local opts=("${f[@]:3:$n}") cargs=("${f[@]:$((3 + n))}")
    if [ "${opts[0]}" = --interpreter ]; then aot_run "$b" "$mliri_exe" "${cargs[@]}" "$aot_work/gen/$name.mlir"
    elif prog=$(aot_prog "$name" "${opts[@]}"); then aot_run "$b" "$prog" "${cargs[@]}" "$aot_work/gen/$name.mlir"
    else aot_unbuilt "$b" "$(tail -1 "$aot_work/progs.used")"; fi
  done < "$aot_work/aot-runs.tsv"
  # the builds: their count, wall seconds and peak RSS
  awk -F'\t' '$3 ~ /^[0-9]+$/ {n++; s += $3; if ($3 > mx) mx = $3; if ($4 + 0 > r) r = $4 + 0; if ($5 != 0) f++}
              $3 == "cached" {c++}
              END {printf "mliri eval --aot: %d programs built (%d failed), %d cached; build wall %.1f s in all, %.2f s mean, %.2f s max; peak RSS %d MiB\n",
                   n, f, c, s / 1000, (n ? s / n / 1000 : 0), mx / 1000, r / 1024}' "$aot_work/builds.tsv"
  [ -z "$full" ] || aot_prune
  # the architecture the programs were built for: a row whose digest is per architecture is judged by its entry
  (cd "$root" && MLIRI_AOT_ARCH=$(GOROOT="$goroot" GOTOOLCHAIN=local "$goroot/bin/go" env GOARCH) arbace_tool -m arbace.mlir.mliri judge-aot "$aot_work" "$mlir_test" "$aot_results" "$aot_classes" "$eval_classes" \
     "$eval_controls" "$aot_controls" "$record")
}

[ -z "${aot_library:-}" ] || return 0   # sourced for its functions alone (bin/lib/repr-mlir/synth.bash, track S2)

case ${1:-} in
  m2g)
    case ${2:-} in
      gen) m2g_gen ;;
      check) m2g_check && { echo "m2g check: the negative controls (test/mlir/controls-m2g.tsv):"; m2g_check_controls; } ;;
      *) echo "repr-mlir eval m2g: gen|check" >&2; exit 2 ;;
    esac ;;
  *)
    aot_record= aot_list=$eval_files aot_keep= aot_full=1
    while [ $# -gt 0 ]; do
      case $1 in
        --record) aot_record=record ;;
        --only) aot_list=$2 aot_full=; shift ;;
        --essential) aot_list=$aot_essential aot_full= ;;
        --keep) aot_keep=1 ;;
        *) echo "repr-mlir eval --aot: unknown argument '$1'" >&2; exit 2 ;;
      esac
      shift
    done
    if [ -z "$aot_full" ]; then
      [ -z "$aot_record" ] || { echo "repr-mlir eval --aot: --record writes the whole record: not with --only or --essential" >&2; exit 2; }
      aot_record=partial
    fi
    aot_eval "$aot_record" "$aot_list" "$aot_keep" "$aot_full" ;;
esac
