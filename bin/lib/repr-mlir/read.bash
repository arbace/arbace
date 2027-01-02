# bin/repr-mlir read|print|roundtrip|check: ML3's verbs (doc/mlir/SPEC.md §7), sourced by bin/repr-mlir with its variables (root,
# main, src, llvm_project, mlir_dir) and the verb and its arguments. Not run on its own.
#
#   bin/repr-mlir read [--full] [--whole|--marker M] FILE [-o OUT.ae]   FILE's MLIR forms as .ae text, split into sections at its
#                                               RUN lines' -split-input-file marker (--whole: one section); --full: mode :full, the
#                                               layer in the last line. A section that does not read (a custom form, ML4's, or a
#                                               reader's error) is named on stderr, exit 1
#   bin/repr-mlir print [--full|--generic] FILE.ae [-o OUT]   the forms printed: --generic (the default) the generic print,
#                                               sections joined by the marker; --full: with the layer, the original byte for byte
#   bin/repr-mlir roundtrip [--record] [--only LIST] [--controls FILE] [CORPUS...]   the read level: each section of CORPUS (core-tier: the core tier's
#                                               sections, test/mlir/corpus-tier.tsv; core-conversion: the core conversions' inputs,
#                                               test/mlir/corpus-conversion.tsv (queue 633, D5; DECISION 633-D8); samples:
#                                               test/mlir/read-samples.mlir; default the three)
#                                               read in :full, its .ae read back, printed back byte for byte, its generic print read
#                                               again to the same forms and printed the same; rows against test/mlir/read-results.edn
#                                               (--record rewrites the run's corpora's rows), every non-pass in a class of
#                                               test/mlir/divergences-read.edn, the controls of test/mlir/controls-read.txt (modes full
#                                               and attr) failing and their checks passing; --only LIST: the sections LIST names (ID a
#                                               line), judged on what ran; --controls FILE: FILE's controls (the format of
#                                               test/mlir/controls-read.txt) in place of controls-read.txt's (queue 633, D6: the
#                                               essential chain's few, test/mlir/essential-read-controls.txt, each control one
#                                               process of about 7 s). WORK .tmp/repr-mlir/rt
#   bin/repr-mlir check [--record] [--only LIST] [--controls FILE] [--census] [CORPUS...]   the lexical level (default core-tier and samples): each section's tokens and trivia printed back byte
#                                               for byte, against test/mlir/lex-results.edn, the controls of mode lex; --census: also
#                                               the census of the custom forms the read level lists, test/mlir/custom-census.edn (after
#                                               a roundtrip of the core tier). WORK .tmp/repr-mlir/lex
#
# REPR_MLIR_THREADS (default 4): the sections judged at once in the one process.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
read_verb=$1; shift
read_lists=$root/.tmp/repr-mlir/lists
read_threads=${REPR_MLIR_THREADS:-4}

read_list() { # CORPUS: the list ID FILE START END EXPECTS into $read_lists/CORPUS.tsv
  mkdir -p "$read_lists"
  case $1 in
    core-tier)
      [ -f "$root/test/mlir/corpus-tier.tsv" ] || { echo "repr-mlir: test/mlir/corpus-tier.tsv missing (bin/repr-mlir corpus classify --record)" >&2; return 1; }
      [ -d "$mlir_dir/test" ] || { echo "repr-mlir: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; return 1; }
      awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 { printf "%s#%s\t%s/%s\t%s\t%s\t%s\n", $1, $2, t, $1, $4, $5, ($8 > 0 ? "y" : "n") }' \
        "$root/test/mlir/corpus-tier.tsv" > "$read_lists/core-tier.tsv" ;;
    core-conversion)
      # queue 633, D5: the core conversions' inputs (test/mlir/corpora.edn's :core-conversion), their sections recorded by
      # `bin/repr-mlir corpus classify --record` as the core tier's are
      [ -f "$root/test/mlir/corpus-conversion.tsv" ] || { echo "repr-mlir: test/mlir/corpus-conversion.tsv missing (bin/repr-mlir corpus classify --record)" >&2; return 1; }
      [ -d "$mlir_dir/test" ] || { echo "repr-mlir: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; return 1; }
      awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 { printf "%s#%s\t%s/%s\t%s\t%s\t%s\n", $1, $2, t, $1, $4, $5, ($8 > 0 ? "y" : "n") }' \
        "$root/test/mlir/corpus-conversion.tsv" > "$read_lists/core-conversion.tsv" ;;
    samples)
      echo read-samples.mlir > "$read_lists/samples.files"
      arbace_tool -m arbace.repr.mlir sections "$read_lists/samples.files" "$root/test/mlir" "$read_lists/samples.raw"
      awk -F'\t' '{ printf "samples/%s\t%s\t%s\t%s\tn\n", $1, $2, $3, $4 }' "$read_lists/samples.raw" > "$read_lists/samples.tsv" ;;
    *) echo "repr-mlir: no corpus $1 (core-tier, core-conversion, samples)" >&2; return 1 ;;
  esac
}

