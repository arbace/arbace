# bin/repr-mlir ods: ML2, the ODS table mlir/ods.edn (doc/mlir/ODS.md), arbace.mlir.ods on arbace.tablegen's faithful
# evaluator (llvm-tblgen's records, field for field), on the tools' host. Sourced by bin/repr-mlir with the arguments after
# `ods` (it needs bin/repr-mlir's root, main, mlir_dir and bin/lib/tools.bash):
#
#   ods gen                     mlir/ods.edn made afresh: every .td of mlir/include and of mlir/test/lib/Dialect/Test, and
#                               mlir/test/lib/Dialect/Transform/TestTransformDialectExtension.td (P2) and
#                               mlir/test/lib/Interfaces/TilingInterface/TestTilingInterfaceTransformOps.td (D5) and
#                               mlir/test/lib/Transforms/TestTransformsOps.td (queue 633, D), read alone (4 processes),
#                               each file's dialects, ops, attribute and type definitions, interfaces, enums and
#                               constraints, merged; Linalg's generated LinalgNamedStructuredOps.yamlgen.td
#                               (ods linalg-yaml) on the include path
#   ods check                   the same into .tmp/repr-mlir/ods/ods.edn, byte for byte against mlir/ods.edn; then the
#                               table's negative controls (test/mlir/controls-ods.edn, :check :table): the table made
#                               with one file's source edited (one record's format) must differ
#   ods oracle [--record]       by hand only: every file read alone by llvm-tblgen --dump-json ($LLVM_TBLGEN, default
#                               /usr/lib/llvm23/bin/llvm-tblgen; 23.1.7 on the hosts, the pin is 23.1.5) and by
#                               Arbace's TableGen (arbace.tablegen's dump-json), the two compared record for record
#                               and field for field (test/mlir/ods_oracle.py): per file `equal`, `both-fail`, or the
#                               first differing record and field; against test/mlir/ods-oracle-results.edn (--record
#                               writes it); then its controls (:check :oracle): a JSON with one field changed must be
#                               reported differing at that record and field
#   ods directive DIALECT TD OUT  OmpCommon.td / AccCommon.td (mlir-tblgen --gen-directive-decl, arbace.mlir.directive), also made
#                               into the generated directory by every run
#   ods directive --check|--record  the two texts' SHA-256 against test/mlir/directive-gen.sha256 (--record writes it), then the
#                               negative controls (test/mlir/controls-directive.edn): an edited OMP.td/ACC.td must change
#                               the text, and each text against the other's record must differ
#   ods linalg-yaml ...         Linalg's named ops from their YAML (bin/lib/repr-mlir/linalg-yaml.bash)
#
# Work, logs and outputs in .tmp/repr-mlir/ods/. At most 4 processes at once, each under GOMEMLIMIT.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
ods_work=$root/.tmp/repr-mlir/ods
ods_table=$root/mlir/ods.edn
ods_record=${ODS_RECORD:-$root/test/mlir/ods-oracle-results.edn}
ods_controls=$root/test/mlir/controls-ods.edn
ods_inc=$mlir_dir/include
ods_testd=$mlir_dir/test/lib/Dialect/Test
ods_testt=$mlir_dir/test/lib/Dialect/Transform
ods_testti=$mlir_dir/test/lib/Interfaces/TilingInterface
ods_testtr=$mlir_dir/test/lib/Transforms
ods_gen=$ods_work/gen
ods_jobs=${ODS_JOBS:-4}
ods_tool() { arbace_tool -m arbace.mlir.ods "$@"; }
# ods_tool_gen DIALECT TD OUT: arbace.mlir.directive (DirectiveCommonGen.cpp's port) over llvm/include's TD into OUT
ods_tool_gen() { arbace_tool -m arbace.mlir.directive "$1" "$2" "$3" "$llvm_project/llvm/include"; }

