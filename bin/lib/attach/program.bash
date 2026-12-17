# CR10 (doc/core/SPEC.md §17.9): an attached crop's server as a compiled crop program, a user's program of bin/arbace-go
# --build-program (REAP7, doc/go/BUILD.md, "A user's program"; the machinery RF14a uses, bin/lib/repr-rust/compiled.bash): a
# program directory whose src/ holds the dispatcher attachexe.main, whose -main is arbace.main/main, so that the program runs
# `-m arbace.attach.server CROP` as the arbace executable does and arbace.attach's client starts it unchanged
# (ARBACE_ATTACH_<CROP>=its path, CR10-A4). The crop's reader (arbace.repr.c*, arbace.repr.mlir*, arbace.mlir.*: none of them
# arbace_crop_paths') and the attachment's namespaces (arbace/attach*) are the base's, compiled into the shipped build of the
# checkout, so src/ holds no copy (a crop whose reader is a crop path would copy it, as RF14a copies the Rust front). Nothing
# keyed changes: bin/arbace-go and bin/lib/program.bash are called, not edited. Sourced by bin/core-kernel with $root set.
#
#   attach_prog CROP DIR   the program directory: DIR/program.edn ({:main attachexe.main :name "attach-CROP"}) and DIR/src/
#   attach_build CROP OUT  the program built into OUT (bin/arbace-go --build-program; heavy: a base build when the checkout's
#                          compiled namespaces are not at hand, then c2j, a whole-program j2g run, Go's build; the main host's,
#                          under bin/heavy-lock), its path printed: OUT/attach-CROP

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

attach_prog() {
  local crop=$1 d=$2
  rm -rf "$d"; mkdir -p "$d/src/attachexe" || return 1
  case $crop in
    c|mlir) ;;
    *) echo "attach: no crop $crop (c, mlir)" >&2; return 2 ;;
  esac
  printf '{:main attachexe.main :name "attach-%s"}\n' "$crop" > "$d/program.edn"
  cat > "$d/src/attachexe/main.ae" <<'EOS'
(ns attachexe.main
  "CR10: an attached crop's compiled server program (bin/lib/attach/program.bash). Its command line is arbace.main's, as the
  arbace executable's, so that arbace.attach's client runs it as `PROGRAM -m arbace.attach.server CROP`."
  (:require arbace.main arbace.attach arbace.attach.server arbace.attach.c arbace.attach.mlir))

(defn -main [& args] (apply arbace.main/main args))
EOS
}

attach_build() {
  local crop=$1 out=$2 d
  d=$out/prog-$crop
  mkdir -p "$out" || return 1
  attach_prog "$crop" "$d" || return 1
  "$root/bin/arbace-go" --build-program "$d" -o "$out/attach-$crop" >&2 || return 1
  echo "$out/attach-$crop"
}
