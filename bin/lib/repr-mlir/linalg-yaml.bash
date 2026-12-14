# bin/repr-mlir ods linalg-yaml: Linalg's named structured ops from their YAML (doc/mlir/LINALG-YAML.md; MLS17 (a), ML2),
# arbace.mlir.linalg-yaml, a port of mlir-linalg-ods-yaml-gen, on the tools' host. Sourced by bin/lib/repr-mlir/ods.bash
# with the arguments after `linalg-yaml` (it needs bin/repr-mlir's root, main, mlir_dir and bin/lib/tools.bash):
#
#   ods linalg-yaml [-o FILE] [--impl FILE] [--yaml FILE]   the ODS text LinalgNamedStructuredOps.yamlgen.td (stdout, or
#                                                       FILE), and with --impl the C++ bodies (.yamlgen.cpp.inc), from the
#                                                       pinned LinalgNamedStructuredOps.yaml or --yaml FILE
#   ods linalg-yaml --check                             the pinned YAML generated again, its outputs' SHA-256 against
#                                                       test/mlir/linalg-yamlgen.sha256 and its ops against
#                                                       test/mlir/linalg-yamlgen-ops.txt, the port's templates against the
#                                                       pinned generator's source, and the negative controls
#                                                       (test/mlir/controls-linalg-yaml.edn) that must fail; then --lit
#                                                       when a FileCheck is there (arbace.filecheck, bin/filecheck)
#   ods linalg-yaml --record                            writes the two records (after a reviewed change)
#   ods linalg-yaml --lit                               the generator's lit test (mlir/test/mlir-linalg-ods-gen/
#                                                       test-linalg-ods-yaml-gen.yaml) by its own CHECK lines, both RUN
#                                                       lines, judged by $LINALG_YAML_FILECHECK (default bin/filecheck,
#                                                       arbace.filecheck), with its controls (each output under the other
#                                                       prefix, and an edited YAML, must fail)
#   ods linalg-yaml --oracle                            by hand only: llvm-tblgen (/usr/lib/llvm23/bin) reads
#                                                       LinalgStructuredOps.td with the generated .td, its records judged
#                                                       against the OpDSL's definitions (test/mlir/linalg_yaml_oracle.py);
#                                                       its control: a control's edited YAML must show differences
# Work and outputs in .tmp/repr-mlir/linalg-yaml/.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
ly_cpp=$mlir_dir/tools/mlir-linalg-ods-gen/mlir-linalg-ods-yaml-gen.cpp
ly_yaml=$mlir_dir/include/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yaml
ly_lit=$mlir_dir/test/mlir-linalg-ods-gen/test-linalg-ods-yaml-gen.yaml
ly_work=$root/.tmp/repr-mlir/linalg-yaml
ly_record=$root/test/mlir/linalg-yamlgen.sha256
ly_names=$root/test/mlir/linalg-yamlgen-ops.txt
ly_controls=$root/test/mlir/controls-linalg-yaml.edn
ly_tool() { arbace_tool -m arbace.mlir.linalg-yaml "$@"; }
[ -f "$ly_yaml" ] || { echo "repr-mlir ods linalg-yaml: no $ly_yaml (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
mkdir -p "$ly_work"

ly_lit() {
  local fc=${LINALG_YAML_FILECHECK:-$root/bin/filecheck} d=$ly_work/lit st=0 v
  mkdir -p "$d"
  if [ -z "${LINALG_YAML_FILECHECK:-}" ] && [ ! -f "$root/arbace/filecheck.ae" ]; then
    echo "linalg-yaml: lit: no FileCheck yet (arbace.filecheck, queue 631's track A); LINALG_YAML_FILECHECK=PATH by hand"
    return 0
  fi
  # RUN: mlir-linalg-ods-yaml-gen %s --o-ods-decl=- | FileCheck %s --check-prefix=ODS
  # RUN: mlir-linalg-ods-yaml-gen %s --o-impl=- | FileCheck %s --check-prefix=IMPL
  ly_tool gen "$ly_lit" --o-ods-decl=- > "$d/ods.txt" && ly_tool gen "$ly_lit" --o-impl=- > "$d/impl.txt" || return 1
  sed 's/^    - 2$/    - 3/' "$ly_lit" > "$d/edited.yaml"
  cmp -s "$ly_lit" "$d/edited.yaml" && { echo "linalg-yaml: lit: the edited control's YAML equals the test's" >&2; return 1; }
  ly_tool gen "$d/edited.yaml" --o-ods-decl=- > "$d/edited-ods.txt" || return 1
  for v in "ods ODS pass" "impl IMPL pass" "impl ODS fail" "ods IMPL fail" "edited-ods ODS fail"; do
    set -- $v
    if "$fc" "$ly_lit" --check-prefix="$2" < "$d/$1.txt" > "$d/$1-$2.log" 2>&1; then r=pass; else r=fail; fi
    if [ "$r" = "$3" ]; then echo "linalg-yaml: lit: $1.txt under $2: $r, as it must"
    else echo "linalg-yaml: lit: $1.txt under $2: $r, NOT $3 (log $d/$1-$2.log)"; st=1; fi
  done
  return $st
}

case ${1:-} in
  --check)
    st=0
    ly_tool check-templates "$ly_cpp" || st=1
    ly_tool check "$ly_yaml" "$ly_record" "$ly_names" "$ly_controls" "$ly_work" || st=1
    ly_lit || st=1
    exit $st ;;
  --record) ly_tool record "$ly_yaml" "$ly_record" "$ly_names" ;;
  --lit) ly_lit ;;
  --oracle)
    tblgen=${LLVM_TBLGEN:-/usr/lib/llvm23/bin/llvm-tblgen}
    o=$ly_work/oracle; mkdir -p "$o/inc/mlir/Dialect/Linalg/IR" "$o/control/mlir/Dialect/Linalg/IR"
    ly_tool gen "$ly_yaml" -o-ods-decl="$o/inc/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yamlgen.td"
    "$tblgen" --dump-json -I "$mlir_dir/include" -I "$o/inc" "$mlir_dir/include/mlir/Dialect/Linalg/IR/LinalgStructuredOps.td" \
      -o "$o/records.json"
    echo "linalg-yaml: oracle: llvm-tblgen read LinalgStructuredOps.td with the generated .td ($("$tblgen" --version | sed -n 's/.*LLVM version //p' | head -1))"
    st=0
    python3 -I "$root/test/mlir/linalg_yaml_oracle.py" "$o/records.json" \
      "$mlir_dir/python/mlir/dialects/linalg/opdsl/ops/core_named_ops.py" || st=1
    # its control: the YAML edited by one field (the first control) must show differences
    ly_tool controls "$ly_yaml" "$ly_controls" "$o/controls"
    cp "$o/controls/copy-default-fn.td" "$o/control/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yamlgen.td"
    "$tblgen" --dump-json -I "$mlir_dir/include" -I "$o/control" "$mlir_dir/include/mlir/Dialect/Linalg/IR/LinalgStructuredOps.td" \
      -o "$o/control.json"
    if python3 -I "$root/test/mlir/linalg_yaml_oracle.py" "$o/control.json" \
         "$mlir_dir/python/mlir/dialects/linalg/opdsl/ops/core_named_ops.py" > "$o/control.log"; then
      echo "linalg-yaml: oracle: control copy-default-fn PASSES (the oracle cannot tell it)"; st=1
    else echo "linalg-yaml: oracle: control copy-default-fn fails, as it must: $(grep -v '^oracle:' "$o/control.log" | head -1)"; fi
    exit $st ;;
  *)
    out= impl= yaml=$ly_yaml
    while [ $# -gt 0 ]; do
      case $1 in
        -o) out=$2; shift 2 ;;
        --impl) impl=$2; shift 2 ;;
        --yaml) yaml=$2; shift 2 ;;
        *) echo "repr-mlir ods linalg-yaml: unknown argument '$1'" >&2; exit 2 ;;
      esac
    done
    ly_tool gen "$yaml" -o-ods-decl="${out:--}" ${impl:+-o-impl="$impl"} ;;
esac
