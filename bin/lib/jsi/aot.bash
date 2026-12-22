# jsi's AOT level (doc/js/SPEC.md §14; JS9.2-JS9.4, queue 663): js2g (go/arbace/js/aot, run by `jsi js2g`) writes the units an
# AOT program knows at build as Go, a Go function a function's shape (JS9.4), which TamaGo's go builds with rt and jsi's runner
# into one program (the machine linked in for the code made at run time). Sourced by bin/jsi with its root, which calls
# jsi_aot_main VERB ARGS... for the verbs js2g and aot-own; corpora.bash, build.bash, tools.bash and check.bash sourced first.
#
#   js2g [OPTIONS] LIST OUT              jsi js2g: LIST's runs' units (run-batch's list) as Go, OUT/units.go (jsi's usage)
#   aot-own [--work DIR]                 JS9.2: jsi's own run cases (test/js/jsi/run/NAME.js, judged by NAME.out as the eval
#                                        level judges them) and QuickJS's four tests (completed, as at eval) built by js2g into
#                                        one program and run, each with no function of a unit known at build entered on the
#                                        machine (interp-static 0), with the own lines of test/js/controls-aot.txt
#                                        (wrong-case: a program whose js.binary calls js.delete's case, its run must fail;
#                                        stale-shape: a unit registered from a text one statement longer, refused at attach,
#                                        must be refused; as-interpreted: the units left on the machine, must be refused;
#                                        missing-shape (JS9.4): a program of the units' table without their shapes, must be
#                                        refused; self: must pass) and its shape lines (JS9.4: shape:NAME, the pair
#                                        test/js/aot/shape/NAME.a.js and NAME.b.js compared by jsi js2g --shape-pair: attrs,
#                                        their keys must differ; no-attrs, the keys without the path attributes, must differ
#                                        too, so a _control/ line's pair, alike but for its path attributes, fails; same, the
#                                        keys must be equal)
#   (check --aot)                        JS9.3, JS9.4: bin/jsi check --aot, jsi_aot_check (check.bash's usage): the eval
#                                        level's plan in slices of programs, the harness files' packages h/h_NAME, the own
#                                        cases by aot-own
#
# The programs' module is .tmp/jsi/aot/mod: jsi's printed module's js tree (bin/jsi build's print, linked) and jsi's command as
# a library (aotjsi: its package clause and main renamed, so each program's main is a few lines and jsi's package is compiled
# once), each program a directory p/NAME with its units' package (the units' table, and its shapes in packages of their own
# of at most JSI_AOT_PKG_OPS emitted ops, default 12,000: a frame-mode function's run of repeated ops written once as a loop,
# its window counted once) and its main; their Go cache .tmp/jsi/aot/gocache, never the gate's. Memory: a build compiles
# JSI_AOT_P packages at once (default 4), each of at most 12,000 emitted ops (about 1.2 GB) or one large shape alone; each run
# under ulimit -v 4 GiB. Out of every key: bin/lib/jsi/ is the crop's script library.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_aot_usage() { sed -n '6,23p' "$root/bin/lib/jsi/aot.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

declare -F jscorp_root >/dev/null || . "$root/bin/lib/repr-js/corpora.bash"
declare -F jsi_build >/dev/null || . "$root/bin/lib/repr-js/build.bash"
declare -F arbace_tool >/dev/null || . "$root/bin/lib/tools.bash"

jsi_aot_dir=$root/.tmp/jsi/aot

# jsi_aot_go ARGS...: TamaGo's go in the AOT module with its own cache
jsi_aot_go() {
  local goroot; goroot=$(jscorp_goroot)
  (cd "$jsi_aot_dir/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}" GOMAXPROCS=${GOMAXPROCS:-4} && "$goroot/bin/go" "$@")
}

