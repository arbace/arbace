# bin/repr-mlir ods: ML2, the ODS table mlir/ods.edn (doc/mlir/ODS.md). Sourced by bin/repr-mlir with the arguments after `ods`.
case ${1:-} in
  linalg-yaml) shift; . "$root/bin/lib/repr-mlir/linalg-yaml.bash" "$@" ;;
  *) echo "bin/repr-mlir ods gen|check|oracle|linalg-yaml" >&2; exit 2 ;;
esac
