# bin/repr-mlir verifier-census|verifier-scan: ML6's hand verifiers (queue 633, track E1e; doc/mlir/OPS-E1.md, E1e), sourced by
# bin/repr-mlir with its variables (root, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir verifier-census [--record]
#       the core tier's ops with a hand verify() or verifyRegions() at the pin (mlir/ods.edn's :has-verifier, :has-region-verifier)
#       and the ports their registrations name (verify-util/port!'s :verify-cpp), against test/mlir/verifier-census.edn (--record
#       writes it)
#   bin/repr-mlir verifier-scan [DIALECT...] [--load FILE]...
#       the core tier's sections (bin/repr-mlir corpus's list) judged whole by asm/verify-failure against their expected-error
#       texts, per dialect: matched, other messages, none, false positives (any fails it), valid sections that verify
#       (--corpus core-conversion: the conversions' inputs' sections instead, the list bin/repr-mlir roundtrip makes; queue 633, D5)
#   bin/repr-mlir verifier-cases FILE... [--load FILE]...
#       the cases and controls of test/mlir/ops-e1e/GROUP.edn files (ops-test runs them all), after loading the --load files
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
vf_verb=$1; shift
case $vf_verb in
  verifier-census)
    vf_rec=false; [ "${1:-}" = --record ] && vf_rec=true
    arbace_tool -e "(do (load-file \"$root/test/mlir/verifiers.ae\") nil)" -e "(mlir.verifiers/census-main $vf_rec)" ;;
  verifier-scan)
    [ -f "$root/.tmp/repr-mlir/lists/core-tier.tsv" ] || { echo "repr-mlir verifier-scan: no .tmp/repr-mlir/lists/core-tier.tsv (bin/repr-mlir roundtrip core-tier makes it)" >&2; exit 2; }
    case " $* " in *" --corpus core-conversion "*)
      [ -f "$root/.tmp/repr-mlir/lists/core-conversion.tsv" ] || { echo "repr-mlir verifier-scan: no .tmp/repr-mlir/lists/core-conversion.tsv (bin/repr-mlir roundtrip core-conversion makes it)" >&2; exit 2; } ;;
    esac
    vf_args=""
    for a in "$@"; do vf_args="$vf_args \"${a//\"/\\\"}\""; done
    arbace_tool -e "(do (load-file \"$root/test/mlir/verifiers.ae\") nil)" -e "(mlir.verifiers/scan-main [$vf_args])" ;;
  verifier-cases)
    vf_files="" vf_loads="" vf_next=""
    for a in "$@"; do
      if [ "$a" = --load ]; then vf_next=load; continue; fi
      if [ "$vf_next" = load ]; then vf_loads="$vf_loads \"$a\""; vf_next=""; else vf_files="$vf_files \"$a\""; fi
    done
    arbace_tool -e "(do (load-file \"$root/test/mlir/verifiers.ae\") nil)" -e "(mlir.verifiers/cases-main [$vf_files] [$vf_loads])" ;;
esac
