# bin/repr-mlir tools-test: queue 633, L13, the registry of the tool a section's RUN line names (arbace.repr.mlir.tools: toyc-chN,
# transform-opt-chN; doc/mlir/ODS.md, "L13: the examples' own dialects (as built)"), sourced by bin/repr-mlir with its variables
# (root, src). Not run on its own.
#
#   bin/repr-mlir tools-test   test/mlir/tools_unit.ae on test/mlir/tools-cases.edn: the tools detected, the examples' files
#                              round-tripped under their own tool, the ports' canonical prints and MLIR's messages at MLIR's
#                              positions, then the negative controls (a file read under another chapter's or mlir-opt's
#                              registry must not pass)
cd "$root"
REPR_MLIR_SRC=$src arbace_tool -e "(do (load-file \"$root/test/mlir/tools_unit.ae\") nil)" -e "(mlir.tools-unit/main)"
