# RF14a (doc/rust/FRONTEND-SURVEY.md, RF14's first step; doc/rust/RF14A-NOTES.md): the Rust front run compiled, opt-in. The front's
# namespaces (arbace/rust, arbace/repr/rust{.ae,/}: arbace_crop_paths', which no executable embeds, so stage 0 evaluates them from
# the checkout) are a user's program of bin/arbace-go --build-program (REAP7, doc/go/BUILD.md, "A user's program"): a program
# directory whose src/ holds a copy of them and the dispatcher rfexe.main, whose -main is arbace.main/main (so that the program
# runs `-m NS ARG...`, `-e EXPR` and scripts as the arbace executable does), compiled by c2j on the base's executable, translated
# by j2g with the shipped build's compiled namespaces (arbace.c.*, arbace.cpp.*, arbace.repr.c*, arbace.repr.llvm, ... are the
# base's) and built by bin/build-go. Nothing keyed changes: bin/arbace-go and bin/lib/program.bash are called, not edited.
# Sourced by bin/rust-front, with $root set. Defines:
#
#   rf_exe_srckey     the key of the front's sources: the sha256 of every file of arbace/rust, arbace/repr/rust and
#                     arbace/repr/rust.ae (sorted, by path and content) and of this file
#   rf_exe_store      the directory of the built executables, by key: the main checkout's .tmp/rust-front-exe (shared by the
#                     worktrees, as the gate's executables are), KEY24/rust-front with KEY24.key (the whole key) and
#                     KEY24.build.log beside
#   rf_exe_prog DIR   the program directory: DIR/program.edn ({:main rfexe.main :name rust-front}) and DIR/src/ (the copy)
#   rf_exe_build      builds the executable at the checkout's key when the store has none (bin/arbace-go --build-program; heavy:
#                     a base build when the checkout's compiled namespaces are not at hand, then c2j, a whole-program j2g run,
#                     Go's build; run it under bin/heavy-lock with HEAVY_MEM_GIB), prints its path
#   rf_exe_path       the executable RF_EXE names, printed: `compiled`, the store's at the checkout's key (1 with the message
#                     when the store has none: rf_exe_build first); a path, that executable, its key checked when it is the
#                     store's layout (a KEY24.key beside its directory), else taken as it is
#
# Why the key needs only the front's sources: the executable's other namespaces are the base's, as stage 0's are its own; the
# tools' namespaces among them (arbace/repr/, arbace/c/, arbace/cpp/, ...: RT.toolSource) that the checkout changed are loaded
# from the checkout, evaluated, on the compiled executable as on stage 0, and arbace/repr/rust is arbace/repr/'s too. arbace/rust
# is not RT.toolSource's: a compiled executable whose arbace/rust is not the checkout's would run its own, so RF_EXE=compiled
# refuses an executable whose key is not the checkout's.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
rf_exe_srckey() {
  { (cd "$root" && find arbace/rust arbace/repr/rust arbace/repr/rust.ae -type f | LC_ALL=C sort | xargs -d '\n' sha256sum)
    sha256sum < "$root/bin/lib/repr-rust/compiled.bash"; } | sha256sum | cut -c1-64
}

rf_exe_store() {
  local m
  m=$(cd "$(git -C "$root" rev-parse --path-format=absolute --git-common-dir)/.." && pwd) || return 1
  echo "$m/.tmp/rust-front-exe"
}

rf_exe_prog() {
  local d=$1
  rm -rf "$d"; mkdir -p "$d/src/arbace/repr" "$d/src/rfexe" || return 1
  cp -a "$root/arbace/rust" "$d/src/arbace/" && cp -a "$root/arbace/repr/rust" "$root/arbace/repr/rust.ae" "$d/src/arbace/repr/" || return 1
  printf '{:main rfexe.main :name "rust-front"}\n' > "$d/program.edn"
  cat > "$d/src/rfexe/main.ae" <<'EOF'
(ns rfexe.main
  "RF14a: the compiled Rust front's entry (bin/lib/repr-rust/compiled.bash). The program's command line is arbace.main's,
  as the arbace executable's (-m NS ARG..., -e EXPR, a script), so that bin/rust-front's arbace_tool runs on it unchanged."
  (:require arbace.main))

(defn -main [& args] (apply arbace.main/main args))
EOF
}

rf_exe_build() {
  local key k store d prog log t0 st
  key=$(rf_exe_srckey) || return 1; k=${key:0:24}
  store=$(rf_exe_store) || return 1; d=$store/$k
  if [ -x "$d/rust-front" ] && [ "$(cat "$d.key" 2>/dev/null)" = "$key" ]; then echo "$d/rust-front"; return 0; fi
  mkdir -p "$store" "$root/.tmp/tmp"
  prog=$root/.tmp/rust-front-exe-prog log=$store/$k.build.log
  rf_exe_prog "$prog" || { echo "rust-front: exe-build: the program directory was not made ($prog)" >&2; return 1; }
  t0=$(date +%s)
  echo "rust-front: exe-build: bin/arbace-go --build-program $prog (key ${k}; log $log)" >&2
  (cd "$root" && bin/arbace-go --build-program "$prog" -o "$d/rust-front.new") > "$log" 2>&1; st=$?
  echo "rust-front: exe-build: exit $st in $(( $(date +%s) - t0 )) s" >> "$log"
  [ $st = 0 ] && [ -x "$d/rust-front.new" ] || { tail -20 "$log" >&2; echo "rust-front: exe-build failed ($log)" >&2; return 1; }
  mv -f "$d/rust-front.new" "$d/rust-front" && echo "$key" > "$d.key" || return 1
  echo "$d/rust-front"
}

rf_exe_path() {
  local key k store e
  case ${RF_EXE:-} in
    compiled)
      key=$(rf_exe_srckey) || return 1; k=${key:0:24}
      store=$(rf_exe_store) || return 1; e=$store/$k/rust-front
      if [ -x "$e" ] && [ "$(cat "$store/$k.key" 2>/dev/null)" = "$key" ]; then echo "$e"; return 0; fi
      echo "rust-front: RF_EXE=compiled: no compiled front at the checkout's key ${k} in $store (bin/rust-front exe-build first," \
           "under bin/heavy-lock: HEAVY_MEM_GIB=24 bin/heavy-lock bin/rust-front exe-build)" >&2
      return 1 ;;
    /*)
      [ -x "$RF_EXE" ] || { echo "rust-front: RF_EXE: no executable $RF_EXE" >&2; return 1; }
      if [ -f "$(dirname "$RF_EXE").key" ] && [ "$(cat "$(dirname "$RF_EXE").key")" != "$(rf_exe_srckey)" ]; then
        echo "rust-front: RF_EXE=$RF_EXE: built from other sources of arbace/rust or arbace/repr/rust than the checkout's" >&2
        return 1
      fi
      echo "$RF_EXE" ;;
    *) echo "rust-front: RF_EXE is compiled or an absolute path (not ${RF_EXE})" >&2; return 1 ;;
  esac
}
