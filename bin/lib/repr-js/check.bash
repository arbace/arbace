# bin/repr-js roundtrip|check (doc/js/SPEC.md §8; JS1, queue 658): the round trip of files or of the corpora, judged by
# arbace.repr.js.check on stage 0 with jsi's dumps between its passes. Sourced by bin/repr-js with its variables (root, main)
# and the verb's arguments; corpora.bash and build.bash sourced first.
#
# The work (default .tmp/repr-js/check, or .tmp/repr-js/roundtrip) holds the cases, each pass's results, the summary and
# results.tsv; the dumps and prints are removed at the end unless --keep. The cases are split into JOBS shards (default 4):
# jsi's dumps, then the two passes, one stage-0 process a shard at a time each (each well under 3 GiB), then the judgment.
# WORK.lists, beside the work, holds the run's own lists (the round trip's files, arbace-own's, TypeScript's units): cleared by
# the guard as the work is (jsi_work_clear; the coordinator, 2026-12-17: every --work), so a foreign WORK.lists is refused.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

check_usage() {
  cat >&2 <<'USAGE'
bin/repr-js check [CORPUS...] [--record] [--jobs N] [--keep] [--work DIR]
                                the round trip over the corpora (default test262 quickjs arbace-own bun): every case read by jsi,
                                its positions woven with its layer, printed :full byte for byte, written as .ae text and read
                                back to the same forms, printed :lines and read again to the same forms; a negative test of
                                test262 rejected with its constructor; the out-of-scope features classed (test/js/features.edn),
                                the known divergences (test/js/read-known.edn) and two negative controls that must fail;
                                against test/js/read-results.edn (--record: written, from a passing run)
                                `typescript` alone (JS2, doc/js/SPEC.md §9): TypeScript's compiler and conformance cases split into
                                units, each .ts/.d.ts read in its goal and round tripped the same way, a case whose baseline has
                                a parse error (test/js/ts-parser-codes.edn) rejected with one of its codes, the rest classed;
                                against test/js/ts-results.edn and test/js/ts-known.edn (--record with typescript alone)
bin/repr-js roundtrip [--module|--strict|--ts|--dts] [--keep] FILE...
                                the same round trip of the files (script goal by default; --ts TypeScript, stripped and the
                                strip checked too; --dts a declaration file), each must pass
USAGE
  exit 2
}

check_run() {
  # check_run WORK JOBS KEEP RECORD SPEC...
  local work=$1 jobs=$2 keep=$3 record=$4; shift 4
  local exe i s t0
  # each stage-0 process's heap held near this (Go's GOMEMLIMIT): JOBS of them run at once
  export GOMEMLIMIT=${REPR_JS_GOMEMLIMIT:-1200MiB}
  t0=$(date -u +%s)
  jsi_build; exe=$(jsi_exe)
  jsi_work_clear "$work" || return 2; mkdir -p "$work/dump" "$work/lines" "$work/relines" "$work/a" "$work/b" "$work/shards" \
    "$work/strip" "$work/stripped" "$work/restrip" "$work/s" "$work/sb"
  (cd "$root" && arbace_tool -m arbace.repr.js.check plan "$work" "$root/test/js/features.edn" "$@")
  # shards: round-robin over the cases (the files of a directory are alike in size)
  awk -F'\t' -v n="$jobs" -v w="$work/shards" '{ print > (w "/s" (NR % n)) }' "$work/cases.tsv"
  for s in "$work"/shards/s*; do
    # a TypeScript unit read at its case's options (column 8, jsi's goal options after a comma: JSS46 (a))
    awk -F'\t' -v w="$work" '{ printf "%s%s\t%s\t%s/dump/%s.dump\n", $4, ($8 != "" ? "," $8 : ""), $5, w, $1 }' "$s" > "$s.dumps"
    # TypeScript's units (not .d.ts) stripped by jsi too (§9.5), against the mirror in pass a
    awk -F'\t' -v w="$work" '$4 == "ts" { printf "ts%s\t%s\t%s/strip/%s.dump\n", ($8 != "" ? "," $8 : ""), $5, w, $1 }' "$s" > "$s.strips"
  done
  for s in "$work"/shards/s*[0-9]; do
    { "$exe" dump --batch "$s.dumps"; [ ! -s "$s.strips" ] || "$exe" strip --batch "$s.strips"; } &
  done; wait
  for s in "$work"/shards/s*[0-9]; do (cd "$root" && arbace_tool -m arbace.repr.js.check a "$s" "$work") & done; wait
  for s in "$work"/shards/s*[0-9]; do
    n=$(basename "$s")
    awk -F'\t' 'NR == FNR { g[$1] = $4 ($8 != "" ? "," $8 : ""); next } $2 == "printed" { printf "%s\t%s/lines/%s.js\t%s/relines/%s.dump\tlines\n", g[$1], w, $1, w, $1 }' \
      w="$work" "$s" "$work/a/$n.tsv" > "$s.relines"
    awk -F'\t' '$2 == "stripped" { printf "%s\t%s/stripped/%s.js\t%s/restrip/%s.dump\tlines\n", $5, w, $1, w, $1 }' \
      w="$work" "$work/s/$n.tsv" >> "$s.relines"
    "$exe" dump --batch "$s.relines" &
  done; wait
  for s in "$work"/shards/s*[0-9]; do (cd "$root" && arbace_tool -m arbace.repr.js.check b "$s" "$work") & done; wait
  local rc=0
  (cd "$root" && arbace_tool -m arbace.repr.js.check judge "$work" "$known_path" "$record_path" "$record") || rc=$?
  [ -n "$keep" ] || rm -rf "$work/dump" "$work/lines" "$work/relines" "$work/strip" "$work/stripped" "$work/restrip"
  echo "repr-js check: wall $(( $(date -u +%s) - t0 )) s ($work)"
  return $rc
}

