# bin/repr-mlir import: ML9's import, LLVM IR to the llvm dialect (queue 633, track R; doc/mlir/IMPORT.md), sourced by
# bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir import FILE [OPTION...]
#       mlir-translate -import-llvm on FILE (arbace.mlir.llvm-import: repr/llvm's reader, ModuleImport's port, repr/mlir's
#       printer) with mlir-translate's options (-split-input-file, -verify-diagnostics, -emit-expensive-warnings, ...): the
#       module on stdout, the diagnostics on stderr (status 1 on an error), a construct the port does not take yet refused
#       (status 3, nothing printed)
#   bin/repr-mlir import check [--record] [--only FILE,...] [--no-files] [--no-controls] [--outputs DIR] [--refusals]
#       test/Target/LLVMIR/Import's 67 files: each section judged by its own CHECK lines (arbace.filecheck, the verifier of
#       -verify-diagnostics) and each file by lit (arbace.mlir.lit, the import as mlir-translate), against
#       test/mlir/import-results.edn (--record writes it), every non-pass in a class of test/mlir/divergences-import.edn,
#       the controls of test/mlir/controls-import.edn
#   bin/repr-mlir import intrinsics gen|check
#       the intrinsic table mlir/llvm-import-intrinsics.edn (arbace.mlir.llvm-import.intrinsics-gen: the dialects' convertible
#       intrinsics of LLVMIntrinsicOps.td and NVVMOps.td, every intrinsic's Intrinsic::getAttributes of Intrinsics.td) made
#       afresh by Arbace's TableGen; check: equal to the committed one
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
caller=$PWD
cd "$root" || exit 1
case ${1:-} in
  check)
    shift
    ic_args=""
    for a in "$@"; do ic_args="$ic_args \"${a//\"/\\\"}\""; done
    ARBACE_ROOT=$root arbace_tool -e "(do (load-file \"$root/test/mlir/import_check.ae\") nil)" -e "(mlir.import-check/main \"$mlir_dir\"$ic_args)"
    ;;
  intrinsics)
    mode=${2:-check}
    case $mode in gen|check) ;; *) echo "bin/repr-mlir import intrinsics: gen or check, not '$mode'" >&2; exit 2 ;; esac
    inc=$llvm_project/llvm/include
    if [ ! -f "$inc/llvm/IR/Intrinsics.td" ] || [ ! -f "$inc/llvm/CodeGen/ValueTypes.td" ]; then
      # Intrinsics.td and the targets' with the ValueTypes they include, from the pinned tarball (bin/repr-mlir corpus check)
      tb=$main/.tmp/llvm/llvm-project-23.1.5.src.tar.xz
      [ -f "$tb" ] || { echo "bin/repr-mlir import intrinsics: $tb is not on this host (bin/repr-cpp pins check)" >&2; exit 1; }
      mkdir -p "$src"
      tar -xJf "$tb" -C "$src" --wildcards 'llvm-project-23.1.5.src/llvm/include/llvm/IR/*.td' \
        'llvm-project-23.1.5.src/llvm/include/llvm/CodeGen/*.td'
    fi
    arbace_tool -e "(do (load-file \"$root/arbace/mlir/llvm_import/intrinsics_gen.ae\") nil)" \
      -e "(arbace.mlir.llvm-import.intrinsics-gen/-main \"$mode\" \"$inc\" \"$mlir_dir/include\" \"$root/mlir/llvm-import-intrinsics.edn\")"
    ;;
  ""|-h|--help)
    sed -n '4,19p' "$root/bin/lib/repr-mlir/import.bash" | sed 's/^# \{0,1\}//'
    ;;
  *)
    file=$1; shift
    im_args="\"mlir-translate\" \"-import-llvm\""
    for a in "$@"; do im_args="$im_args \"${a//\"/\\\"}\""; done
    case $file in /*) abs=$file ;; *) abs=$caller/$file ;; esac
    arbace_tool -e "(require 'arbace.mlir.llvm-import)" -e "(let [r (try (arbace.mlir.llvm-import/mlir-translate {:cwd \"$caller\"} [$im_args \"$abs\"])
                     (catch arbace.lang.ExceptionInfo e (let [m (str (ex-message e))] (binding [*out* *err*] (println (if (.startsWith m \"refused\") m (str \"refused: \" m))))) (System/exit 3)))]
        (.write System/out ^bytes (:stdout r)) (.flush System/out)
        (.write System/err ^bytes (:stderr r)) (.flush System/err)
        (System/exit (:exit r)))"
    ;;
esac
