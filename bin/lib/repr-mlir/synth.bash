# bin/repr-mlir synth: MLIR's synthetic corpus (ML8's last deliverable; doc/mlir/SYNTH.md, doc/mlir/MLIR-SURVEY.md §7.5, "The cases").
# Sourced by bin/repr-mlir with the verb's arguments:
#
#   bin/repr-mlir synth gen [--check]     the corpus test/mlir/synth/FAMILY/*.mlir written by its generator (arbace.mlir.synth on the
#       tools' host: every program's CHECK lines computed from the ops' definitions at llvmorg-23.1.5, not from a run); --check:
#       written into .tmp/mlir-synth/gen and compared with the committed corpus byte for byte, nothing written in the tree
#   bin/repr-mlir synth eval [--record]   every program read by repr/mlir, its generic print run by mliri's light driver (as
#       bin/repr-mlir eval runs the Integration programs: arbace.mlir.mliri's prepare, `mliridriver run`), judged by its CHECK lines
#       (arbace.filecheck, --match-full-lines) and its exit status, against test/mlir/synth-results.edn (--record writes it), every
#       non-pass in a class of test/mlir/divergences-synth.edn, the negative controls of test/mlir/controls-synth.edn as they must be
#       (the broken rules' corpora generated into the work directory); work in .tmp/mlir-synth/eval; --only LIST (paths under
#       test/mlir/synth a line): those programs alone, compared row by row, only the controls whose subject ran
#   bin/repr-mlir synth eval --aot [--record] [--only LIST]   the AOT level (m2g, ML10, N6's harness: bin/lib/repr-mlir/aot.bash's
#       functions, sourced with aot_library set): each program's module compiled by m2g and built with the driver by TamaGo's go (one
#       build a module, cached by its text and mliri's key in the worktrees' shared cache, MAIN/.tmp/mliri-aot, beside eval's: aot.bash, N10), each run
#       run by its AOT program and by the interpreter beside it (--step-clock both), the AOT run judged by its CHECK lines, required
#       compiled and equal to the interpreter's (verdict and stdout digest), against test/mlir/synth-aot-results.edn (--record writes
#       it; LIST, paths under test/mlir/synth a line, a partial run compared row by row), every non-pass in a class of
#       test/mlir/divergences-synth-aot.edn or, failing as eval does, of test/mlir/divergences-synth.edn, the controls of
#       test/mlir/controls-synth-aot.edn as they must be; work in .tmp/mliri/aot-synth/work
#
# The driver: bin/repr-mlir eval build's (MLIRI_EXE names another).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
set -euo pipefail
synth_dir=$root/test/mlir/synth
synth_results=$root/test/mlir/synth-results.edn
synth_classes=$root/test/mlir/divergences-synth.edn
synth_controls=$root/test/mlir/controls-synth.edn
synth_work=$root/.tmp/mlir-synth

synth_gen() {
  local out
  if [ "${1:-}" = check ]; then
    out=$synth_work/gen
    rm -rf "$out"; mkdir -p "$out"
    (cd "$root" && arbace_tool -m arbace.mlir.synth gen "$out")
    if diff -r -q "$synth_dir" "$out" > "$synth_work/gen.diff" 2>&1; then
      echo "synth gen --check: the committed corpus is the generator's, byte for byte ($(wc -l < "$out/files.txt") programs)"
    else
      echo "synth gen --check: the committed corpus differs from the generator's ($(wc -l < "$synth_work/gen.diff") files):" >&2
      head -20 "$synth_work/gen.diff" >&2
      return 1
    fi
  else
    # the families' directories and the list made afresh
    find "$synth_dir" -mindepth 1 -maxdepth 1 \( -type d -o -name files.txt \) -exec rm -rf {} + 2>/dev/null || true
    mkdir -p "$synth_dir"
    (cd "$root" && arbace_tool -m arbace.mlir.synth gen "$synth_dir")
  fi
}

