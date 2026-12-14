# go-whim's tree by its pin (the user, 2026-12-10, after /root/go-whim was retired from the host): the one resolver the C, Scheme
# and OCaml readers share for where go-whim's sources are (crefactor/ for C, whiml/ for OCaml, whimsical/ for Scheme, as
# test/{c,ocaml,scheme}/corpora.edn pin them). Sourced; reads nothing until called. Modelled on bin/lib/jdk26u.bash. Defines:
#
#   GOWHIM_COMMIT, GOWHIM_TREES  the pin: go-whim's commit and, for each path the readers read, its tree id (git's own object
#                                ids: "PATH=TREE" words); the same in the three corpora files, which bin/go-whim test holds to
#   gowhim_root                  the tree the readers read, the first of: $GOWHIM when set (taken as it is: the caller asked
#                                for it); the local checkout ($ARBACE_GOWHIM_CHECKOUT, default ../go-whim of the main checkout)
#                                when its HEAD is the pinned commit; the fetched tree, gowhim_store/COMMIT, when bin/go-whim
#                                fetch or check verified it there (the stamp COMMIT.verified); else status 1 naming bin/go-whim fetch
#   gowhim_dir                   gowhim_root quietly, else the fetched tree's place (status 0): the default of scripts whose
#                                verbs fail on the path that names where it belongs
#   gowhim_store                 where the fetched trees are: $ARBACE_GOWHIM_STORE, else the main checkout's .tmp/go-whim, shared
#                                by its worktrees and its clean runs' clones
#   gowhim_fetched               the fetched tree's place, gowhim_store/COMMIT
#
# Out of every key: bin/lib/crops/ is the crops' script libraries (bin/lib/version.bash's arbace_crop_paths).

GOWHIM_COMMIT=80c49bf53cd6340487ac623f3d6d135b77ac1db6
GOWHIM_URL=https://github.com/arbace/go-whim
GOWHIM_TREES="crefactor/cc=7df4827ccebe519cc06945dd5da4994b2b6d73d1 crefactor/c23conf=0e76ebde5d3fa462d7afd0b649c90c5a4593e31b crefactor/c23conf/testdata=51e5218b0f2f59d9a3ded74d2171b797d40e0f72 crefactor/cemit=c0f8bd96a8cb08c58d61334438ade71ca2ac9693 crefactor/clisp=53686a7892f1885a06c50ef712996ce7ebe278e4 whiml=28bd9e102b14e49cb19dd655060dc6c8647bb34a whimsical=9738db483cad98a6639aba5b6721d10f4403bd56"

gowhim_lib_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)

# the main checkout: a worktree's or a clean run's clone's (also of a worktree) is its main checkout's
gowhim_main() {
  local r=$gowhim_lib_root
  r=${r%%/.tmp/gate-clean/*}; r=${r%%/.tmp/worktrees/*}
  echo "$r"
}

gowhim_store() {
  if [ -n "${ARBACE_GOWHIM_STORE:-}" ]; then echo "$ARBACE_GOWHIM_STORE"; return 0; fi
  echo "$(gowhim_main)/.tmp/go-whim"
}

gowhim_fetched() { echo "$(gowhim_store)/$GOWHIM_COMMIT"; }

# gowhim_head DIR: DIR's HEAD commit, or nothing
gowhim_head() {
  [ -e "$1/.git" ] || return 1
  git -C "$1" rev-parse -q --verify 'HEAD^{commit}' 2>&1 | grep -x '[0-9a-f]\{40\}'
}

gowhim_stamped() {
  [ -f "$1.verified" ] && [ "$(cat "$1.verified")" = "$GOWHIM_COMMIT" ] && [ "$(gowhim_head "$1")" = "$GOWHIM_COMMIT" ]
}

gowhim_root() {
  if [ -n "${GOWHIM:-}" ]; then echo "$GOWHIM"; return 0; fi
  local c=${ARBACE_GOWHIM_CHECKOUT:-$(cd "$(gowhim_main)/.." && pwd)/go-whim} f
  if [ "$(gowhim_head "$c")" = "$GOWHIM_COMMIT" ]; then echo "$c"; return 0; fi
  f=$(gowhim_fetched)
  if gowhim_stamped "$f"; then echo "$f"; return 0; fi
  echo "go-whim: no tree at the pin $GOWHIM_COMMIT (GOWHIM unset, $c not at it, nothing verified at $f): bin/go-whim fetch" >&2
  return 1
}

gowhim_dir() { gowhim_root 2>/dev/null || gowhim_fetched; }