# jsi_aot_module: the programs' module made again from bin/jsi build's print (jsi built first when its forms changed), one remake at a
# time under .tmp/jsi/aot/mod.lock (queue 742, the review of 723's L6: two remakes ran rm -rf of js and aotjsi under each other). The
# remake writes aotjsi beside (aotjsi.new) and replaces it, go.mod and the js link, only when they differ: a remake at the same print
# (every remake of a gate's run, jsi's key unchanged) removes nothing under another step's go build. The builds do not hold the lock: a
# shared lock held across each caller's program builds, which call jsi_aot_module again, would deadlock against its exclusive one.
jsi_aot_module() {
  local pm=$jsi_dir/print/mod m=$jsi_aot_dir/mod
  jsi_build
  [ -d "$pm/js" ] && [ -d "$pm/jsi" ] || { echo "jsi aot: no print of jsi's module at $pm" >&2; return 1; }
  mkdir -p "$m" || return 1
  ( flock 9; jsi_aot_module_locked "$pm" "$m" ) 9> "$jsi_aot_dir/mod.lock"
}
jsi_aot_module_locked() {
  local pm=$1 m=$2 f
  [ "$(cat "$m/go.mod" 2>/dev/null)" = "$(printf 'module arbace\n\ngo 1.27')" ] || printf 'module arbace\n\ngo 1.27\n' > "$m/go.mod" || return 1
  if ! [ -L "$m/js" ] || [ "$(readlink "$m/js")" != "$pm/js" ]; then rm -rf "$m/js" && ln -s "$pm/js" "$m/js" || return 1; fi
  # queue 675: musl's libm port, whose pow arbace/js/jsmath calls
  if ! [ -L "$m/libm" ] || [ "$(readlink "$m/libm")" != "$pm/libm" ]; then rm -rf "$m/libm" && ln -s "$pm/libm" "$m/libm" || return 1; fi
  rm -rf "$m/aotjsi.new"; mkdir -p "$m/aotjsi.new" || return 1
  for f in "$pm"/jsi/*.go; do
    sed -e '0,/^package main$/s//package aotjsi/' -e 's/^func main() {$/func Main() {/' "$f" > "$m/aotjsi.new/$(basename "$f")" || return 1
  done
  grep -q '^func Main() {$' "$m"/aotjsi.new/*.go || { echo "jsi aot: jsi's main not found in its print" >&2; rm -rf "$m/aotjsi.new"; return 1; }
  if diff -rq "$m/aotjsi.new" "$m/aotjsi" > /dev/null 2>&1; then rm -rf "$m/aotjsi.new"
  else rm -rf "$m/aotjsi" && mv "$m/aotjsi.new" "$m/aotjsi"; fi
}

# jsi_aot_roots: js2g's --root options, so a unit is named relative to its corpus' root (test262's, QuickJS's, the checkout's)
jsi_aot_roots() { printf -- '--root\n%s\n--root\n%s\n--root\n%s\n' "$(jscorp_root test262)" "$(jscorp_quickjs_root)" "$root"; }

# jsi_aot_main_go NAME [IMPORT...]: the main of the program p/NAME: aotjsi's Main with its units' package and the imports
jsi_aot_main_go() {
  local name=$1 i; shift
  printf 'package main\n\nimport (\n\t"arbace/aotjsi"\n\n\t_ "arbace/p/%s/units"\n' "$name"
  for i in "$@"; do printf '\t_ "%s"\n' "$i"; done
  printf ')\n\nfunc main() { aotjsi.Main() }\n'
}

# jsi_aot_program NAME LIST OUT [JS2G-OPTION...]: LIST's units written by js2g into p/NAME (its harness files with them, from
# test262's harness directory) and built into OUT (an executable); js2g's lines in OUT.units
jsi_aot_program() {
  local name=$1 list=$2 out=$3 p t262 roots; shift 3
  p=$jsi_aot_dir/mod/p/$name
  t262=$(jscorp_root test262)
  mapfile -t roots < <(jsi_aot_roots)
  rm -rf "$p"; mkdir -p "$p/units" "$p/main"
  ( ulimit -v 4194304; "$(jsi_exe)" js2g --pkg units --harness "$t262/harness" "${roots[@]}" "$@" "$list" "$p/units" ) > "$out.units" ||
    { echo "jsi aot: js2g failed on $list" >&2; return 1; }
  jsi_aot_main_go "$name" > "$p/main/main.go"
  jsi_aot_go build -p 2 -trimpath -buildvcs=false -o "$out" "./p/$name/main" ||
    { echo "jsi aot: the program $name did not build" >&2; return 1; }
}

# jsi_aot_own_run PROG NAME [FLAG...]: an own case's run on PROG: pass, or fail with the reason (the output against NAME.out,
# then interp-static)
jsi_aot_own_run() {
  local prog=$1 name=$2 got err st; shift 2
  got=$( (cd "$root" && ulimit -v 4194304 && "$prog" run --zone utc "$@" "test/js/jsi/run/$name.js") 2> "$work/own-$name.err" || true)
  st=$(sed -n 's/^jsi aot: interp-static \([0-9]*\) .*/\1/p' "$work/own-$name.err")
  if [ "$got" != "$(cat "$root/test/js/jsi/run/$name.out")" ]; then
    printf 'fail\tgot %s\n' "$(printf '%s' "$got" | tr '\n\t' '| ' | cut -c1-200)"
  elif [ "${st:-x}" != 0 ]; then printf 'fail\tinterpreted: %s functions of test/js/jsi/run/%s.js\n' "${st:-?}" "$name"
  else printf 'pass\t\n'; fi
}