synth_eval() {
  local record=$1 only=$2 work=$synth_work/eval exe id name args rule
  exe=$("$root/bin/repr-mlir" eval build)
  rm -rf "$work"; mkdir -p "$work/gen" "$work/out" "$work/broken"
  if [ -n "$only" ]; then
    grep -v '^#' "$only" | sed '/^$/d; s|^|@test/mlir/synth/|' > "$work/files.list"
    record=partial
  else
    (cd "$root" && arbace_tool -m arbace.mlir.synth list "$synth_dir" "$work/files.list")
  fi
  # read by repr/mlir, the generic prints and the runs planned by mliri's harness (no Integration source: the programs are the
  # checkout's, `@test/mlir/synth/...`; no controls of mliri's)
  (cd "$root" && arbace_tool -m arbace.mlir.mliri prepare "$work/files.list" "$work/no-src" "$work" "$work/no-controls.edn")
  while IFS=$'\t' read -r id name args; do
    local b=$work/out/$(printf '%s' "$id" | tr '/#:' '___') rc=0
    # shellcheck disable=SC2086
    timeout "${MLIRI_TIMEOUT:-60}" "$exe" run $args "$work/gen/$name.mlir" < /dev/null > "$b.out" 2> "$b.err" || rc=$?
    echo "$rc" > "$b.code"
  done < "$work/runs.tsv"
  # the negative controls' broken generator rules
  [ "$record" = partial ] ||
  for rule in $(sed -n 's/.*:kind :broken-rule.*:rule :\([a-z0-9-]*\).*/\1/p' "$synth_controls" | sort -u); do
    (cd "$root" && arbace_tool -m arbace.mlir.synth broken "$rule" "$work/broken/$rule") > "$work/broken/$rule.log"
  done
  (cd "$root" && arbace_tool -m arbace.mlir.synth judge "$work" "$synth_results" "$synth_classes" "$synth_controls" "$record")
}

synth_aot() {
  local record=$1 only=$2 full=1 id name args b prog n p
  local synth_aot_results=$root/test/mlir/synth-aot-results.edn synth_aot_classes=$root/test/mlir/divergences-synth-aot.edn
  local synth_aot_controls=$root/test/mlir/controls-synth-aot.edn
  # N6's harness: eval.bash's mliri_build, mliri_key, and aot.bash's m2g_check, aot_prog, aot_run, aot_unbuilt (its dispatch skipped)
  aot_library=1
  . "$root/bin/lib/repr-mlir/eval.bash" --aot
  aot_dir=$mliri_dir/aot-synth
  m2g_yaml_dir=$aot_dir/yaml   # m2g_check's YAML ops' table (N7's m2g_yaml) beside the synthetic programs, not eval's
  aot_work=$aot_dir/work
  mliri_build
  m2g_check > "$TMPDIR/m2g-check.out" 2>&1 || { cat "$TMPDIR/m2g-check.out" >&2; echo "repr-mlir synth eval --aot: the case table is not mliri's: bin/repr-mlir eval m2g gen" >&2; return 1; }
  aot_begin
  if [ "$(cat "$aot_dir/mod.key" 2>"$TMPDIR/aot-synth-key.err")" != "$aot_key" ]; then
    rm -rf "$aot_dir/mod"; mkdir -p "$aot_dir"; cp -r "$mliri_dir/print/mod" "$aot_dir/mod"; echo "$aot_key" > "$aot_dir/mod.key"
  fi
  rm -f "$aot_dir/mod/mliri/zz_m2g.go"
  rm -rf "$aot_work"; mkdir -p "$aot_work/gen" "$aot_work/out" "$aot_work/aot"
  : > "$aot_work/builds.tsv"; : > "$aot_work/progs.used"
  if [ -n "$only" ]; then
    full=
    grep -v '^#' "$only" | sed '/^$/d; s|^|@test/mlir/synth/|' > "$aot_work/files.list"
  else
    (cd "$root" && arbace_tool -m arbace.mlir.synth list "$synth_dir" "$aot_work/files.list")
  fi
  # m2g's controls in mliri's form (their subjects the runs' ids) for its prepare, which plans their programs' runs
  (cd "$root" && arbace_tool -m arbace.mlir.synth aot-controls "$synth_aot_controls" "$aot_work/controls-m2g.edn")
  (cd "$root" && arbace_tool -m arbace.mlir.mliri prepare "$aot_work/files.list" "$aot_work/no-src" "$aot_work" \
     "$aot_work/no-controls.edn" "$aot_work/controls-m2g.edn")
  # every build and run under a hard bound of its address space (SYNTH_AOT_VMEM_GIB, default 3: the queue's 3 GiB a process), and
  # no module above SYNTH_AOT_MAX_OPS ops built (default 900: go's compile of one region grows faster than its size; the
  # generator keeps every program below it)
  (
  ulimit -v $(( ${SYNTH_AOT_VMEM_GIB:-3} * 1048576 ))
  while IFS=$'\t' read -r id name args; do
    b=$(printf '%s' "$id" | tr '/#:' '___') rc=0
    # shellcheck disable=SC2086
    # the interpreter's run writes its MLIRI_AOT_STATS too (N7: each op name's count compared with the AOT run's)
    MLIRI_AOT_STATS=$aot_work/out/$b.stats timeout "${MLIRI_TIMEOUT:-60}" "$mliri_exe" run --step-clock $args "$aot_work/gen/$name.mlir" < /dev/null \
      > "$aot_work/out/$b.out" 2> "$aot_work/out/$b.err" || rc=$?
    echo "$rc" > "$aot_work/out/$b.code"
    nops=$(grep -c '^ *\(%[^ ]* = \)\?"' "$aot_work/gen/$name.mlir" || true)
    if [ "$nops" -gt "${SYNTH_AOT_MAX_OPS:-900}" ]; then
      : > "$aot_work/aot/$b.out"; echo 127 > "$aot_work/aot/$b.code"
      echo "synth: not built: $nops ops, above the bound of ${SYNTH_AOT_MAX_OPS:-900} a module (split the program)" > "$aot_work/aot/$b.err"
      printf '%s\t-\ttoo-large\t-\t1\t%s ops\n' "$name" "$nops" >> "$aot_work/builds.tsv"
      continue
    fi
    # shellcheck disable=SC2086
    if prog=$(aot_prog "$name"); then aot_run "$b" "$prog" $args "$aot_work/gen/$name.mlir" < /dev/null
    else aot_unbuilt "$b" "$(tail -1 "$aot_work/progs.used")"; fi
  done < "$aot_work/runs.tsv"
  # m2g's controls: ID NAME N OPTIONS... ARGS...
  while IFS=$'\t' read -r -a f; do
    id=${f[0]} name=${f[1]} n=${f[2]}
    b=$(printf '%s' "$id" | tr '/#:' '___')
    local opts=("${f[@]:3:$n}") cargs=("${f[@]:$((3 + n))}")
    if [ "${opts[0]}" = --interpreter ]; then aot_run "$b" "$mliri_exe" "${cargs[@]}" "$aot_work/gen/$name.mlir" < /dev/null
    elif prog=$(aot_prog "$name" "${opts[@]}"); then aot_run "$b" "$prog" "${cargs[@]}" "$aot_work/gen/$name.mlir" < /dev/null
    else aot_unbuilt "$b" "$(tail -1 "$aot_work/progs.used")"; fi
  done < "$aot_work/aot-runs.tsv"
  )
  awk -F'\t' '$3 ~ /^[0-9]+$/ {n++; s += $3; if ($3 > mx) mx = $3; if ($4 + 0 > r) r = $4 + 0; if ($5 != 0) f++}
              $3 == "cached" {c++} $3 == "too-large" {t++}
              END {printf "synth eval --aot: %d programs built (%d failed), %d cached, %d too large; build wall %.1f s in all, %.2f s mean, %.2f s max; peak RSS %d MiB\n",
                   n, f, c, t, s / 1000, (n ? s / n / 1000 : 0), mx / 1000, r / 1024}' "$aot_work/builds.tsv"
  # the programs are aot.bash's cache's (the worktrees' shared one, eval's beside them; N8, DECISION 633-N8 (f), N10): pruned
  # by test/gate/caches.edn's row, aot_prune only in the clean run's own
  [ -z "$full" ] || aot_prune
  local mode=compare
  [ -z "$record" ] || mode=record
  [ -n "$full" ] || mode=partial
  (cd "$root" && arbace_tool -m arbace.mlir.synth judge-aot "$aot_work" "$synth_aot_results" "$synth_aot_classes" "$synth_classes" \
     "$synth_aot_controls" "$mode")
}

