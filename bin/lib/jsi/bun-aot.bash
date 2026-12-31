# bin/jsi bun check --aot (doc/js/SPEC.md §17.2's JS11.2; queue 663): Bun's own tests at AOT. JS11.1's selection (bun-check.bash's
# plan, the same files, sandbox, mounts, caps and runner rules) run by AOT programs: the units each file's process makes from what
# is known at build (the test file and the tree's files it loads, harness.ts and preload.ts among them, the fixtures, the layer's
# TypeScript, bun:test, the prelude, the glue and the WHATWG classes) built by the Bun driver's js2g (`bun js2g`, js2g's package
# writer, a function's Go its shape's: JS9.4) into programs by slices of files, each program the Bun driver's own command
# (its print's package main as the library aotbun) with the slice's units; each file run as at eval by its slice's program;
# judged by arbace.js.buncheck-aot: each test by its own expect calls as at eval (arbace.js.buncheck's rows), then the AOT rule
# (a file whose processes entered a function of a unit known at build on the machine passes nothing: "interpreted: N functions
# of UNIT"), case for case against the eval record. Sourced by bin/jsi after bun.bash and bun-check.bash.
#
#   bun check --aot [--record] [--only LIST] [--jobs N] [--work DIR] [--judge] [--retrace]
#       --only, --jobs, --record and --judge as eval's (bun-check.bash); the rows against test/js/check-bun-aot.edn, the classes
#       test/js/divergences-bun-aot.edn's then eval's (test/js/divergences-bun.edn's :check-bun entries), the controls eval's
#       corpus-* lines of test/js/controls-bun.txt run by the AOT programs and test/js/controls-bun-aot.txt's (as-interpreted: the
#       subject run with its program's units left on the machine, JSI_BUN_AOT_DISABLE=1, must be refused by the AOT rule)
#
# How a Bun file becomes a program (the units known at build are those the Bun host compiles from a read-only directory mount,
# the layer and its glue: go/arbace/js/bun's aotunits.go):
#   1. the trace: each planned file (and each control) run at eval by the Bun driver as bun check runs it, the host recording
#      every such unit as it compiles it (JSI_BUN_UNITS_LOG, JSI_BUN_UNITS_STORE: its text, goal and language); kept in
#      WORK/trace by its key (the driver's key, the tree, the plan, the controls, the eval record) and reused while the key holds
#      (--retrace: not); a file whose trace fails or misses a row the eval record passes (the host's load) is traced once more;
#   2. the slices: the units more than JSI_BUN_AOT_SHARED files (default 8) load into one shared package, built once; the files
#      in plan order into slices of at most JSI_BUN_AOT_SLICE_OPS ops of their own units (default 400,000), the controls a slice
#      of their own; each slice's units written by `bun js2g` (packages of at most 12,000 emitted ops) and built with the shared
#      package and aotbun into WORK/progs/SLICE (one build at a time, `go build -p 2`, the Bun driver's Go cache);
#   3. the runs: each file by bun-check.bash's bunc_one with its slice's program (JSI_BUN_AOT_COUNTS: each process of the run,
#      children too, appends its AOT counts to the run's counts file).
#
# The work (default .tmp/jsi/bun-aot/check): files.tsv, trace/, slices/, progs/, runs/ID/{report,out,err,status,time,counts},
# controls/, rows.tsv, missing.tsv, summary.edn, times.tsv (each phase's wall); the programs removed after the run
# (JSI_BUN_AOT_KEEP=1: kept). Memory: a build at most JSI_BUN_AOT_P packages at once (2); each run under ulimit -v 4 GiB. Out of every key: bin/lib/jsi/ is the crop's script library.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

bunaot_dir=$root/.tmp/jsi/bun-aot
bunaot_mod=$bunaot_dir/mod