# jsi_aot_shape_pair NAME MODE: the shape control's pair test/js/aot/shape/NAME.{a,b}.js judged (JS9.4): pass or fail with the
# reason; attrs and no-attrs pass when the keys differ, same when they are equal
jsi_aot_shape_pair() {
  local name=$1 mode=$2 d=$root/test/js/aot/shape flag=() got want
  [ -f "$d/$name.a.js" ] && [ -f "$d/$name.b.js" ] || { printf 'none\tno pair %s\n' "$name"; return; }
  [ "$mode" = no-attrs ] && flag=(--no-attrs)
  want=distinct; [ "$mode" = same ] && want=same
  got=$( cd "$d" && ulimit -v 4194304 && "$(jsi_exe)" js2g --shape-pair "${flag[@]}" "$name.a.js" "$name.b.js" 2>&1) || true
  if [ "${got%%$'\t'*}" = "$want" ]; then printf 'pass\t\n'
  else printf 'fail\tthe keys %s (%s), must be %s\n' "${got%%$'\t'*}" "$(printf '%s' "${got#*$'\t'}" | tr '\n\t' '  ' | cut -c1-120)" "$want"; fi
}

jsi_aot_own() {
  local work=$jsi_aot_dir/own t0 f n q rc=0
  while [ $# -gt 0 ]; do
    case $1 in
      --work) work=$2; shift ;;
      *) jsi_aot_usage ;;
    esac
    shift
  done
  case $work in /*) ;; *) work=$PWD/$work ;; esac
  t0=$(date -u +%s)
  jsi_work_clear "$work" || return 2; mkdir -p "$work"
  jsi_aot_module || return 1
  q=$(jscorp_quickjs_root)
  : > "$work/list.tsv"
  for f in "$root"/test/js/jsi/run/*.js; do printf 'own:%s\traw\t%s\t-\n' "$(basename "$f" .js)" "$f"; done >> "$work/list.tsv"
  for f in test_closure.js test_language.js test_loop.js test_bigint.js; do
    printf 'quickjs:tests/%s\tquickjs\t%s/tests/%s\t-\n' "$f" "$q" "$f"
  done > "$work/qjs.tsv"
  cat "$work/qjs.tsv" >> "$work/list.tsv"
  jsi_aot_program own "$work/list.tsv" "$work/prog" || return 1
  # the own cases, then QuickJS's (run-batch's outcome line: ID OUTCOME MISSING STEPS US FIFTH STATIC DYNAMIC UNIT)
  : > "$work/rows.tsv"
  for f in "$root"/test/js/jsi/run/*.js; do
    n=$(basename "$f" .js)
    printf 'own:%s\t%s\n' "$n" "$(jsi_aot_own_run "$work/prog" "$n")" >> "$work/rows.tsv"
  done
  (ulimit -v 4194304; "$work/prog" run-batch --harness "$(jscorp_root test262)/harness" "$work/qjs.tsv") > "$work/qjs.out" || rc=1
  awk -F'\t' '{ if ($2 != "completed") print $1 "\tfail\t" $2; else if ($7 != 0) print $1 "\tfail\tinterpreted: " $7 " functions of " $9
                else print $1 "\tpass\t" }' "$work/qjs.out" >> "$work/rows.tsv"
  # the controls (test/js/controls-aot.txt's own and shape lines): their programs built apart
  local id subj mode alt held want got ctlbad=0
  : > "$work/controls.tsv"
  while read -r id subj mode; do
    case $subj in own:*|shape:*) ;; *) continue ;; esac
    n=${subj#*:}
    want=pass; case $id in _control/*) want=fail ;; esac
    case $subj:$mode in
      shape:*) got=$(jsi_aot_shape_pair "$n" "$mode") ;;
      *:self) got=$(jsi_aot_own_run "$work/prog" "$n") ;;
      *:as-interpreted) got=$(jsi_aot_own_run "$work/prog" "$n" --aot-disable) ;;
      *:wrong-case)
        [ -x "$work/prog-wrong" ] || jsi_aot_program own-wrong "$work/list.tsv" "$work/prog-wrong" --swap js.binary=js.delete || return 1
        got=$(jsi_aot_own_run "$work/prog-wrong" "$n") ;;
      *:missing-shape)
        # the units' table without a shape (js2g --no-shapes): the units are known at build and none can attach
        [ -x "$work/prog-miss" ] || jsi_aot_program own-miss "$work/list.tsv" "$work/prog-miss" --no-shapes || return 1
        got=$(jsi_aot_own_run "$work/prog-miss" "$n") ;;
      *:stale-shape)
        # the subject's text with an expression statement more (`0;` at its end: a js.const and a completion more in the
        # sloppy script's top level), its unit registered under the original's key
        alt=$work/stale-$n.js
        { cat "$root/test/js/jsi/run/$n.js"; printf '0;\n'; } > "$alt"
        jsi_aot_program own-stale-$n "$work/list.tsv" "$work/prog-stale-$n" --rekey "$root/test/js/jsi/run/$n.js=$alt" || return 1
        got=$(jsi_aot_own_run "$work/prog-stale-$n" "$n") ;;
      *) got=$(printf 'none\tunknown mode %s' "$mode") ;;
    esac
    held=no; [ "${got%%$'\t'*}" = "$want" ] && held=yes
    [ $held = yes ] || ctlbad=$((ctlbad + 1))
    printf '%s\t%s\t%s %s judged %s, must %s\n' "$id" "$held" "$subj" "$mode" "$(printf '%s' "$got" | tr '\t' ' ')" "$want" >> "$work/controls.tsv"
  done < <(grep -v '^#' "$root/test/js/controls-aot.txt" | awk 'NF >= 3')
  local npass nrows
  nrows=$(wc -l < "$work/rows.tsv"); npass=$(awk -F'\t' '$2 == "pass"' "$work/rows.tsv" | wc -l)
  awk -F'\t' '$2 != "pass" { print "jsi aot-own: FAIL " $1 ": " $3 }' "$work/rows.tsv"
  awk -F'\t' '{ print "jsi aot-own: " ($2 == "yes" ? "held" : "BROKEN") " " $1 ": " $3 }' "$work/controls.tsv"
  echo "jsi aot-own: $nrows rows, $npass pass; $(wc -l < "$work/controls.tsv") controls, $ctlbad not as they must be; wall $(( $(date -u +%s) - t0 )) s"
  rm -f "$work"/prog*
  rm -rf "$jsi_aot_dir"/mod/p/own*
  [ "$npass" = "$nrows" ] && [ $ctlbad = 0 ] && [ $rc = 0 ] && [ -s "$work/controls.tsv" ] || { echo "jsi aot-own: FAIL" >&2; return 1; }
  echo "jsi aot-own: ok"
}

jsi_aot_main() {
  local verb=${1:-}; shift || true
  case $verb in
    js2g) jsi_build; exec "$(jsi_exe)" js2g "$@" ;;
    aot-own) jsi_aot_own "$@" ;;
    *) jsi_aot_usage ;;
  esac
}

# jsi_aot_harness T262 NAME...: the harness files' packages (h/h_NAME: each file as a script, sloppy and strict), made again
# when jsi's executable changed (h/key); a program imports those its runs use (js2g --no-harness's harness.txt), so each is
# compiled once into Go's cache
jsi_aot_harness() {
  local t262=$1 h pkg key; shift
  key=$(sha256sum < "$(jsi_exe)" | cut -c1-64)
  if [ "$(cat "$jsi_aot_dir/mod/h/key" 2>/dev/null)" != "$key" ]; then rm -rf "$jsi_aot_dir/mod/h"; mkdir -p "$jsi_aot_dir/mod/h"; echo "$key" > "$jsi_aot_dir/mod/h/key"; fi
  for h in "$@"; do
    pkg=h_$(printf '%s' "$h" | sed 's/[^A-Za-z0-9]/_/g')
    [ -s "$jsi_aot_dir/mod/h/$pkg/units.go" ] && continue
    ( ulimit -v 4194304; "$(jsi_exe)" js2g --script --pkg "$pkg" --root "$t262" "$t262/harness/$h" "$jsi_aot_dir/mod/h/$pkg" ) > /dev/null ||
      { echo "jsi aot: js2g failed on the harness file $h" >&2; return 1; }
  done
}

# jsi_aot_slice_program NAME LIST OUT [JS2G-OPTION...]: LIST's runs' units into p/NAME (JS9.4: the units' table in p/NAME/units,
# their shapes, each once, in packages p/NAME/units/kNNN of at most JSI_AOT_PKG_OPS emitted ops; the harness files apart, their
# packages imported) built into OUT by go build -p JSI_AOT_P; js2g's lines in OUT.units, its counts in OUT.stats
jsi_aot_slice_program() {
  local name=$1 list=$2 out=$3 p t262 h imports=() roots; shift 3
  p=$jsi_aot_dir/mod/p/$name
  t262=$(jscorp_root test262)
  mapfile -t roots < <(jsi_aot_roots)
  rm -rf "$p"; mkdir -p "$p/units" "$p/main"
  ( ulimit -v 4194304; "$(jsi_exe)" js2g --no-harness --pkg units "${roots[@]}" --pkg-ops "${JSI_AOT_PKG_OPS:-12000}" \
      --import "arbace/p/$name/units" "$@" "$list" "$p/units" ) > "$out.units" ||
    { echo "jsi aot: js2g failed on $list" >&2; return 1; }
  cp "$p/units/stats.txt" "$out.stats"
  while IFS= read -r h; do
    [ -n "$h" ] || continue
    [ -s "$jsi_aot_dir/mod/h/h_$(printf '%s' "$h" | sed 's/[^A-Za-z0-9]/_/g')/units.go" ] ||
      { echo "jsi aot: no package for the harness file $h" >&2; return 1; }
    imports+=("arbace/h/h_$(printf '%s' "$h" | sed 's/[^A-Za-z0-9]/_/g')")
  done < "$p/units/harness.txt"
  jsi_aot_main_go "$name" "${imports[@]}" > "$p/main/main.go"
  # a check's builds hold its cache lock shared (jsi_aot_sweep takes it alone)
  local lock=()
  [ -z "${jsi_aot_lock:-}" ] || lock=(flock -s "$jsi_aot_lock")
  command time -v -o "$out.btime" "${lock[@]}" bash -c 'cd "$1" && shift && exec "$@"' _ "$jsi_aot_dir/mod" \
    env GOROOT="$(jscorp_goroot)" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
      GOCACHE="${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}" GOMAXPROCS=${GOMAXPROCS:-4} \
      "$(jscorp_goroot)/bin/go" build -p "${JSI_AOT_P:-4}" -trimpath -buildvcs=false -o "$out" "./p/$name/main" > "$out.blog" 2>&1 ||
    { echo "jsi aot: the program $name did not build: $(head -3 "$out.blog" | tr '\n' ' ')" >&2; return 1; }
}

# jsi_aot_slice_runs WORK I T262: slice I's runs on its program (built: WORK/s/I.prog, else each run's row says it did not
# build), in JSI_AOT_RUNS processes at once (default 4; a part of the slice's lines each, as the eval level's shards, with the
# quiet retry of the runs a stopped process left), WORK/s/I.out; the program and its package removed after
jsi_aot_slice_runs() {
  local work=$1 i=$2 t262=$3 prog line id st cpu=${JSI_CHECK_RUN_CPU:-60} r nr=${JSI_AOT_RUNS:-4} k
  prog=$work/s/$i.prog
  if [ ! -x "$prog" ]; then
    awk -F'\t' '{ print $1 "\taborted: the AOT program did not build\t-\t0\t0\t-\t0\t0\t-" }' "$work/s/$i.tsv" > "$work/s/$i.out"
    rm -rf "$jsi_aot_dir/mod/p/s$i"; return 0
  fi
  awk -F'\t' -v n="$nr" -v b="$work/s/$i.r" '{ print > (b (NR - 1) % n ".tsv") }' "$work/s/$i.tsv"
  for r in $(seq 0 $((nr - 1))); do
    [ -s "$work/s/$i.r$r.tsv" ] || continue
    ( ulimit -v 4194304; ulimit -t "${JSI_CHECK_SHARD_CPU:-1200}"
      command time -v "$prog" run-batch --harness "$t262/harness" "$work/s/$i.r$r.tsv" > "$work/s/$i.r$r.out" 2> "$work/s/$i.r$r.time" ) &
  done
  wait
  cat "$work/s/$i".r*.out > "$work/s/$i.out" 2>/dev/null || : > "$work/s/$i.out"
  cat "$work/s/$i".r*.time > "$work/s/$i.time" 2>/dev/null || true
  awk -F'\t' 'FILENAME == ARGV[1] { done[$1] = 1; next } !($1 in done)' "$work/s/$i.out" "$work/s/$i.tsv" > "$work/s/$i.left"
  k=0
  while IFS= read -r line; do
    id=${line%%$'\t'*}
    printf '%s\n' "$line" > "$work/s/$i.one"
    ARBACE_MEM_GIB=4 limited_cpu "$cpu" $((4 * cpu)) "$prog" run-batch --harness "$t262/harness" "$work/s/$i.one" \
      > "$work/s/$i.oneout" 2>/dev/null && st=0 || st=$?
    if [ $st = 0 ] && [ -s "$work/s/$i.oneout" ]; then cat "$work/s/$i.oneout" >> "$work/s/$i.out"
    else printf '%s\taborted: the run alone, status %s (a CPU limit of %s s, a wall cap or a crash)\t-\t0\t0\t-\t0\t0\t-\n' "$id" "$st" "$cpu" \
           >> "$work/s/$i.out"; fi
    echo "$id" >> "$work/retried.txt"
    k=$((k + 1))
  done < "$work/s/$i.left"
  rm -f "$prog" "$work/s/$i.one" "$work/s/$i.oneout" "$work/s/$i".r*.tsv "$work/s/$i".r*.out "$work/s/$i".r*.time
  rm -rf "$jsi_aot_dir/mod/p/s$i"
}

# jsi_aot_sweep: Go's cache less every entry the slices' builds added (a slice's packages are never built again: kept, they
# grow the cache by about 0.3 GB a slice), the entries the warm build left (WORK/gocache.kept: std, rt, jsi's library, the
# harness files' packages) kept; under the cache lock alone, so no build runs meanwhile
jsi_aot_sweep() {
  local work=$1 gc=${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}
  flock -x "$jsi_aot_lock" sh -c 'cd "$1" && find . -type f | LC_ALL=C sort | LC_ALL=C comm -23 - "$2" | xargs -r rm -f' _ "$gc" "$work/gocache.kept"
}

# jsi_aot_free_kib: the free space of the work's file system, KiB
jsi_aot_free_kib() { df -Pk "$jsi_aot_dir" | awk 'NR == 2 { print $4 }'; }

jsi_aot_check() {
  local record=0 only= essential= work=$jsi_aot_dir/check slice=${JSI_AOT_SLICE:-5000} t262 rc=0 t0 free0 minfree f n q i w
  while [ $# -gt 0 ]; do
    case $1 in
      --aot) ;;
      --record) record=1 ;;
      --only) only=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); shift ;;
      --essential) essential=$root/test/js/essential-aot.txt ;;
      --work) work=$2; shift ;;
      --slice) slice=$2; shift ;;
      *) jsi_check_usage ;;
    esac
    shift
  done
  case $work in /*) ;; *) work=$PWD/$work ;; esac
  [ -z "$only$essential" ] || [ $record = 0 ] || { echo "jsi check --aot: --only and --essential do not record" >&2; return 2; }
  [ -z "$only" ] || [ -z "$essential" ] || { echo "jsi check --aot: --only or --essential, not both" >&2; return 2; }
  [ -z "$essential" ] || [ "$work" != "$jsi_aot_dir/check" ] || work=$jsi_aot_dir/essential
  # the essential subset builds two packages at once (JSI_AOT_P, else 2): its whole process tree under the crops tier's 3 GiB
  # (measured at JS9.6 with an empty Go cache: 2.6 GiB at 2, 3.2 to 3.7 GiB at 4)
  [ -z "$essential" ] || export JSI_AOT_P=${JSI_AOT_P:-2}
  t0=$(date -u +%s)
  mkdir -p "$jsi_aot_dir"
  # the disk: the check needs at most about 3 GiB (two programs at a time, Go's cache); it refuses below 10 GiB free
  free0=$(jsi_aot_free_kib); minfree=$free0
  [ "$free0" -ge $((10 * 1024 * 1024)) ] || { echo "jsi check --aot: $((free0 / 1024 / 1024)) GiB free, 10 needed" >&2; return 1; }
  jsi_aot_module || return 1
  t262=$(jscorp_root test262)
  jsi_work_clear "$work" || return 2; mkdir -p "$work/s"
  jsi_check_plan "$t262" > "$work/plan.tsv"
  if [ -n "$only" ]; then
    awk -F'\t' 'NR == FNR { want[$1] = 1; next } ($3 in want)' "$only" "$work/plan.tsv" > "$work/plan.only" &&
      mv "$work/plan.only" "$work/plan.tsv"
  fi
  # the essential subset (JS9.6): its IDs' runs alone, each listed ID planned (an ID the plan lacks fails the check), one slice
  if [ -n "$essential" ]; then
    grep -v '^#' "$essential" | awk 'NF { print $1 }' | LC_ALL=C sort -u > "$work/essential.txt"
    awk -F'\t' 'NR == FNR { have[$1] = 1; next } !($1 in have) && $1 !~ /^own:/' "$work/plan.tsv" "$work/essential.txt" > "$work/essential.missing"
    if [ -s "$work/essential.missing" ]; then
      echo "jsi check --aot: essential IDs the plan lacks: $(head -5 "$work/essential.missing" | tr '\n' ' ')" >&2; return 1
    fi
    awk -F'\t' 'NR == FNR { want[$1] = 1; next } ($1 in want)' "$work/essential.txt" "$work/plan.tsv" > "$work/plan.only" &&
      mv "$work/plan.only" "$work/plan.tsv"
  fi
  # the harness files every run may evaluate, each a package
  awk -F'\t' '$2 == "run" && $5 != "-" && $5 != "" { n = split($5, x, ","); for (i = 1; i <= n; i++) print x[i] }' "$work/plan.tsv" |
    LC_ALL=C sort -u > "$work/harness.txt"
  printf 'assert.js\nsta.js\ndoneprintHandle.js\n' >> "$work/harness.txt"
  jsi_aot_harness "$t262" $(LC_ALL=C sort -u "$work/harness.txt") || return 1
  # Go's cache: cleaned above JSI_AOT_GOCACHE_GIB (default 4), then warmed by a program of no units that imports every harness
  # package (std, rt, jsi's library and the harness compiled once), its entries the ones each slice's sweep keeps
  local gc_kib h warm=()
  gc_kib=$(du -sk "${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}" 2>/dev/null | cut -f1 || true)
  if [ "${gc_kib:-0}" -gt $(( ${JSI_AOT_GOCACHE_GIB:-4} * 1024 * 1024 )) ]; then jsi_aot_go clean -cache; fi
  jsi_aot_lock=$work/gocache.lock; : > "$jsi_aot_lock"
  : > "$work/warm.tsv"
  for h in $(LC_ALL=C sort -u "$work/harness.txt"); do warm+=("arbace/h/h_$(printf '%s' "$h" | sed 's/[^A-Za-z0-9]/_/g')"); done
  rm -rf "$jsi_aot_dir/mod/p/warm"; mkdir -p "$jsi_aot_dir/mod/p/warm/main"
  ( ulimit -v 4194304; "$(jsi_exe)" js2g --pkg units "$work/warm.tsv" "$jsi_aot_dir/mod/p/warm/units" ) > /dev/null || return 1
  jsi_aot_main_go warm "${warm[@]}" > "$jsi_aot_dir/mod/p/warm/main/main.go"
  jsi_aot_go build -p "${JSI_AOT_P:-4}" -trimpath -buildvcs=false -o "$work/warm.prog" ./p/warm/main || { echo "jsi check --aot: the warm build failed" >&2; return 1; }
  rm -rf "$work/warm.prog" "$jsi_aot_dir/mod/p/warm"
  (cd "${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}" && find . -type f | LC_ALL=C sort) > "$work/gocache.kept"
  # the runs in slices of SLICE (default 5,000; JS9.4), in the plan's order (a directory's files together): each slice one
  # program holding the shapes its runs need, each written once (js2g's packages of at most JSI_AOT_PKG_OPS emitted ops, compiled
  # JSI_AOT_P at once); one build at a time, a slice's runs while the next slice builds
  awk -F'\t' -v R="$t262" '$2 == "run" { print $1 "\t" $4 "\t" ($3 ~ /^\// ? $3 : R "/" $3) "\t" $5 }' "$work/plan.tsv" > "$work/runs.tsv"
  awk -v n="$slice" -v w="$work/s" '{ print > (w "/" sprintf("%05d", int((NR - 1) / n)) ".tsv") }' "$work/runs.tsv"
  local slices nsl runpid=
  slices=$(cd "$work/s" && ls *.tsv 2>/dev/null | sed 's/\.tsv$//')
  nsl=$(printf '%s\n' $slices | grep -c . || true)
  : > "$work/retried.txt"
  for i in $slices; do
    date -u +%s > "$work/s/$i.bstart"
    jsi_aot_slice_program "s$i" "$work/s/$i.tsv" "$work/s/$i.prog" || { rm -f "$work/s/$i.prog"; echo "s$i" >> "$work/unbuilt.txt"; }
    date -u +%s > "$work/s/$i.bend"
    jsi_aot_sweep "$work"
    jsi_aot_free_kib >> "$work/free.txt"
    [ -z "$runpid" ] || wait "$runpid"
    jsi_aot_slice_runs "$work" "$i" "$t262" &
    runpid=$!
  done
  [ -z "$runpid" ] || wait "$runpid"
  jsi_aot_sweep "$work"
  minfree=$( { cat "$work"/free.txt 2>/dev/null; echo "$free0"; } | sort -n | awk 'NR == 1')
  cat "$work"/s/*.out 2>/dev/null | LC_ALL=C sort > "$work/out.tsv"
  [ -s "$work/retried.txt" ] && echo "jsi check --aot: $(wc -l < "$work/retried.txt") run(s) retried alone" >&2
  [ -s "$work/unbuilt.txt" ] && { echo "jsi check --aot: slice(s) that did not build: $(tr '\n' ' ' < "$work/unbuilt.txt")" >&2; rc=1; }
  # the controls: eval's (test/js/controls-aot.txt's lines of eval's modes), as-interpreted on their own program, and
  # missing-shape (JS9.4) on a program of their units' table without a shape
  jsi_check_ctl_runs "$work" "$t262" "$root/test/js/controls-aot.txt"
  local cm
  for cm in as-interpreted missing-shape; do
    awk -v m="$cm" '!/^#/ && NF >= 3 && $3 == m && $2 !~ /^(own|shape):/ { print $1 "\t" $2 }' "$root/test/js/controls-aot.txt" |
      while IFS=$'\t' read -r cid subj; do
        awk -F'\t' -v s="$subj" -v c="$cid" -v R="$t262" -v OFS='\t' '$1 == s { print c, $4, ($3 ~ /^\// ? $3 : R "/" $3), $5 }' "$work/plan.tsv"
      done > "$work/ctl-$cm.tsv"
  done
  : > "$work/ctl-out.tsv"
  if [ -s "$work/ctl-runs.tsv" ] || [ -s "$work/ctl-as-interpreted.tsv" ]; then
    cat "$work/ctl-runs.tsv" "$work/ctl-as-interpreted.tsv" > "$work/ctl-all.tsv"
    if jsi_aot_slice_program ctl "$work/ctl-all.tsv" "$work/ctl.prog"; then
      [ -s "$work/ctl-runs.tsv" ] && { (ulimit -v 4194304; "$work/ctl.prog" run-batch --harness "$t262/harness" "$work/ctl-runs.tsv") >> "$work/ctl-out.tsv" || rc=1; }
      [ -s "$work/ctl-as-interpreted.tsv" ] && { (ulimit -v 4194304; "$work/ctl.prog" run-batch --aot-disable --harness "$t262/harness" "$work/ctl-as-interpreted.tsv") >> "$work/ctl-out.tsv" || rc=1; }
    else rc=1; fi
    rm -f "$work/ctl.prog"; rm -rf "$jsi_aot_dir/mod/p/ctl"
  fi
  if [ -s "$work/ctl-missing-shape.tsv" ]; then
    if jsi_aot_slice_program ctlmiss "$work/ctl-missing-shape.tsv" "$work/ctlmiss.prog" --no-shapes; then
      (ulimit -v 4194304; "$work/ctlmiss.prog" run-batch --harness "$t262/harness" "$work/ctl-missing-shape.tsv") >> "$work/ctl-out.tsv" || rc=1
    else rc=1; fi
    rm -f "$work/ctlmiss.prog"; rm -rf "$jsi_aot_dir/mod/p/ctlmiss"
  fi
  # jsi's own run cases on their program, with the own and shape controls (aot-own's)
  jsi_aot_own --work "$work/own" > "$work/own.log" 2>&1 || true
  awk -F'\t' '{ print $1 "\t" $2 "\t" $3 }' "$work/own/rows.tsv" > "$work/own.tsv" 2>/dev/null
  awk -F'\t' '$1 ~ /^own:/' "$work/own.tsv" > "$work/own.only" && mv "$work/own.only" "$work/own.tsv"
  awk -F'\t' '{ print $1 "\t" $2 "\t" $3 }' "$work/own/controls.tsv" > "$work/aot-ctl.tsv" 2>/dev/null
  [ -s "$work/own.tsv" ] || { echo "jsi check --aot: the own cases did not run (see $work/own.log)" >&2; rc=1; }
  # the judgment on stage 0
  local mode=check
  [ $record = 1 ] && mode=record
  [ -n "$only" ] && mode=only
  [ -n "$essential" ] && mode=essential
  (cd "$root" && ulimit -v 4194304 && GOMEMLIMIT=1500MiB arbace_tool -m arbace.js.check aot "$work" test/js/controls-aot.txt \
     test/js/divergences-aot.edn test/js/check-aot.edn "$mode" "$(echo $jsi_check_excluded)" "$(echo $jsi_check_builtins)") > "$work/judge.log" 2>&1 || rc=1
  # Go's cache trimmed: the slices' packages are never used again (JSI_AOT_GOCACHE_GIB, default 4: above it the cache is
  # cleaned, the next check compiling rt and jsi's library again)
  gc_kib=$(du -sk "${JSI_AOT_GOCACHE:-$jsi_aot_dir/gocache}" 2>/dev/null | cut -f1 || true)
  if [ "${gc_kib:-0}" -gt $(( ${JSI_AOT_GOCACHE_GIB:-4} * 1024 * 1024 )) ]; then jsi_aot_go clean -cache; fi
  local runs us peak bpeak dyn bwall shapes sops eops funcs
  runs=$(wc -l < "$work/out.tsv")
  us=$(awk -F'\t' '{ s += $5 } END { print s + 0 }' "$work/out.tsv")
  dyn=$(awk -F'\t' '$8 > 0 { n++; s += $8 } END { print n + 0 " runs, " s + 0 " functions" }' "$work/out.tsv")
  peak=$(grep -h 'Maximum resident' "$work"/s/*.time 2>/dev/null | awk '{ if ($NF > m) m = $NF } END { print m + 0 }')
  bpeak=$(grep -h 'Maximum resident' "$work"/s/*.btime 2>/dev/null | awk '{ if ($NF > m) m = $NF } END { print m + 0 }')
  bwall=$(for i in $slices; do echo $(( $(cat "$work/s/$i.bend") - $(cat "$work/s/$i.bstart") )); done | awk '{ s += $1 } END { print s + 0 }')
  funcs=$(cat "$work"/s/*.stats 2>/dev/null | awk '$1 == "funcs" { s += $2 } END { print s + 0 }')
  shapes=$(cat "$work"/s/*.stats 2>/dev/null | awk '$1 == "shapes" { s += $2 } END { print s + 0 }')
  sops=$(cat "$work"/s/*.stats 2>/dev/null | awk '$1 == "shape-ops" { s += $2 } END { print s + 0 }')
  eops=$(cat "$work"/s/*.stats 2>/dev/null | awk '$1 == "emitted-ops" { s += $2 } END { print s + 0 }')
  { cat "$work/judge.log"
    echo "slices $nsl of at most $slice runs: $funcs functions, $shapes shapes written ($sops ops, $eops emitted), the builds ${bwall} s of wall"
    echo "runs $runs, the programs' time ${us} us summed ($(( runs > 0 ? us / runs : 0 )) us a run)"
    echo "interp-dynamic: $dyn (eval's code, Function's bodies, \$262.evalScript's, made at run time)"
    echo "peak RSS: a run ${peak} KiB, a slice's build ${bpeak} KiB"
    echo "disk: $(( (free0 - minfree) / 1024 )) MiB at most beside the start ($(( minfree / 1024 / 1024 )) GiB free at least); Go's cache $(( ${gc_kib:-0} / 1024 )) MiB after the slices"
    echo "wall $(( $(date -u +%s) - t0 )) s"
  } > "$work/summary.txt"
  cat "$work/summary.txt"
  [ $rc = 0 ] || { echo "jsi check --aot: FAIL (the work: $work)" >&2; return 1; }
  echo "jsi check --aot: ok"
}