case ${1:-} in
  gen)
    shift
    case ${1:-} in
      --check) synth_gen check ;;
      "") synth_gen ;;
      *) echo "repr-mlir synth gen: unknown argument '$1'" >&2; exit 2 ;;
    esac ;;
  eval)
    shift
    synth_record= synth_aot= synth_only=
    while [ $# -gt 0 ]; do
      case $1 in
        --record) synth_record=record ;;
        --aot) synth_aot=1 ;;
        --only) synth_only=$2; shift ;;
        *) echo "repr-mlir synth eval: unknown argument '$1'" >&2; exit 2 ;;
      esac
      shift
    done
    if [ -n "$synth_aot" ]; then
      [ -z "$synth_only" ] || [ -z "$synth_record" ] || { echo "repr-mlir synth eval --aot: --record writes the whole record: not with --only" >&2; exit 2; }
      synth_aot "$synth_record" "$synth_only"
    else
      [ -z "$synth_only" ] || [ -z "$synth_record" ] || { echo "repr-mlir synth eval: --record writes the whole record: not with --only" >&2; exit 2; }
      synth_eval "$synth_record" "$synth_only"
    fi ;;
  *) echo "repr-mlir synth: gen [--check] | eval [--aot] [--record | --only LIST]" >&2; exit 2 ;;
esac
