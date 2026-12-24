# CR10 (doc/core/SPEC.md §17.9): an attached crop's server as a compiled crop program, a user's program of bin/arbace-go
# --build-program (REAP7, doc/go/BUILD.md, "A user's program"; the machinery RF14a uses, bin/lib/repr-rust/compiled.bash): a
# program directory whose src/ holds the dispatcher attachexe.main, whose -main is arbace.main/main, so that the program runs
# `-m arbace.attach.server CROP` as the arbace executable does and arbace.attach's client starts it unchanged
# (ARBACE_ATTACH_<CROP>=its path, CR10-A4). No executable embeds the attach layer (CR10-A28 (a), queue 807, doc/core/SPEC.md
# §17.12): arbace/attach.ae and arbace/attach/ are arbace_crop_paths', as the kernel they load is, and so are the readers of
# MLIR, assembly, Wasm, the JVM and Haskell (repr/mlir and arbace/mlir, repr/asm, repr/wasm and arbace/wasm, repr/jvm,
# repr/haskell). So src/ holds a copy of every file of arbace_crop_paths that the server's namespaces load (attach_loads over
# arbace.main, arbace.attach, arbace.attach.server and arbace.attach.CROP, loaded as host_compile loads the embedded ones), and
# every file of arbace_crop_paths those loads read with `load` (RT.load's ARBACE_LOADED_LOG: repr/rust's parse.ae loads
# parse/expr, pat and item; queue 790), and every loaded file under a path no base embeds (arbace.j2g.embed/excluded, less
# arbace/lang/: repr/java's reader, which only javac's tool embeds; review 791's H1), as RF14a copies the Rust front; each such file must lie under one of the crop's arbace.attach/crop-sources, the key, or the program
# is refused (a reader's edit then always moves the program's key). The base's namespaces among them (repr/c, repr/scheme,
# repr/llvm, repr/cpp, repr/python: embedded, keyed by the base) are not copied; the key names the base (CR10-A29, below), so an
# edit of theirs moves it too. Nothing keyed changes: bin/arbace-go and bin/lib/program.bash are called, not edited. Sourced by
# bin/core-kernel with $root set and arbace_tool defined.
#
# Stored by key (CR10-A10 (a), the user 2026-12-17), as RF14a stores the Rust front (rf_exe_store, rf_exe_build): the key is
# the crop's arbace.attach/crop-key, one digest of its source-key (its reader's sources, arbace/attach*'s and this file, by path
# and content) and the base's key (CR10-A29, queue 813: bin/lib/version.bash's arbace_aot_key, the key of the compiled namespaces
# program_base takes as the program's base, bin/lib/program.bash's aot_key; doc/core/SPEC.md §17.9's table), the one the
# server's hello sends; the program built into the main checkout's .tmp/attach-exe/KEY24/attach-CROP with KEY24.key (the whole
# key) and KEY24.build.log beside, and the key embedded: attachexe.main sets arbace.attach/build-key and build-base, so the
# program's hello sends its build's key and base (:key-from :build) and the client refuses a stale one, or one with no base.
#
#   attach_key CROP        the crop's key at the checkout (arbace.attach key CROP)
#   attach_store           the store's directory, the main checkout's .tmp/attach-exe (shared by the worktrees)
#   attach_prog CROP DIR KEY  the program directory: DIR/program.edn ({:main attachexe.main :name "attach-CROP"}), DIR/src/
#   attach_build CROP      the program at the checkout's key, built when the store has none (heavy: a base build when the
#                          checkout's compiled namespaces are not at hand, then c2j, a whole-program j2g run, Go's build; the
#                          main host's, under bin/heavy-lock), its path printed
#   attach_path CROP       the store's program at the checkout's key, printed; 1 with the message when the store has none
#   attach_resources CROP  the files CROP's reader opens as resources (Java's pack), copied into src/ by attach_copy
#   attach_lazy CROP       the namespaces CROP's reader resolves at a read (requiring-resolve), which its loads do not show: loaded
#                          with the server's by attach_copy, so that the program holds them (a compiled program finds no file of
#                          the checkout, CR10-A30)
#   attach_left CROP       the namespaces the server's sources name and no read of the server's needs, `NS REASON` a line
#   attach_named CROP LOADS SRCDIR  the control: every namespace of no base that a loaded file names in quotes is in SRCDIR or in
#                          attach_left, else named and status 1
#   attach_built CROP DIR  the executables CROP's reader runs, built at their keys (JavaScript's jsi), into DIR/src/ as resources
#   attach_loads LIST      the namespaces LIST's (a file, one a line) load, required in order on the tools' host as host_compile
#                          requires the embedded ones (ARBACE_PATH_FIRST, no compiled loader, no image): `STEP NS PATH CROP`,
#                          one a namespace loaded, PATH its file under the checkout (- when none), CROP the arbace_crop_paths
#                          pattern it matches (- when none); `NOTLOADED NS MESSAGE` for one that fails to load
#   attach_embedded        CR10-A28's control (queue 807): the embedded namespaces (bin/lib/program.bash's embedded_nss, the
#                          list host_compile requires and c2j compiles every loaded unit of) loaded as host_compile loads them;
#                          status 1 when a file of arbace_crop_paths is among those they load (it would be compiled into the
#                          base's aot/, every key leaving it out) or one fails to load

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