# controls: ID MODE SUBJECT REFERENCE, ids of the lists; a control (_control/...) must differ, a check (_check/...) be the same
read_controls() { # MODES ALL-LIST [CONTROLS-FILE]
  local modes=$1 all=$2 file=${3:-$root/test/mlir/controls-read.txt} fails=0 nleft=0 cid mode subj ref sl rl v
  while read -r cid mode subj ref; do
    case $cid in ''|'#'*) continue ;; esac
    case " $modes " in *" $mode "*) ;; *) continue ;; esac
    sl=$(awk -F'\t' -v i="$subj" '$1 == i { print $2, $3, $4 }' "$all")
    rl=$(awk -F'\t' -v i="$ref" '$1 == i { print $2, $3, $4 }' "$all")
    if [ -z "$sl" ] || [ -z "$rl" ]; then echo "control $cid: left (not in this run's lists)"; nleft=$((nleft + 1)); continue; fi
    # shellcheck disable=SC2086
    v=$(arbace_tool -m arbace.repr.mlir control "$mode" $sl $rl | tail -1)
    case $cid in
      _check/*) if [ "$v" = same ]; then echo "check $cid: the same, as it must"; else echo "FAIL: check $cid: $v"; fails=$((fails + 1)); fi ;;
      *) if [ "$v" = differs ]; then echo "control $cid: fails as it must"; else echo "FAIL: control $cid: $v"; fails=$((fails + 1)); fi ;;
    esac
  done < "$file"
  [ $nleft = 0 ] || echo "controls left to the whole run: $nleft of repr-mlir $read_verb"   # (by design: a file of each is not in this run; 2027-01-01)
  return $fails
}

read_run() { # LEVEL RESULTS WORK MODES args...
  local level=$1 results=$2 work=$3 modes=$4; shift 4
  local record= only= ids=() census= id fails=0 controls=
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=1; shift ;;
      --only) only=${2:-}; shift 2 ;;
      --census) census=1; shift ;;
      --controls) controls=${2:-}; shift 2 ;;
      -*) echo "repr-mlir $read_verb: unknown option $1" >&2; exit 2 ;;
      *) ids+=("$1"); shift ;;
    esac
  done
  # the default corpora: the read level's three (DECISION 633-D8: the conversions' inputs cost about 5 s of the round trip's
  # two minutes), the lexical level's two
  if [ ${#ids[@]} = 0 ]; then
    if [ "$level" = roundtrip ]; then ids=(core-tier core-conversion samples); else ids=(core-tier samples); fi
  fi
  if [ -n "$only" ]; then
    [ -f "$only" ] || { echo "repr-mlir $read_verb: --only $only: no such file" >&2; exit 2; }
    [ -z "$record" ] || { echo "repr-mlir $read_verb: --only with --record would drop the rows it did not run" >&2; exit 2; }
  fi
  [ -z "$controls" ] || [ -f "$controls" ] || { echo "repr-mlir $read_verb: --controls $controls: no such file" >&2; exit 2; }
  rm -rf "$work"; mkdir -p "$work"
  : > "$work/all.tsv"
  for id in "${ids[@]}"; do read_list "$id"; cat "$read_lists/$id.tsv" >> "$work/all.tsv"; done
  if [ -n "$only" ]; then
    awk -F'\t' 'FILENAME == ARGV[1] { if ($0 != "" && $0 !~ /^#/) O[$0] = 1; next } ($1 in O)' "$only" "$work/all.tsv" > "$work/run.tsv"
  else
    cp "$work/all.tsv" "$work/run.tsv"
  fi
  local t0=$SECONDS
  arbace_tool -m arbace.repr.mlir check "$work/run.tsv" "$work/rows.tsv" --level "$level" --threads "$read_threads"
  echo "repr-mlir $read_verb: $(wc -l < "$work/run.tsv") sections, $((SECONDS - t0)) s (the process with its start)"
  read_controls "$modes" "$work/all.tsv" "$controls" || fails=$((fails + $?))
  arbace_tool -e "(do (load-file \"$root/test/mlir/read_judge.ae\") nil)" \
    -e "(mlir.read-judge/main \"repr-mlir $read_verb\" \"$level\" \"$results\" \"$work/rows.tsv\" \"$root/test/mlir/divergences-read.edn\" \"${record:-}\" \"${only:-}\" \"$work/run.tsv\")" ||
    fails=$((fails + 1))
  if [ -n "$census" ]; then
    local rt=$root/.tmp/repr-mlir/rt/rows.tsv
    [ -f "$rt" ] || { echo "repr-mlir check --census: no round trip's rows ($rt): bin/repr-mlir roundtrip core-tier first" >&2; exit 1; }
    awk -F'\t' '$1 !~ /^samples\//' "$work/run.tsv" > "$work/census-list.tsv"
    arbace_tool -m arbace.repr.mlir check "$work/census-list.tsv" "$work/census.tsv" --level census --threads "$read_threads"
    arbace_tool -m arbace.repr.mlir census "$work/census.tsv" "$rt" "$root/test/mlir/custom-census.edn"
    echo "repr-mlir check: the census in test/mlir/custom-census.edn"
  fi
  [ $fails = 0 ]
}

case $read_verb in
  read|print)
    # options-silent-1224: an option neither verb has (mlir-opt's, a pass) was dropped in silence
    read_skip=
    for a in "$@"; do
      [ -z "$read_skip" ] || { read_skip=; continue; }
      case $read_verb:$a in
        *:-o|*:--marker) read_skip=1 ;;
        *:--full|read:--whole|print:--generic|print:--canonical) ;;
        *:-*) echo "repr-mlir $read_verb: option $a: not modelled" >&2; exit 2 ;;
      esac
    done
    arbace_tool -m arbace.repr.mlir "$read_verb" "$@" ;;
  roundtrip) read_run roundtrip "$root/test/mlir/read-results.edn" "$root/.tmp/repr-mlir/rt" "full attr" "$@" ;;
  check) read_run lex "$root/test/mlir/lex-results.edn" "$root/.tmp/repr-mlir/lex" "lex" "$@" ;;
esac
