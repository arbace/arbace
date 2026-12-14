# jdk26u's tree by its pin (doc/JDK-OPTIONAL-SURVEY.md, JO1; JDO1 (b), JDO2 (a), JDO3 (a), the user 2026-12-02): the one
# resolver the tools share for where jdk26u's sources and tests are. Sourced; reads nothing until called. Defines:
#
#   JDK26U_COMMIT, JDK26U_TREE   the pin: jdk26u's commit (jdk/javac/platform.sha256's "jdk26u at COMMIT,") and its tree id,
#                                git's own object ids, so the same check holds for the fetch, a local checkout, an archive
#                                or a mirror (`git rev-parse HEAD^{tree}`, or `git write-tree` of an unpacked archive)
#   jdk26u_root                  the tree the tools read, the first of: $JDK when set (taken as it is: the caller asked for
#                                it, and the tools that need the pin check its commit, as before); the local checkout
#                                ($ARBACE_JDK26U_CHECKOUT, default /root/jdk26u) when its HEAD is the pinned commit; the
#                                fetched tree, jdk26u_store/COMMIT, when bin/jdk26u fetch or check verified it there (the
#                                stamp beside it, COMMIT.verified, names the commit and the tree id, and its HEAD is the
#                                commit);
#                                else status 1 and a message naming bin/jdk26u fetch
#   jdk26u_dir                   jdk26u_root quietly, else the fetched tree's place (where bin/jdk26u fetch would put it):
#                                the default of the scripts whose verbs read jdk26u only in part, so that a missing tree
#                                fails on the path that names where it belongs (status 0)
#   jdk26u_store                 where the fetched trees are: $ARBACE_JDK26U_STORE, else the main checkout's .tmp/jdk26u,
#                                shared by its worktrees and its clean runs' clones (as Scheme's corpora are)
#   jdk26u_fetched               the fetched tree's place, jdk26u_store/COMMIT
#   jdk26u_platform_commit       the commit jdk/javac/platform.sha256 names (bin/jdk26u check holds JDK26U_COMMIT to it)
#
# Out of gate_key, gate_rest_key and the javac keys (JDO10 (a), with the libraries no build reads, queue 111): the gate keys it
# with the pin jdk/javac/platform.sha256 (test/gate/plan.ae), which every step that reads jdk26u declares.

JDK26U_COMMIT=baf63fbe42b8758448fee570a9d9bb914272d259
JDK26U_TREE=6620560f9141cd8d5f42152b03fa7232d720fc76
JDK26U_URL=https://github.com/openjdk/jdk26u

jdk26u_lib_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)

jdk26u_store() {
  if [ -n "${ARBACE_JDK26U_STORE:-}" ]; then echo "$ARBACE_JDK26U_STORE"; return 0; fi
  local r=$jdk26u_lib_root common
  case $r in
    */.tmp/worktrees/*|*/.tmp/gate-clean/*) echo "${r%%/.tmp/*}/.tmp/jdk26u" ;;
    *) common=$(cd "$r" && git rev-parse --path-format=absolute --git-common-dir 2>&1) \
         && [ -d "$common" ] && [ "$(basename "$common")" = .git ] && r=$(dirname "$common")
       echo "$r/.tmp/jdk26u" ;;
  esac
}

jdk26u_fetched() { echo "$(jdk26u_store)/$JDK26U_COMMIT"; }

jdk26u_platform_commit() {
  sed -n 's/^# jdk26u at \([0-9a-f]\{40\}\),.*/\1/p' "$jdk26u_lib_root/jdk/javac/platform.sha256" | head -1
}

# jdk26u_head DIR: DIR's HEAD commit, or nothing (no git work tree there)
jdk26u_head() {
  [ -e "$1/.git" ] || return 1
  git -C "$1" rev-parse -q --verify 'HEAD^{commit}' 2>&1 | grep -x '[0-9a-f]\{40\}'
}

# jdk26u_stamped DIR: DIR is a fetched tree bin/jdk26u verified at the pin (its stamp DIR.verified), its HEAD still the commit
jdk26u_stamped() {
  [ -f "$1.verified" ] && [ "$(cat "$1.verified")" = "$JDK26U_COMMIT $JDK26U_TREE" ] \
    && [ "$(jdk26u_head "$1")" = "$JDK26U_COMMIT" ]
}

jdk26u_root() {
  if [ -n "${JDK:-}" ]; then echo "$JDK"; return 0; fi
  local c=${ARBACE_JDK26U_CHECKOUT:-/root/jdk26u} f
  if [ "$(jdk26u_head "$c")" = "$JDK26U_COMMIT" ]; then echo "$c"; return 0; fi
  f=$(jdk26u_fetched)
  if jdk26u_stamped "$f"; then echo "$f"; return 0; fi
  echo "jdk26u: no tree at the pin $JDK26U_COMMIT (JDK unset, $c not at it, nothing verified at $f): bin/jdk26u fetch" >&2
  return 1
}

jdk26u_dir() {
  local q=${TMPDIR:-$jdk26u_lib_root/.tmp/tmp}
  [ -d "$q" ] || mkdir -p "$q"
  jdk26u_root 2>"$q/jdk26u.discard" || jdk26u_fetched
}