attach_crop_ok() {
  case $1 in c|mlir|scheme|asm|wasm|llvm|jvm|cpp|python|haskell|ocaml|go|rust|java|js) return 0 ;;
    # queue 793, CR10-CL1: Clojure is read in the REPL's own process by design (arbace.attach/in-process): no program, no key
    clojure) echo "attach: clojure is read in the REPL's own process by design (CR10-CL1, doc/core/SPEC.md §17.11's Clojure): its reader is every executable's; no program to build" >&2; return 2 ;;
    *) echo "attach: no crop $1 (c, mlir, scheme, asm, wasm, llvm, jvm, cpp, python, haskell, ocaml, go, rust, java, js)" >&2; return 2 ;; esac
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
  local crop=$1 d=$2 key=$3 ns base
  attach_crop_ok "$crop" || return 2
  [[ $key =~ ^[0-9a-f]{64}$ ]] || { echo "attach: attach_prog needs the crop's key (not '$key')" >&2; return 2; }
  # CR10-A29: the base's key, embedded beside the key (the hello's :base): arbace.attach/base-key (arbace_aot_key, its parts
  # checked, review 813's L1), and the key it makes with the crop's sources now, which must be KEY (review 813's L3: the key,
  # the base embedded and the sources copied are of one tree)
  local kb
  kb=$( (cd "$root" && arbace_tool -e "(require 'arbace.attach) (let [b (arbace.attach/base-key \"$root\")] (println b (arbace.attach/crop-key :$crop \"$root\" b)))") 2>&1 | tail -n 1)
  base=${kb% *}
  [[ $kb =~ ^[0-9a-f]{64}\ [0-9a-f]{64}$ ]] || { echo "attach: no base key ($kb)" >&2; return 1; }
  [ "${kb#* }" = "$key" ] || { echo "attach: the checkout moved: its key is now ${kb#* } (base $base), not $key; the program is not made" >&2; return 1; }
  ns=arbace.attach.$crop
  rm -rf "$d"; mkdir -p "$d/src/attachexe" || return 1
  # CR10-A28 (a): the files of arbace_crop_paths the server loads (the attach layer, the kernel, a crop path's reader), copied
  # into src/, each under one of the crop's sources (the key's), or the program refused
  attach_copy "$crop" "$d" || return 1
  printf '{:main attachexe.main :name "attach-%s"}\n' "$crop" > "$d/program.edn"
  cat > "$d/src/attachexe/main.ae" <<EOS