check_main() {
  local verb=$1; shift
  local jobs=${REPR_JS_JOBS:-4} keep= record= work= goal=script corpora=() specs=() a
  while [ $# -gt 0 ]; do
    case $1 in
      --jobs) jobs=$2; shift ;;
      --keep) keep=1 ;;
      --record) record=record ;;
      --work) work=$2; shift ;;
      --module) goal=module ;;
      --strict) goal=strict ;;
      --ts) goal=ts ;;
      --dts) goal=dts ;;
      -h|--help) check_usage ;;
      -*) echo "repr-js $verb: unknown option $1" >&2; check_usage ;;
      *) corpora+=("$1") ;;
    esac
    shift
  done
  [ -z "$work" ] || work=$(mkdir -p "$work" && cd "$work" && pwd)
  case $verb in
    roundtrip)
      [ ${#corpora[@]} -gt 0 ] || check_usage
      work=${work:-$root/.tmp/repr-js/roundtrip}; record_path=-
      jsi_work_clear "$work.lists" || exit 2
      for a in "${corpora[@]}"; do printf '%s\t%s\n' "$(cd "$(dirname "$a")" && pwd)/$(basename "$a")" "$goal"; done \
        > "$work.lists/files.tsv"
      known_path=$root/test/js/read-known.edn
      check_run "$work" "$jobs" "$keep" "" "files=/=$work.lists/files.tsv" ;;
    check)
      if [ ${#corpora[@]} -gt 0 ]; then
        [ -z "$record" ] || [ "${corpora[*]}" = typescript ] || { echo "repr-js check: --record records every corpus (or typescript alone): give none" >&2; exit 2; }
      else
        corpora=(test262 quickjs arbace-own bun)
      fi
      # TypeScript's cases are a check of their own (JS2, doc/js/SPEC.md §9): their record and known file apart
      local ts=
      for a in "${corpora[@]}"; do [ "$a" = typescript ] && ts=1; done
      if [ -n "$ts" ] && [ ${#corpora[@]} -gt 1 ]; then echo "repr-js check: typescript is checked alone" >&2; exit 2; fi
      if [ -n "$ts" ]; then
        work=${work:-$root/.tmp/repr-js/check-ts}; record_path=$root/test/js/ts-results.edn; known_path=$root/test/js/ts-known.edn
      else
        work=${work:-$root/.tmp/repr-js/check}; record_path=$root/test/js/read-results.edn; known_path=$root/test/js/read-known.edn
      fi
      local lists=$root/.tmp/repr-js/lists wl=
      for a in "${corpora[@]}"; do
        # arbace-own listed afresh each run (its own cases are the checkout's, no host: a few files)
        [ "$a" = typescript ] || { [ "$a" != arbace-own ] && [ -f "$lists/$a.tsv" ]; } || (. "$root/bin/lib/repr-js/corpus.bash" list "$a" > /dev/null)
        case $a in
          test262) specs+=("test262=$(jscorp_root test262)=$lists/test262.tsv") ;;
          quickjs) specs+=("quickjs=$(jscorp_quickjs_root)=$lists/quickjs.tsv") ;;
          # Bun's test files (JS11.1): every test file of its tree but jsc-stress's, read in place
          bun) specs+=("bun=$(jscorp_root bun)=$lists/bun.tsv") ;;
          arbace-own)
            # its files are in two places: the checkout's shim and own cases (test/js/own), and Go's wasm_exec.js
            [ -n "$wl" ] || { jsi_work_clear "$work.lists" || exit 2; wl=1; }
            grep -v '^#' "$lists/arbace-own.tsv" | grep -v '^wasm_exec.js' > "$work.lists/own-repo.tsv"
            grep '^wasm_exec.js' "$lists/arbace-own.tsv" > "$work.lists/own-go.tsv"
            specs+=("arbace-own=$root=$work.lists/own-repo.tsv" "arbace-own=$(jscorp_goroot)/lib/wasm=$work.lists/own-go.tsv") ;;
          typescript)
            # compiler's and conformance's cases split into their units by jsi (the harness's @filename), each unit a file
            local tsroot blroot; tsroot=$(jscorp_root typescript); blroot=$(jscorp_root typescript-baselines)
            jsi_build
            [ -n "$wl" ] || { jsi_work_clear "$work.lists" || exit 2; wl=1; }; rm -rf "$work.lists/units"
            (cd "$tsroot" && find tests/cases/compiler tests/cases/conformance -type f \( -name '*.ts' -o -name '*.tsx' \) | LC_ALL=C sort) \
              > "$work.lists/ts-cases.txt"
            "$(jsi_exe)" ts-units "$tsroot" "$work.lists/ts-cases.txt" "$work.lists/units" > "$work.lists/ts-units.tsv"
            specs+=("typescript=$blroot/tests/baselines/reference=$work.lists/ts-units.tsv") ;;
          *) echo "repr-js check: unknown corpus $a (test262, quickjs, arbace-own, bun, typescript)" >&2; exit 2 ;;
        esac
      done
      check_run "$work" "$jobs" "$keep" "$record" "${specs[@]}" ;;
  esac
}

. "$root/bin/lib/tools.bash"
check_main "$@"
