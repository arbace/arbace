# Shared by the scripts that run Arbace's tools and checks (bin/repr-clojure, bin/clojure-tests, bin/repr-go's
# checks, bin/j2g-check, ...). Sourced, with $root set to the repository root. Defines:
#
#   arbace_tool [-p DIR]... [-s NS]... [-D NAME=VALUE]... ARG...
#                   runs Arbace's Go executable, the host of the tools (bin/lib/host.bash's
#                   arbace_host_exe: ARBACE_HOST_EXE, else stage 0 built from the Go seed), with
#                   ARG... (e.g. -m NS ARGS..., -e EXPR, a script), from the current directory.
#                   ARBACE_PATH is the checkout ($root), then each -p DIR (test/, a scratch tree),
#                   then the caller's ARBACE_PATH. The tools j2g, repr/go, repr/clojure and c2j are
#                   embedded in the executable and compiled since standalone S6 (SA133); a source
#                   of theirs on ARBACE_PATH that differs from the embedded copy is loaded from it
#                   instead, evaluated (RT.toolSource), so a change in the checkout runs until the
#                   next build. A tool's namespace that is equal to its embedded copy but requires a changed one,
#                   directly or not, is loaded from the checkout too (bin/lib/whole-load.ae, tokcast-1230: compiled, it
#                   would keep the changed one's old classes, constants and macros); an unchanged tree
#                   runs compiled. The rest (arbace.repr.java, test/'s) is not embedded and loads from the
#                   checkout's sources, as all the tools did on the JVM's target/stage2 until S4
#                   and on the executable until S6.
#                   -s NS loads an embedded namespace from the checkout instead (its file under
#                   $root, by load-file, then marked loaded, so that requires keep it): the
#                   executable's embedded sources come before ARBACE_PATH, and a tool embedded
#                   with them (repr/clojure) must run as checked out, not as the executable was built; the
#                   namespaces in the order of their requires. -D sets a system property before
#                   ARG... (as the JVM's -D did; the executable takes no -D). The exit status is
#                   the executable's.
#   repr_clojure_sources
#                   the arguments -s NS... of arbace_tool for repr/clojure (doc/REPR-CLOJURE.md),
#                   embedded in the executable, from the checkout
#   frozen_clojure  prints the directory holding the frozen reference tree clojure/ (upstream
#                   Clojure and ASM sources with their javac classes), extracted once from the
#                   freeze tag arbace-for-java-26-v1 into .tmp/frozen/ (since GG2, doc/GREAT-GREAT-SURVEY.md
#                   §3.2, GGS10 (a): the tag's commit from arbace-2026's history by pin, bin/lib/arbace2026.bash's
#                   store, fetched when absent, its tree id checked, so a clone with no old tag reads it): repr/java's
#                   regression corpus, the Java forms tests' javac classes, the reference runs
#                   of Clojure's suite. Re-extracted when the tag
#                   moves or when the extracted clojure/ is not the tree pinned by
#                   test/frozen-clojure.sha256 (the digest of its files' content, tree_digest:
#                   the .rev marker alone is not trusted, a tree that lost files is extracted
#                   again, a tag re-pointed at another tree fails). Its classes are dated after its sources, so javac does not recompile
#                   them.

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
repr_clojure_sources=(-s arbace.repr.clojure.text -s arbace.repr.clojure.rename -s arbace.repr.clojure.rules -s arbace.repr.clojure)

