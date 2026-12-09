# arbace-2026's history by pin (GG2, doc/GREAT-GREAT-SURVEY.md §3.2; GGS10 (a), GGS11 (a), GGS12 (a), the user 2026-12-09): the
# one resolver for what the tools read of the old history (the frozen tree clojure/ of arbace-for-java-26-v1, the frozen jar's
# tag arbace-for-java-26-v4, the commit the seed was printed from), so that a clone with no history, no old tag and no
# alternates (the fresh repository after the cut, GG4) reads them as a checkout of today's repository does. Modelled on
# bin/lib/jdk26u.bash (JO1). Sourced; reads nothing until called. Defines:
#
#   ARBACE2026_PLACES            where the history is fetched from, tried in order: "main" (the main checkout's own repository,
#                                when it holds the commit: this checkout before the cut, and after it while the old objects stay
#                                under its remote arbace-2026, GGS19 (a)), "mac" (the main checkout's remote mac, the Mac's bare
#                                repository), then GitHub: arbace-2026 (the renamed repository, GG4), then arbace/arbace (today's
#                                repository until the rename: "arbace-2026" is today's repository until then, the same pin
#                                serving before and after the cut). ARBACE2026_REPO (a path or a URL) is the only place when set;
#                                ARBACE2026_OFFLINE=1 tries no URL place (http, https, ssh)
#   arbace2026_pins              the pins, one "NAME COMMIT TREE" a line, git's own object ids (as JDO2 (a) made them for
#                                jdk26u): the commit is fetched by its id and its tree id checked, so a place is a hint, never
#                                the trust
#   arbace2026_pin REF           the pin's line of REF: a pinned name, or a commit (40 hexadecimal digits, or a prefix of 7 or
#                                more of a pinned commit's); status 1 for none
#   arbace2026_store             the store, a bare repository: $ARBACE2026_STORE, else the main checkout's .tmp/arbace-2026.git,
#                                shared by its worktrees and its clean runs' clones (as jdk26u's tree and the seeds are)
#   arbace2026_fetch REF         REF's commit in the store (fetched shallow, git fetch --depth 1, from the first place that has
#                                it, under the store's lock), its tree id checked for a pinned one; prints the commit. An
#                                unpinned 40-digit commit is fetched too (bin/arbace-2026 show, seed-units), said unpinned
#   arbace2026_worktree REF DIR  a detached worktree of the store at REF's commit in DIR (frozen_jar, bin/seed --verify)
#   arbace2026_worktree_remove DIR
#   arbace2026_ancestors_file    test/gate/ancestors-arbace-2026.txt: the commits of arbace-2026 whose rotation runs count
#                                after the cut (GGS12 (a)); bin/lib/gate-run.bash's plan_inputs and bin/gate's rotation_check
#                                add it to git rev-list HEAD
#
# Out of gate_key, gate_rest_key and the javac keys, as bin/lib/jdk26u.bash is (no build reads it, queue 111): what it gives is
# checked by content where it is read (test/frozen-clojure.sha256's tree digest, test/oracle/frozen-jar.sha256, the seed's pin).

arbace2026_lib_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)

ARBACE2026_URL=https://github.com/arbace/arbace-2026
ARBACE2026_PLACES="main mac $ARBACE2026_URL https://github.com/arbace/arbace"

# the pins: NAME COMMIT TREE. arbace-2026-final joins them at the freeze (GG3, GGS2 (a)).
arbace2026_pins() {
  cat <<'EOF'
arbace-for-java-26-v1 38a652de978ef8f6a9f10217c573062e63d0c241 91a501a6ab3dda38648a8990544556b119a7d03e
arbace-for-java-26-v4 d83d62840c418c33a77fb361879b6e2a8fbc7a41 6e74d8ce3d8c0f7d6110520c1dd68d42f044bd30
seed-c8aea390-printed a53c2f839eca58263412ef03ca7b0b3c1412aa23 56e9040a5c1a70bc0dd0857db7e5c2ad8f8af5db
EOF
}

arbace2026_q() { local q=${TMPDIR:-$arbace2026_lib_root/.tmp/tmp}; [ -d "$q" ] || mkdir -p "$q"; echo "$q"; }