ods_prepare() {
  [ -d "$ods_inc" ] || { echo "repr-mlir ods: no $ods_inc (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
  mkdir -p "$ods_work" "$ods_gen/mlir/Dialect/Linalg/IR" "$ods_gen/mlir/Dialect/OpenMP" "$ods_gen/mlir/Dialect/OpenACC"
  # Linalg's generated .td (LinalgStructuredOps.td includes it): mlir-linalg-ods-yaml-gen's port
  "$root/bin/repr-mlir" ods linalg-yaml -o "$ods_gen/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yamlgen.td" > /dev/null
  # OpenMP's and OpenACC's common .td (OpenMPEnums.td and OpenACCOps.td include them): mlir-tblgen --gen-directive-decl's port
  [ -f "$llvm_project/llvm/include/llvm/Frontend/OpenMP/OMP.td" ] ||
    { echo "repr-mlir ods: no llvm/include/llvm/Frontend (the pinned sources: bin/repr-mlir corpus src)" >&2; exit 2; }
  ods_tool_gen OpenMP llvm/Frontend/OpenMP/OMP.td "$ods_gen/mlir/Dialect/OpenMP/OmpCommon.td" || exit 1
  ods_tool_gen OpenACC llvm/Frontend/OpenACC/ACC.td "$ods_gen/mlir/Dialect/OpenACC/AccCommon.td" || exit 1
  # the files: LABEL (relative to mlir/) TAB REL (relative to the first include directory) TAB the include directories
  { (cd "$ods_inc" && find . -name '*.td' | sed 's|^\./||' | LC_ALL=C sort) |
      # each file's own directory too, after the include root (the first directory is the root the oracle takes the file from):
      # mlir_tablegen's CMake passes `-I ${CMAKE_CURRENT_SOURCE_DIR}` (mlir/cmake/modules/AddMLIR.cmake, tablegen), the directory
      # of the CMakeLists beside the .td, which is how ArmSMEOps.td's `include "ArmSME.td"` is found
      awk -v d="$ods_inc" -v g="$ods_gen" '{ own = $0; sub(/[^\/]*$/, "", own); sub(/\/$/, "", own)
                                              print "include/" $0 "\t" $0 "\t" d ":" d "/" own ":" g }'
    (cd "$ods_testd" && ls *.td | LC_ALL=C sort) |
      awk -v d="$ods_testd:$ods_inc:$ods_gen" '{ print "test/lib/Dialect/Test/" $0 "\t" $0 "\t" d }'
    # the test dialect's transform extension (queue 633, P2): the transform.test_* ops, attributes and types mlir-opt
    # registers (TestTransformDialectExtension.cpp), its own directory first
    printf 'test/lib/Dialect/Transform/TestTransformDialectExtension.td\tTestTransformDialectExtension.td\t%s\n' \
      "$ods_testt:$ods_inc:$ods_gen"
    # the TilingInterface's transform test ops (queue 633, D5): transform.test.fuse_consumer and the rest mlir-opt registers
    # (TestTilingInterfaceTransformOps.cpp), its own directory first
    printf 'test/lib/Interfaces/TilingInterface/TestTilingInterfaceTransformOps.td\tTestTilingInterfaceTransformOps.td\t%s\n' \
      "$ods_testti:$ods_inc:$ods_gen"
    # the transform dialect's test ops of mlir/test/lib/Transforms (queue 633, D, E1's find): transform.test.move_operand_deps,
    # transform.test.move_value_defns and transform.test.make_composed_folded_affine_apply, which mlir-opt registers
    # (TestTransformsOps.cpp:92-112's TestTransformsDialectExtension, registered at tools/mlir-opt/mlir-opt.cpp:345), its own
    # directory first
    printf 'test/lib/Transforms/TestTransformsOps.td\tTestTransformsOps.td\t%s\n' \
      "$ods_testtr:$ods_inc:$ods_gen"
  } > "$ods_work/files.tsv"
  local i
  for i in $(seq 0 $((ods_jobs - 1))); do
    awk -v n=$ods_jobs -v i=$i 'NR % n == i' "$ods_work/files.tsv" > "$ods_work/shard.$i"
  done
}