arbace_tool() {
  local exe path=$root init=() srcs="" kv f n
  while [ $# -gt 0 ]; do
    case $1 in
      -p) path=$path:$2; shift 2 ;;
      -s) f=$root/$(echo "$2" | tr .- /_).ae
          [ -f "$f" ] || { echo "arbace_tool: no $f for $2" >&2; return 2; }
          srcs="$srcs [$2 \"$f\"]"; shift 2 ;;
      -D) kv=$2; n=${kv%%=*}
          init+=(-e "(do (System/setProperty \"$n\" \"$(printf '%s' "${kv#*=}" | sed 's/\\/\\\\/g; s/"/\\"/g')\") nil)")
          shift 2 ;;
      *) break ;;
    esac
  done
  [ -n "$srcs" ] && init+=(-e "(doseq [[n f] '[$srcs]] (load-file f) (dosync (commute @#'arbace.core/*loaded-libs* conj n)))")
  . "$root/bin/lib/host.bash"
  exe=$(arbace_host_exe) || return 1
  path=$path${ARBACE_PATH:+:$ARBACE_PATH}
  # the first form: an embedded namespace equal to the checkout's over one that is changed there is loaded from the checkout too
  # (the next line does nothing: gate.sourced reads it as a source, so whole-load.ae is an input of every step that reads this library)
  : '. bin/lib/whole-load.ae'
  [ $# -gt 0 ] && init=(-e "(load-file \"$root/bin/lib/whole-load.ae\")" "${init[@]}")
  # a store of units (SPEC §39.2): the stamp of the sources, taken before the program loads them, or the store is not used
  if [ -n "${ARBACE_UNIT_STORE:-}${ARBACE_NATIVE_STORE:-}" ] && [ -z "${ARBACE_CODE_STAMP:-}" ]; then
    . "$root/bin/lib/code-stamp.bash"
    local ARBACE_CODE_STAMP; ARBACE_CODE_STAMP=$(arbace_code_stamp "$path" "$root/test/core") || return 1
    export ARBACE_CODE_STAMP
  fi
  ARBACE_PATH=$path "$exe" "${init[@]}" "$@"
}

# controls_listed WHO FILE: FILE (a process substitution will do) lists a negative control at least, the one refusal of a check
# whose control list is empty: its loop over the list would run no control and say nothing. A line that is blank, a note (`#`,
# `;`) or a `_check/` twin, which must pass, is none. Else, or when FILE cannot be read, a FAIL line and status 1, for the
# caller's count of failures. A control the list holds and this run leaves (its subject not among an essential list) is said by
# its own loop, not here. A list that states it holds none (test/haskell/lib-check-controls-PKG.tsv) is not brought here.
controls_listed() {
  local st=0
  awk '!/^[[:space:]]*([#;]|$)/ && !/^[[:space:]]*_check\// { n = 1 } END { exit n ? 0 : 3 }' "$2" || st=$?
  [ "$st" != 0 ] || return 0
  echo "   FAIL $1: ${2#"$root/"} lists no negative control: nothing shows that the check can fail"
  return 1
}

# tree_digest DIR: the sha256 of the sorted list of the sha256 and path of every file under DIR
tree_digest() { (cd "$1" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-64); }

frozen_clojure() {
  local tag=arbace-for-java-26-v1 dir=$root/.tmp/frozen rev tmp want pin=$root/test/frozen-clojure.sha256
  want=$(sed -n 's/^\([0-9a-f]\{64\}\)  clojure$/\1/p' "$pin" 2>&1) || want=
  if [ -z "$want" ]; then echo "no digest of clojure/ pinned in $pin" >&2; return 1; fi
  # GG2 (GGS10 (a)): the tag's commit from arbace-2026's history by pin (bin/lib/arbace2026.bash), not this repository's tags
  . "$root/bin/lib/arbace2026.bash"
  mkdir -p "$root/.tmp"
  if ! rev=$(arbace2026_fetch "$tag" 2>"$root/.tmp/frozen-fetch.err"); then
    echo "the frozen clojure/ comes from arbace-2026's $tag, which no place serves:" \
         "$(tail -1 "$root/.tmp/frozen-fetch.err") (bin/arbace-2026 fetch $tag)" >&2
    return 1
  fi
  local store; store=$(arbace2026_store)
  # one extraction at a time: concurrent checks (bin/gate) share .tmp/frozen
  exec 8> "$root/.tmp/frozen.lock"
  flock 8
  if [ "$([ -f "$dir/.rev" ] && cat "$dir/.rev")" != "$rev" ] || [ ! -d "$dir/clojure" ] ||
     [ "$(tree_digest "$dir/clojure")" != "$want" ]; then
    tmp=$(mktemp -d "$root/.tmp/frozen.XXXXXX") || { flock -u 8; return 1; }
    if ! git -C "$store" archive --format=tar "$rev" clojure | tar -x -C "$tmp"; then
      echo "could not extract clojure/ from $tag" >&2
      rm -rf "$tmp"
      flock -u 8
      return 1
    fi
    if [ "$(tree_digest "$tmp/clojure")" != "$want" ]; then
      echo "the clojure/ of $tag ($rev) is not the pinned tree: its digest is $(tree_digest "$tmp/clojure")," \
           "$pin has $want" >&2
      rm -rf "$tmp"
      flock -u 8
      return 1
    fi
    find "$tmp/clojure" -name '*.class' -exec touch {} +
    echo "$rev" > "$tmp/.rev"
    rm -rf "$dir"
    mv -T "$tmp" "$dir" || { rm -rf "$tmp"; flock -u 8; return 1; }
  fi
  flock -u 8
  echo "$dir"
}
