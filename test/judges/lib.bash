# The planted cases of queue 871's step 5 (after-tag items 212 to 215): each crop's round-trip judge held to three rules,
# 1. two empty or missing sides never compare equal (a side another step wrote, with no text, is no reading);
# 2. a job that dies without its line fails the count (the rows are held to the plan);
# 3. a known row names the status it expects, and any other status fails.
# Sourced by test/judges/CROP.bash with $here set to the checkout. Each case prints `caught: CASE` when the judge holds
# the rule and `MISSED: CASE` when it does not; the script exits 1 when a case is missed. JUDGES_BASE=REV runs the cases
# with the files a script names (judges_overlay) as they are at REV, first on ARBACE_PATH: at the base of a fix its cases
# are missed, at its tip caught. JUDGES_BASE=DIR (a directory) takes those files from DIR where it holds them, the
# checkout's otherwise: a mutant of a fix, whose cases must be missed. No host toolchain, no network: the cases are
# fabricated sides and stubbed rows.
set -uo pipefail
root=$here
. "$here/bin/lib/tmpdir.bash"
. "$here/bin/lib/host.bash"
exe=$(arbace_host_exe) || exit 2
scratch=$(mktemp -d "$here/.tmp/judges.XXXXXX") || exit 2
trap 'rm -rf "$scratch"' EXIT
ulimit -v 8388608 2>/dev/null; ulimit -f 204800 2>/dev/null
apath=$here
missed=0
caught() { echo "caught: $1"; }
missed() { echo "MISSED: $1"; missed=$((missed + 1)); }
# judge CASE RULE-HELD: CASE caught when the status RULE-HELD is 0
judge() { if [ "$2" = 0 ]; then caught "$1"; else missed "$1"; fi; }
# judges_copy PATH TO: PATH as JUDGES_BASE has it: a revision's (git show), or, when JUDGES_BASE is a directory (a mutant:
# the fix round of 871), that directory's copy of PATH when it holds one, else the checkout's
judges_copy() {
  if [ -d "$JUDGES_BASE" ]; then
    if [ -f "$JUDGES_BASE/$1" ]; then cp "$JUDGES_BASE/$1" "$2"; else cp "$here/$1" "$2"; fi
  else git -C "$here" show "$JUDGES_BASE:$1" > "$2"; fi
}
# judges_overlay PATH...: with JUDGES_BASE, the checkout's PATHs as they are at that revision (or in that directory), first
# on ARBACE_PATH
judges_overlay() {
  [ -n "${JUDGES_BASE:-}" ] || return 0
  local f
  for f in "$@"; do
    mkdir -p "$scratch/base/$(dirname "$f")"
    judges_copy "$f" "$scratch/base/$f" || exit 2
  done
  apath=$scratch/base:$here
}
# base_file PATH: the file to run, the checkout's or (JUDGES_BASE) the revision's copy
base_file() {
  if [ -n "${JUDGES_BASE:-}" ]; then
    mkdir -p "$scratch/base/$(dirname "$1")"
    [ -f "$scratch/base/$1" ] || judges_copy "$1" "$scratch/base/$1" || exit 2
    chmod +x "$scratch/base/$1"; echo "$scratch/base/$1"
  else echo "$here/$1"; fi
}
# ae ARG...: stage 0 with the checkout's sources (the overlay's first)
# A run that ends by neither 0 nor 1, no judge's answer (killed, a panic), is kept in $scratch/no-answer, and judges_end fails: until
# gate-asked-0102 a judge killed on a planted case was "caught", its status not 0
ae() {
  local st=0; ARBACE_PATH=$apath "$exe" "$@" || st=$?
  [ "$st" -le 1 ] || printf 'status %s: %s\n' "$st" "$(tr '\n\t' '  ' <<< "$*" | cut -c1-200)" >> "$scratch/no-answer"
  return "$st"
}
judges_end() {
  [ ! -s "$scratch/no-answer" ] || { sed 's/^/FAIL a run that is no answer: /' "$scratch/no-answer"; missed=$((missed + 1)); }
  echo "$(basename "$0" .bash)${JUDGES_BASE:+ at $JUDGES_BASE}: $missed missed"
  [ "$missed" = 0 ]
}