# arbace2026_main: the main checkout (a worktree's or the clean run's clone's stripped; else git's common directory's)
arbace2026_main() {
  local r=$arbace2026_lib_root common
  case $r in
    */.tmp/worktrees/*|*/.tmp/gate-clean/*) echo "${r%%/.tmp/*}" ;;
    *) common=$(cd "$r" && git rev-parse --path-format=absolute --git-common-dir 2>"$(arbace2026_q)/arbace2026.err") \
         && [ -d "$common" ] && [ "$(basename "$common")" = .git ] && r=$(dirname "$common")
       echo "$r" ;;
  esac
}

arbace2026_store() { echo "${ARBACE2026_STORE:-$(arbace2026_main)/.tmp/arbace-2026.git}"; }

arbace2026_ancestors_file() { echo "$arbace2026_lib_root/test/gate/ancestors-arbace-2026.txt"; }

arbace2026_pin() {
  local ref=$1 n c t
  [ -n "$ref" ] || return 1
  while read -r n c t; do
    if [ "$ref" = "$n" ] || [ "$ref" = "$c" ]; then echo "$n $c $t"; return 0; fi
    case $ref in [0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f]*) [ "${c#"$ref"}" != "$c" ] && { echo "$n $c $t"; return 0; } ;; esac
  done < <(arbace2026_pins)
  return 1
}

# arbace2026_place_url PLACE COMMIT: the place's URL, or nothing (status 1) when it is not to be tried
arbace2026_place_url() {
  local p=$1 c=$2 main u q
  q=$(arbace2026_q); main=$(arbace2026_main)
  case $p in
    main) git -C "$main" cat-file -e "$c^{commit}" 2>"$q/arbace2026.err" && [ "$(cd "$main" && pwd -P)" != "$(cd "$(arbace2026_store)" 2>"$q/arbace2026.err" && pwd -P)" ] \
            && { echo "file://$main"; return 0; }
          return 1 ;;
    http://*|https://*|ssh://*|*@*:*) [ "${ARBACE2026_OFFLINE:-}" = 1 ] && return 1; echo "$p" ;;
    /*) echo "file://$p" ;;
    file://*) echo "$p" ;;
    *) u=$(git -C "$main" remote get-url "$p" 2>"$q/arbace2026.err") || return 1
       case $u in http://*|https://*|ssh://*|*@*:*) [ "${ARBACE2026_OFFLINE:-}" = 1 ] && return 1; echo "$u" ;; /*) echo "file://$u" ;; *) echo "$u" ;; esac ;;
  esac
}

arbace2026_init() {
  local s; s=$(arbace2026_store)
  [ -d "$s" ] || { mkdir -p "$(dirname "$s")" && git init -q --bare "$s"; } || return 1
  echo "$s"
}

# arbace2026_has COMMIT [TREE]: the store holds the commit (and its tree is TREE)
arbace2026_has() {
  local s q; s=$(arbace2026_store); q=$(arbace2026_q)
  [ -d "$s" ] && git -C "$s" cat-file -e "$1^{commit}" 2>"$q/arbace2026.err" || return 1
  [ -z "${2:-}" ] || [ "$(git -C "$s" rev-parse "$1^{tree}" 2>"$q/arbace2026.err")" = "$2" ]
}

arbace2026_fetch() {
  local ref=$1 n c t s q places p u why=
  q=$(arbace2026_q)
  if read -r n c t < <(arbace2026_pin "$ref"); then :
  elif printf '%s\n' "$ref" | grep -qx '[0-9a-f]\{40\}'; then n=unpinned c=$ref t=
  else echo "arbace-2026: $ref is no pinned name or commit (bin/lib/arbace2026.bash's pins) nor a 40-digit commit" >&2; return 1; fi
  s=$(arbace2026_init) || { echo "arbace-2026: cannot make the store $(arbace2026_store)" >&2; return 1; }
  (
    flock 9
    if arbace2026_has "$c" "$t"; then exit 0; fi
    if [ -n "$t" ] && git -C "$s" cat-file -e "$c^{commit}" 2>"$q/arbace2026.err"; then
      echo "arbace-2026: the store's $c has the tree $(git -C "$s" rev-parse "$c^{tree}"), the pin's $t: refused" >&2; exit 1
    fi
    places=${ARBACE2026_REPO:-$ARBACE2026_PLACES}
    for p in $places; do
      u=$(arbace2026_place_url "$p" "$c") || continue
      if GIT_TERMINAL_PROMPT=0 git -C "$s" fetch -q --depth 1 --no-tags "$u" "$c" 2>"$q/arbace2026-fetch.err"; then
        if [ -n "$t" ] && [ "$(git -C "$s" rev-parse "$c^{tree}" 2>"$q/arbace2026.err")" != "$t" ]; then
          echo "arbace-2026: $c from $u has the tree $(git -C "$s" rev-parse "$c^{tree}"), the pin's $t: refused" >&2; exit 1
        fi
        git -C "$s" update-ref "refs/pins/$n-${c:0:12}" "$c" || exit 1
        echo "arbace-2026: $n $c fetched from $u$([ -n "$t" ] && echo ", its tree $t the pin's" || echo " (unpinned: no tree id to check)")" >&2
        exit 0
      fi
      why="$why; $u: $(grep -v '^ *$' "$q/arbace2026-fetch.err" | tail -1)"
    done
    echo "arbace-2026: $n $c in no place (${places// /, }${ARBACE2026_OFFLINE:+; ARBACE2026_OFFLINE=1: no URL tried})${why:+: ${why#; }}" >&2
    exit 1
  ) 9> "$s.lock" || return 1
  echo "$c"
}

arbace2026_worktree() {
  local ref=$1 dir=$2 c s q
  q=$(arbace2026_q)
  c=$(arbace2026_fetch "$ref") || return 1
  s=$(arbace2026_store)
  git -C "$s" worktree prune 2>"$q/arbace2026.err"
  rm -rf "$dir"
  git -C "$s" worktree add -q --detach "$dir" "$c" 2>"$q/arbace2026-wt.err" \
    || { echo "arbace-2026: no worktree of $c in $dir: $(tail -1 "$q/arbace2026-wt.err")" >&2; return 1; }
}

arbace2026_worktree_remove() {
  local s q; s=$(arbace2026_store); q=$(arbace2026_q)
  git -C "$s" worktree remove --force "$1" 2>"$q/arbace2026.err"; rm -rf "$1"
  git -C "$s" worktree prune 2>"$q/arbace2026.err"; return 0
}
