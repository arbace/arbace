# CR10 (doc/core/SPEC.md §17.9): an attached crop's server as a compiled crop program, a user's program of bin/arbace-go
# --build-program (REAP7, doc/go/BUILD.md, "A user's program"; the machinery RF14a uses, bin/lib/repr-rust/compiled.bash): a
# program directory whose src/ holds the dispatcher attachexe.main, whose -main is arbace.main/main, so that the program runs
# `-m arbace.attach.server CROP` as the arbace executable does and arbace.attach's client starts it unchanged
# (ARBACE_ATTACH_<CROP>=its path, CR10-A4). The crop's reader (arbace.repr.c*, arbace.repr.mlir*, arbace.mlir.*: none of them
# arbace_crop_paths') and the attachment's namespaces (arbace/attach*) are the base's, compiled into the shipped build of the
# checkout, so src/ holds no copy; a crop whose reader is a crop path copies it, as RF14a copies the Rust front (Haskell's
# arbace/repr/haskell, queue 787). Nothing
# keyed changes: bin/arbace-go and bin/lib/program.bash are called, not edited. Sourced by bin/core-kernel with $root set and
# arbace_tool defined.
#
# Stored by key (CR10-A10 (a), the user 2026-12-17), as RF14a stores the Rust front (rf_exe_store, rf_exe_build): the key is
# the crop's source-key (arbace.attach/source-key: its reader's sources, arbace/attach*'s and this file, by path and content;
# the one the server's hello sends), the program built into the main checkout's .tmp/attach-exe/KEY24/attach-CROP with
# KEY24.key (the whole key) and KEY24.build.log beside, and the key embedded: attachexe.main sets arbace.attach/build-key, so
# the program's hello sends its build's key (:key-from :build) and the client refuses a stale one.
#
#   attach_key CROP        the crop's key at the checkout (arbace.attach key CROP)
#   attach_store           the store's directory, the main checkout's .tmp/attach-exe (shared by the worktrees)
#   attach_prog CROP DIR KEY  the program directory: DIR/program.edn ({:main attachexe.main :name "attach-CROP"}), DIR/src/
#   attach_build CROP      the program at the checkout's key, built when the store has none (heavy: a base build when the
#                          checkout's compiled namespaces are not at hand, then c2j, a whole-program j2g run, Go's build; the
#                          main host's, under bin/heavy-lock), its path printed
#   attach_path CROP       the store's program at the checkout's key, printed; 1 with the message when the store has none

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

attach_crop_ok() {
  case $1 in c|mlir|scheme|asm|wasm|llvm|jvm|cpp|python|haskell) return 0 ;; *) echo "attach: no crop $1 (c, mlir, scheme, asm, wasm, llvm, jvm, cpp, python, haskell)" >&2; return 2 ;; esac
}

attach_key() {
  local crop=$1 k
  attach_crop_ok "$crop" || return 2
  k=$( (cd "$root" && arbace_tool -m arbace.attach key "$crop") 2>/dev/null | tail -n 1)
  [[ $k =~ ^[0-9a-f]{64}$ ]] || { echo "attach: no key for $crop (arbace.attach key $crop: $k)" >&2; return 1; }
  echo "$k"
}

attach_store() {
  local m
  m=$(cd "$(git -C "$root" rev-parse --path-format=absolute --git-common-dir)/.." && pwd) || return 1
  echo "$m/.tmp/attach-exe"
}

attach_prog() {
  local crop=$1 d=$2 key=$3 ns
  attach_crop_ok "$crop" || return 2
  [[ $key =~ ^[0-9a-f]{64}$ ]] || { echo "attach: attach_prog needs the crop's key (not '$key')" >&2; return 2; }
  ns=arbace.attach.$crop
  rm -rf "$d"; mkdir -p "$d/src/attachexe" || return 1
  # queue 787: repr/haskell is a crop path (arbace_crop_paths; arbace/j2g/embed.ae's excluded: evaluated from the checkout, not
  # embedded), so its program's src/ holds a copy of it, as RF14a's holds the Rust front (bin/lib/repr-rust/compiled.bash)
  if [ "$crop" = haskell ]; then
    mkdir -p "$d/src/arbace/repr" && cp -a "$root/arbace/repr/haskell" "$root/arbace/repr/haskell.ae" "$d/src/arbace/repr/" || return 1
  fi
  printf '{:main attachexe.main :name "attach-%s"}\n' "$crop" > "$d/program.edn"
  cat > "$d/src/attachexe/main.ae" <<EOS
(ns attachexe.main
  "CR10: the attached crop $crop's compiled server program (bin/lib/attach/program.bash). Its command line is arbace.main's, as
  the arbace executable's, so that arbace.attach's client runs it as \`PROGRAM -m arbace.attach.server $crop\`; its build key
  (CR10-A10 (a)) is set before, so that its hello sends it."
  (:require arbace.main arbace.attach arbace.attach.server $ns))

(def key "$key")

(defn -main [& args]
  (reset! arbace.attach/build-key key)
  (apply arbace.main/main args))
EOS
}

attach_build() {
  local crop=$1 key k store d prog log t0 st
  key=$(attach_key "$crop") || return 1; k=${key:0:24}
  store=$(attach_store) || return 1; d=$store/$k
  if [ -x "$d/attach-$crop" ] && [ "$(cat "$d.key" 2>/dev/null)" = "$key" ]; then echo "$d/attach-$crop"; return 0; fi
  mkdir -p "$store" "$root/.tmp/tmp"
  prog=$root/.tmp/attach-exe-prog/$crop log=$store/$k.build.log
  attach_prog "$crop" "$prog" "$key" || { echo "attach: build: the program directory was not made ($prog)" >&2; return 1; }
  t0=$(date +%s)
  echo "attach: build: bin/arbace-go --build-program $prog (crop $crop, key $k; log $log)" >&2
  mkdir -p "$d"
  (cd "$root" && bin/arbace-go --build-program "$prog" -o "$d/attach-$crop.new") > "$log" 2>&1; st=$?
  echo "attach: build: exit $st in $(( $(date +%s) - t0 )) s" >> "$log"
  [ $st = 0 ] && [ -x "$d/attach-$crop.new" ] || { tail -20 "$log" >&2; echo "attach: build failed ($log)" >&2; return 1; }
  mv -f "$d/attach-$crop.new" "$d/attach-$crop" && echo "$key" > "$d.key" || return 1
  echo "$d/attach-$crop"
}

attach_path() {
  local crop=$1 key k store e
  key=$(attach_key "$crop") || return 1; k=${key:0:24}
  store=$(attach_store) || return 1; e=$store/$k/attach-$crop
  if [ -x "$e" ] && [ "$(cat "$store/$k.key" 2>/dev/null)" = "$key" ]; then echo "$e"; return 0; fi
  echo "attach: no compiled $crop program at the checkout's key $k in $store (bin/heavy-lock bin/core-kernel attach build $crop)" >&2
  return 1
}