# ods_run_shards VERB OUT: arbace.mlir.ods VERB over each shard at once (part: into OUT.SHARD; json: into the directory
# OUT), a log each; fails when one fails
ods_run_shards() {
  local verb=$1 out=$2 i st=0 pids=() to
  for i in $(seq 0 $((ods_jobs - 1))); do
    to=$out.$i; [ "$verb" = json ] && to=$out
    ods_tool "$verb" "$ods_work/shard.$i" "$to" > "$ods_work/$verb.$i.log" 2>&1 &
    pids+=($!)
  done
  for i in "${!pids[@]}"; do wait "${pids[$i]}" || { echo "repr-mlir ods: $verb shard $i failed (log $ods_work/$verb.$i.log)" >&2; st=1; }; done
  return $st
}

ods_header="mlir/ods.edn: MLIR's ODS as data (doc/mlir/ODS.md), made by bin/repr-mlir ods gen (arbace.mlir.ods) from llvm-project 23.1.5's mlir/include, mlir/test/lib/Dialect/Test, mlir/test/lib/Dialect/Transform/TestTransformDialectExtension.td, mlir/test/lib/Interfaces/TilingInterface/TestTilingInterfaceTransformOps.td and mlir/test/lib/Transforms/TestTransformsOps.td; do not edit"

# ods_make OUT: the table into OUT
ods_make() {
  local t0=$SECONDS
  ods_prepare
  ods_run_shards part "$ods_work/part" || return 1
  ods_tool merge "$1" "$ods_header" $(for i in $(seq 0 $((ods_jobs - 1))); do echo "$ods_work/part.$i"; done)
  echo "repr-mlir ods: $(grep -c ' ok$' $(for i in $(seq 0 $((ods_jobs - 1))); do echo "$ods_work/part.$i.log"; done) /dev/null |
    awk -F: '{ s += $2 } END { print s }') of $(wc -l < "$ods_work/files.tsv") files read, the table made in $((SECONDS - t0)) s: $1"
}