bunaot_usage() { sed -n '11,16p' "$root/bin/lib/jsi/bun-aot.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# bunaot_go OUT SLICE: a slice's program built by TamaGo's go in the programs' module (the Bun driver's Go cache: its packages are
# built there), at most JSI_BUN_AOT_P packages at once (2), under ulimit -v 8 GiB; its wall and peak in WORK/slices/SLICE.build-time
bunaot_go() {
  local goroot ovl; goroot=$(jscorp_goroot); ovl=$(bun_go_overlay) || return 1
  ( ulimit -v 8388608; cd "$bunaot_mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off \
      CGO_ENABLED=0 GOCACHE="${JSI_BUN_GOCACHE:-${GOCACHE:-$bun_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
    exec /usr/bin/time -f '%e %M' -o "$work/slices/$2.build-time" "$goroot/bin/go" build -p "${JSI_BUN_AOT_P:-2}" -trimpath \
      -buildvcs=false "$ovl" -o "$1" "./p/bun-$2/main" )
}

# bunaot_module: the programs' module made again over the Bun driver's print: its packages linked, the driver's package main as
# the library aotbun (its package clause and main renamed)
bunaot_module() {
  local pm=$bun_dir/print/mod d f
  [ -d "$pm/js/bun" ] && [ -d "$pm/jsi/bun" ] || { echo "jsi bun check --aot: no print of the Bun driver at $pm" >&2; return 1; }
  mkdir -p "$bunaot_mod/p"
  printf 'module arbace\n\ngo 1.27\n' > "$bunaot_mod/go.mod"
  for d in "$pm"/*/; do
    d=$(basename "$d"); [ "$d" = jsi ] || [ "$d" = p ] || ln -sfn "$pm/$d" "$bunaot_mod/$d"
  done
  rm -rf "$bunaot_mod/aotbun"; mkdir -p "$bunaot_mod/aotbun"
  for f in "$pm"/jsi/bun/*.go; do
    sed -e '0,/^package main$/s//package aotbun/' -e 's/^func main() {$/func Main() {/' "$f" > "$bunaot_mod/aotbun/$(basename "$f")"
  done
  grep -q '^func Main() {$' "$bunaot_mod"/aotbun/*.go || { echo "jsi bun check --aot: the driver's main not found in its print" >&2; return 1; }
}

# bunaot_main_go SLICE: a slice's program: the units known at build marked so, the shared package and the slice's units, then
# the driver's command (with the driver's //go:debug rsa1024min=0, go/arbace/jsi/bun/godebug.ae: a package main's directive
# is the program's alone)
bunaot_main_go() {
  printf '%s\n' "// An AOT program of Bun's tests (bin/lib/jsi/bun-aot.bash, doc/js/SPEC.md §17.2's JS11.2): the Bun driver with slice $1's units." \
    "//go:debug rsa1024min=0" \
    "package main" "" "import (" "	\"arbace/aotbun\"" "	\"arbace/js/bun\"" "	\"arbace/js/whatwg\"" "" \
    "	_ \"arbace/p/bun-shared/units\"" "	_ \"arbace/p/bun-$1/units\"" ")" "" \
    "func main() {" "	bun.AOTKnownFiles = true" "	whatwg.AOTKnown = true" "	aotbun.Main()" "}"
}

bunaot_phase() { printf '%s\t%s\n' "$1" "$(( $(date -u +%s) - $2 ))" >> "$work/times.tsv"; }

# bunaot_trace_again WORK JOBS: the traced files the host's load cut short (a row the eval record passes failed or not reached: a cap,
# a timer's race) traced once more, few at a time, their units added to the first trace's; WORK/trace/short.txt the files short again,
# which the judge names
bunaot_trace_again() {
  local work=$1 tr=$1/trace j=$(( ($2 + 3) / 4 )) p id
  (cd "$root" && arbace_tool -m arbace.js.buncheck-aot short-traces "$work/files.tsv" "$tr/runs" test/js/check-bun.edn) > "$tr/again.txt" || return 1
  : > "$tr/short.txt"; [ -s "$tr/again.txt" ] || return 0
  echo "jsi bun check --aot: the trace: $(grep -c . "$tr/again.txt") files cut short, traced again $j at a time: $(head -5 "$tr/again.txt" | tr '\n' ' ')"
  export BUNC_EXE BUNC_TREE; export -f bunc_one
  awk '{ id = $0; gsub("/", "_", id); print w "/again/" id "\t" $0 }' w="$tr" "$tr/again.txt" | bunc_longest |
    xargs -d '\n' -P "$j" -n 1 bash -c 'IFS=$'"'"'\t'"'"' read -r o p <<< "$1"; bunc_one "$o" "$p"' bunc-one
  while read -r p; do id=${p//\//_}; [ -f "$tr/again/$id/units.tsv" ] && cat "$tr/again/$id/units.tsv" >> "$tr/runs/$id/units.tsv"; done < "$tr/again.txt"
  (cd "$root" && arbace_tool -m arbace.js.buncheck-aot short-traces "$work/files.tsv" "$tr/again" test/js/check-bun.edn) > "$tr/short.txt" || return 1
  [ ! -s "$tr/short.txt" ] || echo "jsi bun check --aot: the trace: $(grep -c . "$tr/short.txt") files short again (named by the judge): $(head -5 "$tr/short.txt" | tr '\n' ' ')"
}

# bunaot_trace WORK JOBS: step 1, the units each planned file's processes (and each control's) compile from what is known at
# build; reused while its key holds
bunaot_trace() {
  local work=$1 jobs=$2 tr=$1/trace key
  key=$( { bun_key; echo "$BUNC_TREE"; echo "$BUN_TREE_AT"; echo "${BUNC_ENV-FORCE_COLOR=1}"; cat "$work/files.tsv"; sha256sum < "$root/test/js/check-bun.edn"; grep -h '^_[a-z]*/corpus-' "$root/test/js/controls-bun.txt"; } | sha256sum | cut -c1-64)
  if [ -z "$retrace" ] && [ -f "$tr/done" ] && [ "$(cat "$tr/key" 2>/dev/null)" = "$key" ]; then
    echo "jsi bun check --aot: the trace at its key reused ($tr)"; return 0
  fi
  rm -rf "$tr"; mkdir -p "$tr/store"
  echo "jsi bun check --aot: the trace: $(grep -c $'\trun$' "$work/files.tsv") files at eval, $jobs at a time, each unit known at build recorded"
  ( export JSI_BUN_UNITS_STORE=$tr/store JSI_BUN_UNITS_LOG=units.tsv
    cp "$work/files.tsv" "$tr/files.tsv"; cp "$work/expectations.tsv" "$tr/expectations.tsv"
    bunc_run "$tr" "$jobs"
    bunaot_trace_again "$work" "$jobs" || exit 1
    bunc_controls "$tr"; true ) || return 1
  echo "$key" > "$tr/key"; : > "$tr/done"
}

# bunaot_slices WORK: step 2's lists: WORK/slices/shared.tsv and SLICE.tsv (NAME MODE LANG FILE, js2g's), WORK/slices/files.tsv
# (PATH SLICE), from the trace's logs and the units' ops (bun js2g --count)
bunaot_slices() {
  local work=$1 tr=$1/trace s=$1/slices
  rm -rf "$s"; mkdir -p "$s"
  # every log line as FILE-OR-CONTROL<TAB>SHA<TAB>MODE<TAB>LANG<TAB>NAME
  awk -F'\t' '$2 == "run" { id = $1; gsub("/", "_", id); print $1 "\t" id }' "$work/files.tsv" |
    while IFS=$'\t' read -r p id; do [ -f "$tr/runs/$id/units.tsv" ] && sed "s|^|$p\t|" "$tr/runs/$id/units.tsv"; done > "$s/log.tsv"
  for d in "$tr"/controls/*/; do
    [ -f "$d/units.tsv" ] && sed "s|^|@control\t|" "$d/units.tsv"
  done >> "$s/log.tsv"
  # the units, once each (the first name a text was compiled under)
  awk -F'\t' '!seen[$2]++ { print $2 "\t" $3 "\t" $4 "\t" t "/store/" $2 }' t="$tr" "$s/log.tsv" > "$s/units.tsv"
  (ulimit -v 4194304; "$BUNC_EXE" js2g --count "$s/units.tsv") > "$s/ops.tsv" 2> "$s/count.err" ||
    { echo "jsi bun check --aot: bun js2g --count failed: $(head -2 "$s/count.err")" >&2; return 1; }
  awk -F'\t' -v shared="${JSI_BUN_AOT_SHARED:-8}" -v max="${JSI_BUN_AOT_SLICE_OPS:-400000}" -v s="$s" -v t="$tr" '
    FILENAME ~ /ops.tsv$/ { ops[$1] = $2; next }
    { if (!((($1 SUBSEP $2) in pair))) { pair[$1, $2] = 1; nf[$2]++ }
      if (!($2 in name)) { name[$2] = $5; mode[$2] = $3; lang[$2] = $4 }
      if (!($1 in fseen)) { fseen[$1] = 1; files[++n] = $1 }
      line[$1] = line[$1] " " $2 }
    END {
      for (u in nf) if (nf[u] > shared) { sh[u] = 1; print name[u] "\t" mode[u] "\t" lang[u] "\t" t "/store/" u > (s "/shared.tsv") }
      k = 0; cur = ""; tot = 0
      for (i = 1; i <= n; i++) {
        f = files[i]; if (f == "@control") continue
        m = split(line[f], us, " "); add = 0; delete mine
        for (j = 1; j <= m; j++) { u = us[j]; if (u == "" || (u in sh) || (u in mine)) continue; mine[u] = 1
          if (!((k SUBSEP u) in inslice)) add += ops[u] }
        if (cur == "" || (tot + add > max && tot > 0)) { k++; cur = sprintf("s%02d", k); tot = 0 }
        for (u in mine) if (!((k SUBSEP u) in inslice)) { inslice[k, u] = 1; tot += ops[u]
          print name[u] "\t" mode[u] "\t" lang[u] "\t" t "/store/" u > (s "/" cur ".tsv") }
        print f "\t" cur > (s "/files.tsv")
      }
      # the controls: their own units (their subjects added below)
      if ("@control" in line) {
        m = split(line["@control"], us, " ")
        for (j = 1; j <= m; j++) { u = us[j]; if (u == "" || (u in sh) || (("c" SUBSEP u) in inslice)) continue
          inslice["c", u] = 1; print name[u] "\t" mode[u] "\t" lang[u] "\t" t "/store/" u > (s "/controls.tsv") }
      }
    }' "$s/ops.tsv" "$s/log.tsv"
  [ -f "$s/shared.tsv" ] || : > "$s/shared.tsv"
  # the controls' slice holds its subjects' units too
  local subj
  for subj in $(awk '$1 ~ /^_(control|check)\// { print $2 }' "$root/test/js/controls-bun.txt" "$root/test/js/controls-bun-aot.txt" | sort -u); do
    awk -F'\t' -v p="$subj" '$1 == p { print $2 }' "$s/log.tsv"
  done | sort -u | while read -r u; do
    grep -qxF "$u" <(cut -f4 "$s/shared.tsv" | sed 's|.*/||') || awk -F'\t' -v u="$u" '$2 == u { print $5 "\t" $3 "\t" $4 "\t" t "/store/" u; exit }' t="$tr" "$s/log.tsv"
  done >> "$s/controls.tsv"
  [ -f "$s/controls.tsv" ] && sort -u -t$'\t' -k4,4 "$s/controls.tsv" -o "$s/controls.tsv"
  echo "jsi bun check --aot: $(grep -c . "$s/units.tsv") units ($(awk -F'\t' '{ n += $2 } END { print n + 0 }' "$s/ops.tsv") ops), $(grep -c . "$s/shared.tsv") shared, $(ls "$s" | grep -c '^s[0-9]*\.tsv$') slices and the controls'"
}

# bunaot_build_pkg NAME LIST [--whatwg]: LIST's units written by bun js2g into p/bun-NAME/units
bunaot_build_pkg() {
  local name=$1 list=$2 p=$bunaot_mod/p/bun-$1; shift 2
  rm -rf "$p/units"; mkdir -p "$p/units"
  (ulimit -v 4194304; "$BUNC_EXE" js2g "$@" --pkg units --pkg-ops "${JSI_AOT_PKG_OPS:-12000}" --import "arbace/p/bun-$name/units" \
     "$list" "$p/units") > "$work/slices/$name.units" 2> "$work/slices/$name.js2g.err" ||
    { echo "jsi bun check --aot: bun js2g failed on $name: $(head -2 "$work/slices/$name.js2g.err")" >&2; return 1; }
}

# bunaot_build WORK: step 2's programs, one build at a time
bunaot_build() {
  local work=$1 s=$1/slices sl t
  rm -rf "$work/progs" "$bunaot_mod/p"; mkdir -p "$work/progs" "$bunaot_mod/p"
  bunaot_module || return 1
  bunaot_build_pkg shared "$s/shared.tsv" --whatwg || return 1
  for sl in $(ls "$s" | sed -n 's/^\(s[0-9]*\|controls\)\.tsv$/\1/p'); do
    bunaot_build_pkg "$sl" "$s/$sl.tsv" || return 1
    mkdir -p "$bunaot_mod/p/bun-$sl/main"; bunaot_main_go "$sl" > "$bunaot_mod/p/bun-$sl/main/main.go"
    t=$(date -u +%s)
    bunaot_go "$work/progs/$sl" "$sl" > "$s/$sl.build.log" 2>&1 ||
      { echo "jsi bun check --aot: the program $sl did not build: $(head -3 "$s/$sl.build.log" | tr '\n' ' ')" >&2; return 1; }
    echo "jsi bun check --aot: built $sl ($(sed -n 's/^units \(.*\)/\1/p' "$bunaot_mod/p/bun-$sl/units/stats.txt") units, $(sed -n 's/^shapes \(.*\)/\1/p' "$bunaot_mod/p/bun-$sl/units/stats.txt") shapes) in $(( $(date -u +%s) - t )) s"
    rm -rf "$bunaot_mod/p/bun-$sl"
  done
  rm -rf "$bunaot_mod/p"
}

# bunaot_run WORK JOBS: step 3, each planned file run by its slice's program, JOBS at a time
bunaot_run() {
  local work=$1 jobs=$2
  mkdir -p "$work/runs"
  export BUNC_TREE JSI_BUN_AOT_COUNTS=counts
  export -f bunc_one
  awk -F'\t' 'NR == FNR { sl[$1] = $2; next } $2 == "run" { p = $1; id = p; gsub("/", "_", id); print w "/runs/" id "\t" p "\t" w "/progs/" sl[p] }' \
    w="$work" "$work/slices/files.tsv" "$work/files.tsv" |
    bunc_longest |
    xargs -d '\n' -P "$jobs" -n 1 bash -c 'IFS=$'"'"'\t'"'"' read -r o p e <<< "$1"; BUNC_EXE=$e bunc_one "$o" "$p"' bunaot-one
}

# bunaot_controls WORK: eval's corpus-* controls (bun-check.bash's bunc_controls) by the controls' program, then
# test/js/controls-bun-aot.txt's: as-interpreted SUBJECT (the subject run by its slice's program with JSI_BUN_AOT_DISABLE=1)
bunaot_controls() {
  local work=$1 cid subj mode o
  ( export JSI_BUN_AOT_COUNTS=counts BUNC_EXE=$work/progs/controls; bunc_controls "$work" )
  while read -r cid subj mode _; do
    case $cid in _control/*|_check/*) ;; *) continue ;; esac
    o=$work/controls/$(bunc_id "$cid")
    case $mode in
      as-interpreted) ( export JSI_BUN_AOT_COUNTS=counts JSI_BUN_AOT_DISABLE=1 BUNC_EXE=$work/progs/controls; bunc_one "$o" "$subj" ) ;;
      self) ( export JSI_BUN_AOT_COUNTS=counts BUNC_EXE=$work/progs/controls; bunc_one "$o" "$subj" ) ;;
      *) printf '%s\t%s\t%s\tBROKEN: unknown mode\n' "$cid" "$subj" "$mode" >> "$work/controls.tsv"; continue ;;
    esac
    printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$o" >> "$work/controls.tsv"
  done < "$root/test/js/controls-bun-aot.txt"
  controls_listed "jsi bun check --aot" "$root/test/js/controls-bun-aot.txt" ||
    printf '_control/aot-none\t-\t-\tBROKEN: test/js/controls-bun-aot.txt lists no control\n' >> "$work/controls.tsv"
}

bun_aot_main() {
  local record=check work=$bunaot_dir/check jobs=4 only= judge_only= retrace= t0 t
  while [ $# -gt 0 ]; do
    case $1 in
      --aot) ;;
      --record) record=record ;;
      --only) only=$(realpath "$2"); shift ;;
      --jobs) jobs=$2; shift ;;
      --work) work=$(realpath -m "$2"); shift ;;
      --judge) judge_only=1 ;;
      --retrace) retrace=1 ;;
      -h|--help) bunaot_usage ;;
      *) echo "jsi bun check --aot: unknown argument $1" >&2; bunaot_usage ;;
    esac
    shift
  done
  [ -z "$only" ] || [ "$record" = check ] || { echo "jsi bun check --aot: --record records a whole run: no --only" >&2; exit 2; }
  BUNC_TREE=$(bunc_tree); bun_build; BUNC_EXE=$(bun_exe)
  t0=$(date -u +%s)
  if [ -z "$judge_only" ]; then
    # the guard (REVIEW-tools-1217 W3), which keeps WORK/trace, reused at its key; this run's parts removed here
    jsi_work_take "$work" || exit 2
    rm -rf "$work/runs" "$work/controls" "$work/copies" "$work/progs"; : > "$work/times.tsv"
    bunc_plan "$work" "$BUNC_TREE" "$only" || exit 1
    echo "jsi bun check --aot: $(grep -c . "$work/files.tsv") files planned, $(grep -vc $'\trun$' "$work/files.tsv") taken out by expectations.txt; $jobs at a time"
    t=$(date -u +%s); bunaot_trace "$work" "$jobs" || exit 1; bunaot_phase trace "$t"
    t=$(date -u +%s); bunaot_slices "$work" || exit 1; bunaot_build "$work" || exit 1; bunaot_phase build "$t"
    t=$(date -u +%s); bunaot_run "$work" "$jobs"; bunc_caps_check "$work" || exit 1; bunc_early "$work"; bunaot_controls "$work"; bunaot_phase run "$t"
    [ -n "${JSI_BUN_AOT_KEEP:-}" ] || rm -rf "$work/progs"
  else
    [ -f "$work/files.tsv" ] || { echo "jsi bun check --aot: no run in $work to judge" >&2; exit 2; }
  fi
  echo "jsi bun check --aot: done in $(( $(date -u +%s) - t0 )) s ($work)"
  cd "$root"
  arbace_tool -m arbace.js.buncheck-aot "$work" "$BUNC_TREE" test/js/check-bun-aot.edn test/js/divergences-bun-aot.edn \
    test/js/check-bun.edn test/js/divergences-bun.edn "$record" "${only:+only}"
}