(ns attachexe.main
  "CR10: the attached crop $crop's compiled server program (bin/lib/attach/program.bash). Its command line is arbace.main's, as
  the arbace executable's, so that arbace.attach's client runs it as \`PROGRAM -m arbace.attach.server $crop\`; its build key
  (CR10-A10 (a)) and its base's key (CR10-A29) are set before, so that its hello sends them."
  (:require arbace.main arbace.attach arbace.attach.server $ns))

(def key "$key")

(def base "$base")

(defn -main [& args]
  (reset! arbace.attach/build-key key)
  (reset! arbace.attach/build-base base)
  (apply arbace.main/main args))
EOS
}

# attach_copy CROP DIR: the server's files of arbace_crop_paths and of no base copied into DIR/src/, at their paths (see the
# header), and its resources
attach_copy() {
  local crop=$1 d=$2 t srcs ex step ns p cp s g sb n=0 m=0 bad=0
  t=$(mktemp -d "${TMPDIR:-$root/.tmp/tmp}/attach-copy.XXXXXX") || return 1
  printf '%s\n' arbace.main arbace.attach arbace.attach.server "arbace.attach.$crop" $(attach_lazy "$crop") > "$t/nss"
  # every file the loads read, namespaces and the files a namespace loads with `load` alike (RT.load's ARBACE_LOADED_LOG:
  # repr/rust's parse.ae loads parse/expr, pat and item; queue 790)
  : > "$t/loaded"
  ARBACE_LOADED_LOG=$t/loaded attach_loads "$t/nss" > "$t/loads" || { rm -rf "$t"; return 1; }
  srcs=$( (cd "$root" && arbace_tool -e "(require 'arbace.attach) (doseq [p (arbace.attach/crop-sources :$crop)] (println p))") | grep -v '^Reflection\|^Auto-boxing\|recur arg') \
    || { rm -rf "$t"; echo "attach: the sources of $crop not read" >&2; return 1; }
  # review 791's H1: the paths no base embeds (arbace.j2g.embed/excluded, less arbace/lang/, the runtime compiled with it): a
  # loaded file there is the program's to carry, as a file of arbace_crop_paths is (repr/java's reader, which javac's tool
  # embeds and no base does)
  ex=$( (cd "$root" && arbace_tool -e "(require 'arbace.j2g.embed) (doseq [p arbace.j2g.embed/excluded] (println p))") | grep '^arbace/' | grep -v '^arbace/lang/') \
    || { rm -rf "$t"; echo "attach: the base's excluded paths (arbace.j2g.embed/excluded) not read" >&2; return 1; }
  while read -r step ns p cp; do
    [ "$step" != NOTLOADED ] || { echo "attach: $crop's server: $ns does not load: $p $cp" >&2; bad=1; continue; }
    if [ "$cp" = - ] && [ "$p" != - ]; then cp=$(attach_unembedded "$p" "$ex"); fi
    [ "$cp" != - ] || continue
    s=$(while read -r e; do case $p in "$e"|"$e"/*) echo "$e"; break ;; esac; done <<< "$srcs")
    [ -n "$s" ] || { echo "attach: $crop's server loads $p ($ns, of $cp), which none of its sources (arbace.attach/crop-sources, the key) holds: neither the base nor src/ would hold it" >&2; bad=1; continue; }
    mkdir -p "$d/src/${p%/*}" && cp -a "$root/$p" "$d/src/$p" || bad=1
    n=$((n + 1))
  done < "$t/loads"
  # the loaded files that are no namespace of the loads (a `load`ed part of one), of arbace_crop_paths, each under the crop's
  # sources as a namespace's file must be, or the program refused (queue 790)
  while read -r sb; do
    p=$sb.ae
    [[ $p == arbace/* && -f $root/$p && ! -e $d/src/$p ]] || continue
    cp=-; for g in "${arbace_crop_paths[@]}"; do [[ $p == $g ]] && { cp=$g; break; }; done
    [ "$cp" != - ] || cp=$(attach_unembedded "$p" "$ex")
    [ "$cp" != - ] || continue
    s=$(while read -r e; do case $p in "$e"|"$e"/*) echo "$e"; break ;; esac; done <<< "$srcs")
    [ -n "$s" ] || { echo "attach: $crop's server loads the file $p (of $cp), which none of its sources (arbace.attach/crop-sources, the key) holds" >&2; bad=1; continue; }
    mkdir -p "$d/src/${p%/*}" && cp -a "$root/$p" "$d/src/$p" || bad=1
    m=$((m + 1))
  done < <(LC_ALL=C sort -u "$t/loaded")
  # the data its reader opens as a resource (attach_resources), copied into src/, which the build embeds (a compiled program
  # runs with no ARBACE_PATH, CR10-A30), each under the crop's sources (queue 791)
  local r=0
  for p in $(attach_resources "$crop"); do
    s=$(while read -r e; do case $p in "$e"|"$e"/*) echo "$e"; break ;; esac; done <<< "$srcs")
    [ -n "$s" ] && [ -f "$root/$p" ] || { echo "attach: $crop's resource $p is not a file under its sources (arbace.attach/crop-sources, the key)" >&2; bad=1; continue; }
    mkdir -p "$d/src/${p%/*}" && cp -a "$root/$p" "$d/src/$p" || bad=1
    r=$((r + 1))
  done
  # what the loads do not show (cr10-compiled-1224): a namespace a loaded file resolves only at a read
  attach_named "$crop" "$t/loaded" "$d/src" "$ex" || bad=1
  rm -rf "$t"
  # the executables its reader runs, built at their keys (attach_built: JavaScript's jsi, queue 792)
  local x=0
  if [ $bad = 0 ]; then x=$(attach_built "$crop" "$d") || bad=1; fi
  [ $bad = 0 ] || { echo "attach: the program of $crop refused (CR10-A28 (a))" >&2; return 1; }
  echo "attach: $crop's program: $n files of arbace_crop_paths or of no base copied into src/$( [ $m = 0 ] || echo ", and $m files they load")$( [ $r = 0 ] || echo ", and $r resource files")$( [ "${x:-0}" = 0 ] || echo ", and $x executables its reader runs")" >&2
}

# Haskell's: the command line's and the pragmas' flags, the messages, the Haddock pass. MLIR's: the ODS predicates, the defs'
# invariants and the verifier's type printer with the canonical printer's normal forms (the messages), LLVM's data layouts
attach_lazy() {
  case $1 in
    haskell) echo arbace.repr.haskell.fileargs arbace.repr.haskell.errors arbace.repr.haskell.haddock ;;
    mlir) echo arbace.mlir.preds arbace.mlir.def-invariants arbace.mlir.verify arbace.repr.mlir.asmprinter arbace.mlir.llvm-import.datalayout ;;
  esac
}

attach_left() {
  # the client's and the server's own tables name every crop's adapter, and the client the check
  echo "arbace.attach.* the other crops' adapters and the check"
  case $1 in
    go) echo "arbace.go.table the writer of the dumper's Go forms (arbace.repr.go.parse/layout-text), a tool's" ;;
    java) echo "arbace.repr.java.javac-read javac's half, loaded only where javac's classes are" ;;
    jvm) echo "arbace.repr.jvm.frames bin/repr-jvm print --frames" ;;
    mlir) echo "arbace.mlir.diag the round trip's judge (arbace.repr.mlir/check-section)"
          echo "arbace.repr.mlir.irdl dialects an --irdl-file gives, a tool's option"
          echo "arbace.repr.mlir.bytecode mlir-opt's and mlir-translate's command lines"
          echo "arbace.mlir.lit.shell the same command lines" ;;
  esac
}

attach_named() {
  local crop=$1 loaded=$2 src=$3 ex=$4 left sb n p l st=0
  left=$(attach_left "$crop" | cut -d' ' -f1)
  while read -r sb; do
    [[ $sb == arbace/* && -f $root/$sb.ae ]] || continue
    # the files the program copies, and the crop's own in the base (repr/go's, repr/c's ...)
    [ -e "$src/$sb.ae" ] || [[ $sb == arbace/repr/$crop/* || $sb == arbace/repr/$crop ]] || continue
    while read -r n; do
      p=arbace/$(echo "${n#arbace.}" | tr . / | tr - _).ae
      [ -f "$root/$p" ] && [ ! -e "$src/$p" ] || continue
      attach_of_no_base "$p" "$ex" || continue
      while read -r l; do [[ $n == $l ]] && continue 2; done <<< "$left"
      echo "attach: $crop's server: $sb.ae names $n, which its loads do not load and no base holds: a read that resolves it would fail in the program (attach_lazy, or attach_left with the reason)" >&2; st=1
    done < <(grep -v '^[[:space:]]*;' "$root/$sb.ae" | grep -oE "('|\(quote |\(symbol \")arbace\.[a-z0-9_.*-]+" | sed 's/^.*arbace\./arbace./; s/[.]$//' | LC_ALL=C sort -u)
  done < <(LC_ALL=C sort -u "$loaded")
  return $st
}

# attach_of_no_base PATH EXCLUDED: whether no base embeds PATH, a file of arbace_crop_paths or of arbace.j2g.embed/excluded
attach_of_no_base() {
  local g
  for g in "${arbace_crop_paths[@]}"; do [[ $1 == $g ]] && return 0; done
  [ "$(attach_unembedded "$1" "$2")" != - ]
}

# attach_built CROP DIR: the executables CROP's reader runs, which no base embeds and the checkout builds (queue 792, CR10-JS2),
# copied into DIR/src/ as resources with their records; prints how many. JavaScript's: jsi, built at its key by the crop's own
# light build (bin/lib/repr-js/build.bash's jsi_build: nothing when its key is unchanged), as src/arbace/attach/js/jsi, and
# src/arbace/attach/js/jsi.edn {:key JSI-KEY :sha256 ITS-SHA-256}, which arbace.attach.js/locate checks before it runs it (the
# key the checkout's, the crop's sources holding jsi's forms, so the program's key moves with them)
attach_built() {
  case $1 in
    js) local k e s
        ( . "$root/bin/lib/repr-js/corpora.bash" && . "$root/bin/lib/repr-js/build.bash" && JSI_EXE= jsi_build ) >&2 \
          || { echo "attach: js's jsi not built (bin/repr-js build)" >&2; return 1; }
        k=$(. "$root/bin/lib/repr-js/corpora.bash" && . "$root/bin/lib/repr-js/build.bash" && jsi_key) || return 1
        e=$root/.tmp/repr-js/jsi/jsi
        [ -x "$e" ] && [ "$(cat "$root/.tmp/repr-js/jsi/key" 2>/dev/null)" = "$k" ] \
          || { echo "attach: js's jsi $e is not at the checkout's jsi key $k (bin/repr-js build)" >&2; return 1; }
        mkdir -p "$2/src/arbace/attach/js" && cp "$e" "$2/src/arbace/attach/js/jsi" || return 1
        s=$(sha256sum < "$2/src/arbace/attach/js/jsi" | cut -c1-64)
        printf '{:key "%s" :sha256 "%s"}\n' "$k" "$s" > "$2/src/arbace/attach/js/jsi.edn"
        echo 1 ;;
    *) echo 0 ;;
  esac
}

# attach_unembedded PATH EXCLUDED: "no base's PREFIX" when PATH lies under one of EXCLUDED's prefixes (one a line, the paths
# arbace.j2g.embed leaves out of every base), else - (review 791's H1)
attach_unembedded() {
  local e
  while read -r e; do [ -n "$e" ] && [[ $1 == "$e"* ]] && { echo "no base's $e"; return 0; }; done <<< "$2"
  echo -
}

# attach_resources CROP: the files CROP's reader opens as resources (RT's baseLoader), one a line, under the checkout: Java's,
# the java.base pack repr/java's read without javac takes its platform from (arbace.repr.java.platform's pack-resource; no
# executable embeds it, bin/lib/version.bash's jdk/platform/ note)
attach_resources() {
  case $1 in java) echo jdk/platform/java.base.decls ;; esac
}

attach_loads() {
  local list=$1 out
  . "$root/bin/lib/version.bash"
  out=$( (cd "$root" && ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 arbace_tool -e "(require 'arbace.string)
(doseq [n (remove empty? (arbace.string/split-lines (slurp \"$list\")))]
  (let [before (set (map ns-name (all-ns)))]
    (try (require (symbol n)) (catch Throwable e (println \"NOTLOADED\" n (.getMessage e))))
    (doseq [m (sort (remove before (map ns-name (all-ns))))] (println \"LOADED\" n m))))
(shutdown-agents)") 2>/dev/null) || { echo "attach: the namespaces of $list not loaded" >&2; return 1; }
  local tag step ns p g cp
  while read -r tag step ns; do
    case $tag in
      NOTLOADED) echo "NOTLOADED $step $ns" ;;
      LOADED) p=arbace/$(echo "${ns#arbace.}" | tr . / | tr - _).ae; [[ $ns == arbace.* && -f $root/$p ]] || p=-
              cp=-
              if [ "$p" != - ]; then for g in "${arbace_crop_paths[@]}"; do [[ $p == $g ]] && { cp=$g; break; }; done; fi
              echo "$step $ns $p $cp" ;;
    esac
  done <<< "$out"
}

attach_embedded() {
  local t exe n bad
  . "$root/bin/lib/program.bash"; . "$root/bin/lib/host.bash"
  exe=$(arbace_host_exe) || return 1
  t=$(mktemp -d "${TMPDIR:-$root/.tmp/tmp}/attach-embedded.XXXXXX") || return 1
  embedded_nss "$exe" > "$t/nss" 2>/dev/null && [ -s "$t/nss" ] || { rm -rf "$t"; echo "attach embedded: no embedded namespaces listed" >&2; return 1; }
  attach_loads "$t/nss" > "$t/loads" || { rm -rf "$t"; return 1; }
  n=$(wc -l < "$t/nss")
  bad=$(awk '$1 == "NOTLOADED" || $4 != "-"' "$t/loads")
  echo "attach embedded: $n embedded namespaces (embedded_nss), $(grep -vc '^NOTLOADED' "$t/loads") namespaces loaded with them"
  rm -rf "$t"
  if [ -n "$bad" ]; then
    echo "$bad" | awk '{print "   FAIL " ($1 == "NOTLOADED" ? "not loaded: " $0 : $2 " (" $3 ", of arbace_crop_paths: " $4 ") loaded by the embedded " $1)}'
    echo "attach embedded: FAIL, $(echo "$bad" | wc -l) namespaces of arbace_crop_paths (or not loaded) in the embedded set's load closure: compiled into the base's aot/ while every key leaves them out (CR10-A28)"
    return 1
  fi
  echo "attach embedded: PASS, no namespace of arbace_crop_paths in the embedded set's load closure (CR10-A28 (a))"
}

attach_build() {
  local crop=$1 key k k2 store d prog log t0 st
  key=$(attach_key "$crop") || return $?; k=${key:0:24}
  store=$(attach_store) || return 1; d=$store/$k
  if [ -x "$d/attach-$crop" ] && [ "$(cat "$d.key" 2>/dev/null)" = "$key" ]; then echo "$d/attach-$crop"; return 0; fi
  mkdir -p "$store" "$root/.tmp/tmp"
  prog=$root/.tmp/attach-exe-prog/$crop log=$store/$k.build.log
  attach_prog "$crop" "$prog" "$key" || { echo "attach: build: the program directory was not made ($prog)" >&2; return 1; }
  t0=$(date +%s)
  echo "attach: build: bin/arbace-go --build-program $prog (crop $crop, key $k; log $log)" >&2
  mkdir -p "$d"
  # ARBACE_ATTACH_TABLES: c2j loads the namespaces in the program's directory, and MLIR's read their tables at load (§17.13)
  (cd "$root" && ARBACE_ATTACH_TABLES=$root bin/arbace-go --build-program "$prog" -o "$d/attach-$crop.new") > "$log" 2>&1; st=$?
  echo "attach: build: exit $st in $(( $(date +%s) - t0 )) s" >> "$log"
  [ $st = 0 ] && [ -x "$d/attach-$crop.new" ] || { tail -20 "$log" >&2; echo "attach: build failed ($log)" >&2; return 1; }
  # review 813's L3: the key read again after the build; a checkout that moved during it is not stored under the first key
  k2=$(attach_key "$crop") || return $?
  [ "$k2" = "$key" ] || { rm -f "$d/attach-$crop.new"; echo "attach: the checkout moved during the build (key $key at its start, $k2 after): not stored" | tee -a "$log" >&2; return 1; }
  mv -f "$d/attach-$crop.new" "$d/attach-$crop" && echo "$key" > "$d.key" || return 1
  echo "$d/attach-$crop"
}

attach_path() {
  local crop=$1 key k store e base others
  key=$(attach_key "$crop") || return $?; k=${key:0:24}
  store=$(attach_store) || return 1; e=$store/$k/attach-$crop
  if [ -x "$e" ] && [ "$(cat "$store/$k.key" 2>/dev/null)" = "$key" ]; then echo "$e"; return 0; fi
  # CR10-A29: the key names the base, so a program built before an edit of the crop's sources or of the base is at another key
  . "$root/bin/lib/version.bash"; base=$(arbace_aot_key "$root")
  others=$(cd "$store" 2>/dev/null && for f in */attach-"$crop"; do [ -x "$f" ] && echo "${f%%/*}"; done | tr '\n' ' ')
  echo "attach: no compiled $crop program at the checkout's key $k (of its sources and the base at ${base:0:24}, CR10-A29) in $store${others:+; its $crop programs there are at other keys: ${others% }} (bin/heavy-lock bin/core-kernel attach build $crop)" >&2
  return 1
}