case ${1:-} in
  linalg-yaml) shift; . "$root/bin/lib/repr-mlir/linalg-yaml.bash" "$@" ;;
  directive)
    shift
    dr=$root/test/mlir/directive-gen.sha256; dc=$root/test/mlir/controls-directive.edn
    case ${1:-} in
      --check) arbace_tool -m arbace.mlir.directive check "$dr" "$dc" "$ods_work/directive-controls" "$llvm_project/llvm/include" ;;
      --record) arbace_tool -m arbace.mlir.directive record "$dr" "$llvm_project/llvm/include" ;;
      *) ods_tool_gen "$@" ;;
    esac ;;
  gen) ods_make "$ods_table" ;;
  check)
    ods_make "$ods_work/ods.edn" || exit 1
    st=0
    if cmp -s "$ods_work/ods.edn" "$ods_table"; then
      echo "repr-mlir ods: $ods_table is the generator's, byte for byte"
    else
      echo "repr-mlir ods: $ods_table differs from the generator's ($ods_work/ods.edn):"
      diff "$ods_table" "$ods_work/ods.edn" | head -20
      st=1
    fi
    ods_tool table-controls "$ods_controls" "$ods_table" "$ods_work/controls" "$ods_header" "$ods_work/files.tsv" \
      $(for i in $(seq 0 $((ods_jobs - 1))); do echo "$ods_work/part.$i"; done) || st=1
    exit $st ;;
  oracle)
    shift
    record=0; [ "${1:-}" = --record ] && record=1
    tblgen=${LLVM_TBLGEN:-/usr/lib/llvm23/bin/llvm-tblgen}
    [ -x "$tblgen" ] || { echo "repr-mlir ods oracle: no llvm-tblgen ($tblgen; LLVM_TBLGEN)" >&2; exit 2; }
    version=$("$tblgen" --version | sed -n 's/.*LLVM version //p' | head -1)
    ods_prepare
    o=$ods_work/oracle
    rm -rf "$o/ref" "$o/mine"
    mkdir -p "$o/ref" "$o/mine"
    t0=$SECONDS
    # llvm-tblgen, 4 at once: each line OUT FILE DIR...
    while IFS=$'\t' read -r label rel dirs; do
      echo "$o/ref/$(printf %s "$label" | tr / _).json ${dirs%%:*}/$rel ${dirs//:/ }"
    done < "$ods_work/files.tsv" > "$o/tblgen.args"
    ODS_TBLGEN=$tblgen xargs -P $ods_jobs -L 1 sh -c '
      out=$1 f=$2; shift 2; inc=; for d; do inc="$inc -I $d"; done
      "$ODS_TBLGEN" --dump-json $inc "$f" -o "$out" 2> "$out.err" || rm -f "$out"; rm -f "$out.err"' sh < "$o/tblgen.args"
    t1=$SECONDS
    ods_run_shards json "$o/mine" || exit 1
    t2=$SECONDS
    python3 -I "$root/test/mlir/ods_oracle.py" compare "$ods_work/files.tsv" "$o/ref" "$o/mine" > "$o/results.txt"
    awk '{ n[$2]++ } END { for (k in n) printf "repr-mlir ods oracle: %s %d\n", k, n[k] }' "$o/results.txt" | LC_ALL=C sort
    echo "repr-mlir ods oracle: llvm-tblgen $version in $((t1 - t0)) s, Arbace's TableGen in $((t2 - t1)) s ($ods_jobs at once); results $o/results.txt"
    { echo ";; test/mlir/ods-oracle-results.edn: bin/repr-mlir ods oracle --record (doc/mlir/ODS.md): every .td of mlir/include"
      echo ";; and mlir/test/lib/Dialect/Test read alone by llvm-tblgen --dump-json and by Arbace's TableGen, compared field for field"
      echo "{:llvm-tblgen \"$version\""
      echo " :files"
      awk '{ printf "%s[\"%s\" %s]", (NR == 1 ? " [" : "\n  "), $1, ($2 == "differs" ? "[:differs \"" $3 "\" \"" $4 "\"]" : ":" $2) }
           END { print "]}" }' "$o/results.txt"
    } > "$o/results.edn"
    st=0
    if [ $record = 1 ]; then
      cp "$o/results.edn" "$ods_record"; echo "repr-mlir ods oracle: recorded $ods_record"
    elif cmp -s "$o/results.edn" "$ods_record"; then
      echo "repr-mlir ods oracle: the results are the record's ($ods_record)"
    else
      echo "repr-mlir ods oracle: the results differ from the record's:"
      d=$(diff "$ods_record" "$o/results.edn" || true); sed -n '1,20p' <<< "$d"; st=1
    fi
    # the controls: one JSON field changed must be reported at that record and field
    ods_tool oracle-controls "$ods_controls" "$o/mine" "$o/controls" > "$o/controls.tsv" || st=1
    while IFS=$'\t' read -r name label record field; do
      got=$(python3 -I "$root/test/mlir/ods_oracle.py" compare-one "$o/ref/$(printf %s "$label" | tr / _).json" "$o/controls/$name.json")
      if [ "$got" = "differs $record $field" ]; then
        echo "repr-mlir ods oracle: control $name: $label $got, as it must"
      else
        echo "repr-mlir ods oracle: control $name: $label: '$got', NOT 'differs $record $field'"; st=1
      fi
    done < "$o/controls.tsv"
    controls_listed "repr-mlir ods oracle" "$o/controls.tsv" || st=1
    exit $st ;;
  *) echo "bin/repr-mlir ods gen|check|oracle [--record]|linalg-yaml ..." >&2; exit 2 ;;
esac
