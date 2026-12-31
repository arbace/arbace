#!/bin/bash
# The guard of $root (queue 638, the user's ruling of 2026-12-10; bin/lib/root-guard.bash): every library of bin/lib/ that
# names $root loads only with $root the checkout, so that one sourced by hand with $root unset, empty, /, relative or another
# directory writes nothing (four times in the week of 2026-12-06 such a library wrote $root/.tmp/... as /.tmp/...).
#  1. coverage: every bin/lib/**/*.bash that names $root carries the guard line (". .../root-guard.bash && arbace_root_guard ||
#     return 1") or is one of the exclusions below, each with its reason; the guard line sources root-guard.bash by the path
#     relative to the library itself.
#  2. each guarded library sourced in a subshell, from a scratch directory under TMPDIR, with TMPDIR unset and root relative
#     (x, a directory there that looks like a checkout: x/bin/lib, x/.git), then a directory without the checkout (absolute,
#     with bin/lib and no .git), then unset, empty and /: each refused (status 1, one line naming the library), nothing written
#     in the scratch directory, none of the libraries' functions defined, and /.tmp as it was. The cases that would write
#     under / run only after the relative one refused (a library without its guard is then a failure, never a write to /).
#  3. arbace_root_guard accepts the checkout, a fabricated checkout (bin/lib and .git) and an archive (bin/lib and VERSION);
#     arbace_work_dir makes a relative work directory absolute and refuses /, an empty one and one under /.tmp.
#  4. negative control: the same judge on a copy of tmpdir.bash without its guard line, root=x from the scratch directory, must
#     find the write (x/.tmp/tmp inside the scratch directory, never /): a judge that passes it fails the test.
#  5. tmpdir.bash refuses a TMPDIR that is not absolute, is /, or is missing outside the checkout (status 2, nothing made), run
#     through a real caller, bin/llvmi (leftovers-1222 row 43 and its review)
#  6. each pin library that writes "$TMPDIR/..." sourced by hand with TMPDIR unset makes sure of TMPDIR (tmpdir.bash): the
#     checkout's .tmp/tmp, nothing written outside it
# Seconds. Usage: test/gate/root-guard-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
S=$(mktemp -d "$TMPDIR/root-guard-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$S"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
slash_before=$(ls -la /.tmp 2>&1)

# the libraries that name $root and are not guarded, and why (each still names $root only as below)
excluded="
version.bash        reads under \$root (its functions' ROOT, and the kernel's sources for a key under a switch), writes nothing
cppi/own-host.bash  sources host.bash, which is guarded; writes under TMPDIR and its caller's OUT alone
gate-cache.bash     root is its functions' argument (local root=\$1), not the caller's
cover.bash          root is its functions' argument (local root=\$1), not the caller's
javac-key.bash      reads under \$root (the checkout's key), writes nothing
limit.bash          reads \$root/test/goi/timeouts.txt, writes nothing
heavy.bash          names \$root in its header only
ci/budget.bash      reads \${root:-.}/test/c/check-budget.edn, writes nothing
cppi/runprog.bash   passes \$root/bin/lib/limit.bash to bash, writes nothing
core/judged.bash    takes \$root/ off the names it prints, writes nothing
oi/corpus.bash      reads \$root/bin/lib/oi/*.awk, writes nothing
cppi/route.bash     sources repr-cpp/sysroot.bash, which is guarded
tls-checks.bash     builds into its argument from \$root/tools/tlsserver, writes nothing under \$root
rv64i/env.bash      sets root itself, from its own path
rv64i/go-check.bash an executable (rv64i's verb), its root from env.bash
rv64i/goroot-check.bash an executable (rv64i's verb), its root from env.bash
rv64i/guest-goroot.bash an executable taking ROOT, which it checks with arbace_root_guard
attach/standin.bash an executable (bin/core-kernel attach standin), which sets root itself, from its own path
jsi/ccomp.bash      an executable (the Bun host's C libraries), which sets root itself, from its own path
root-guard.bash     the guard itself
"
guard_re='^\. "\$\{BASH_SOURCE\[0\]%/\*\}/(\.\./)*root-guard\.bash" && arbace_root_guard \|\| return 1'

# 1. coverage
libs=() miss=0
while IFS= read -r f; do
  rel=${f#"$here"/bin/lib/}
  grep -q '\$root\|\${root' "$f" || continue
  if grep -qE "$guard_re" "$f"; then
    # the relative path of the guard: ../ once per directory below bin/lib
    d=${rel%/*}; [ "$d" = "$rel" ] && up="" || up=$(sed 's|[^/]*|..|g; s|$|/|' <<< "$d")
    if grep -qF ". \"\${BASH_SOURCE[0]%/*}/${up}root-guard.bash\"" "$f"; then libs+=("$rel")
    else no "$rel: the guard is not sourced as \${BASH_SOURCE[0]%/*}/${up}root-guard.bash"; miss=1; fi
  elif grep -qE "^${rel//./\\.} " <<< "$excluded"; then :
  else no "$rel names \$root but has no guard line and no exclusion"; miss=1; fi
done < <(find "$here/bin/lib" -name '*.bash' | LC_ALL=C sort)
[ "$miss" = 0 ] && ok "coverage: ${#libs[@]} libraries guarded, the rest of those naming \$root excluded with a reason"
[ "${#libs[@]}" -ge 60 ] || no "only ${#libs[@]} guarded libraries found"

# judge LIB CASE ROOTSPEC: source LIB from a fresh scratch directory with TMPDIR unset and root as ROOTSPEC says
# (unset, empty, or a value); 0 when refused, nothing written there and no function defined, else 1 with the reason in $why
mkdir -p "$S/nock/bin/lib"   # a directory without the checkout: bin/lib, no .git, no VERSION
judge() {
  local lib=$1 case=$2 spec=$3 d out st before after fns
  d=$S/run/$case; rm -rf "$d"; mkdir -p "$d/x/bin/lib" "$d/x/.git"
  before=$(cd "$d" && find . | LC_ALL=C sort; ls -la "$S/nock" | sed 1d)
  out=$(cd "$d" && env -u TMPDIR -u root RG_SPEC="$spec" RG_LIB="$lib" bash -c '
    case $RG_SPEC in unset) ;; empty) root= ;; *) root=$RG_SPEC ;; esac
    unset RG_SPEC; f0=$(declare -F | sort)
    . "$RG_LIB"; st=$?
    echo "status=$st functions=$(comm -13 <(echo "$f0") <(declare -F | sort) | sed "s/^declare -f //" | grep -vx "arbace_root_guard\|arbace_work_dir" | tr "\n" " ")"' 2>&1); st=$?
  after=$(cd "$d" && find . | LC_ALL=C sort; ls -la "$S/nock" | sed 1d)
  why=
  case $out in *"status=1 functions=") ;; *) why="not refused ($(tail -1 <<< "$out"))" ;; esac
  # (functions=: none but root-guard.bash's own, arbace_root_guard and arbace_work_dir)
  [ -z "$why" ] && [ "$(grep -c 'refused' <<< "$out")" = 1 ] || why=${why:-"not one line of refusal: $out"}
  [ -n "$why" ] || grep -qF "${lib##*/bin/lib/}: refused: " <<< "$out" || why="the refusal does not name ${lib##*/bin/lib/}: $out"
  [ "$before" = "$after" ] || why="${why:+$why; }wrote in its directory: $(diff <(echo "$before") <(echo "$after") | grep '^>' | head -3 | tr '\n' ' ')"
  [ "$(ls -la /.tmp 2>&1)" = "$slash_before" ] || why="${why:+$why; }/.tmp changed"
  [ -z "$why" ]
}
for lib in "${libs[@]}"; do
  p=$here/bin/lib/$lib
  if ! judge "$p" relative x; then no "$lib with root=x (relative): $why; the cases under / not run"; continue; fi
  fails=
  judge "$p" nock "$S/nock" || fails="$fails; a directory without the checkout: $why"
  judge "$p" unset unset || fails="$fails; unset: $why"
  judge "$p" empty empty || fails="$fails; empty: $why"
  judge "$p" slash / || fails="$fails; /: $why"
  judge "$p" slashdot /. || fails="$fails; /.: $why"
  if [ -n "$fails" ]; then no "$lib:${fails#;}"; else ok "$lib refused root relative, without the checkout, unset, empty, / and /."; fi
done

# 3. the guard's own accepting side, and arbace_work_dir
mkdir -p "$S/fake/bin/lib" "$S/fake/.git" "$S/arch/bin/lib"; : > "$S/arch/VERSION"
g() { (root=$1; . "$here/bin/lib/root-guard.bash"; arbace_root_guard t 2>&1); }
[ -z "$(g "$here")" ] && ok "the checkout accepted" || no "the checkout refused: $(g "$here")"
[ -z "$(g "$S/fake")" ] && ok "a fabricated checkout (bin/lib, .git) accepted" || no "the fabricated checkout refused"
[ -z "$(g "$S/arch")" ] && ok "an archive (bin/lib, VERSION) accepted" || no "the archive refused"
grep -q '^t: refused: ' <<< "$(g "$S/nock")" && ok "the message names the library (t)" || no "message: $(g "$S/nock")"
wd() { (cd "$S" && . "$here/bin/lib/root-guard.bash" && arbace_work_dir W "$1" 2>/dev/null); }
[ "$(wd rel/w)" = "$S/rel/w" ] && ok "arbace_work_dir: a relative work directory made absolute against \$PWD" || no "arbace_work_dir rel/w: $(wd rel/w)"
[ "$(wd /abs/w)" = /abs/w ] && ok "arbace_work_dir: an absolute one kept" || no "arbace_work_dir /abs/w: $(wd /abs/w)"
for w in "" / /.tmp/jvmi //.tmp/x; do
  if wd "$w" > /dev/null; then no "arbace_work_dir accepted '$w'"; else ok "arbace_work_dir refused '$w'"; fi
done

# 4. negative control: tmpdir.bash without its guard, root=x from the scratch directory: the judge must see the write (its refusal
#    of a TMPDIR that is not absolute, section 5's, dropped too: else x/.tmp/tmp, relative, is refused before the write)
c=$S/control/lib; mkdir -p "$c"
grep -vE "$guard_re" "$here/bin/lib/tmpdir.bash" | sed '/^arbace_tmpdir_why=$/,/^fi$/d' > "$c/tmpdir.bash"
if judge "$c/tmpdir.bash" control x; then no "control: tmpdir.bash without its guard passed the judge (root=x)"
else
  case $why in *"wrote in its directory"*"./x/.tmp"*) ok "control: tmpdir.bash without its guard fails the judge, its write seen ($why)" ;;
    *) no "control: failed for another reason: $why" ;; esac
fi
[ ! -e "$S/run/control/x/.tmp/tmp" ] && no "control: no x/.tmp/tmp in the scratch directory" || ok "control: the write stayed in the scratch directory ($S/run/control/x/.tmp/tmp)"

# 5. leftovers-1222 row 43 and its review (/.tmp/tmp/rustc-pin.err, 2026-12-22: a caller's TMPDIR "$X/.tmp/tmp" with X empty):
#    tmpdir.bash, the first layer, takes a TMPDIR that is absolute and either inside the checkout (made) or a directory that
#    exists, and ends the script otherwise (status 2, one line, nothing made). A real caller, bin/llvmi (no command: its usage,
#    after tmpdir.bash and the pin libraries, which write their .err files in TMPDIR), from a fabricated checkout x whose bin is
#    the checkout's (root=x): a relative TMPDIR and a missing one outside x first; / and /.tmp/... only after both refused
#    (a tmpdir.bash that took them would write under /); then empty (x/.tmp/tmp), an existing directory outside x and a missing
#    one inside x taken
c=$S/caller; mkdir -p "$c/x/.git" "$c/cwd" "$c/out"; ln -s "$here/bin" "$c/x/bin"
# (the toolchains' names, which the gate gives its steps, dropped: with all of them given the pin libraries write no .err file to look for)
eval "$(sed -n '/^gate_pin_vars="/,/"$/p' "$here/bin/gate")"; [ -n "${gate_pin_vars:-}" ] || no "bin/gate's gate_pin_vars not found"
drop=(); for v in $gate_pin_vars; do drop+=(-u "$v"); done
call() { (cd "$c/cwd" && env -u root -u ARBACE_PATH "${drop[@]}" TMPDIR="$1" timeout 120 "$c/x/bin/llvmi" > "$c/call.out" 2>&1); echo $? > "$c/call.st"; }
refused() { [ "$(cat "$c/call.st")" = 2 ] && grep -q "^tmpdir.bash: TMPDIR=$1 refused: " "$c/call.out"; }
call rel/tmp
if refused rel/tmp && [ ! -e "$c/cwd/rel" ]; then ok "a real caller (bin/llvmi): TMPDIR relative refused, nothing made"; rel=1
else no "a real caller: TMPDIR relative taken (status $(cat "$c/call.st"), $(ls "$c/cwd/rel" 2>&1 | head -3 | tr '\n' ' '))"; rel=; fi
call "$c/nowhere/.tmp/tmp"
if refused "$c/nowhere/.tmp/tmp" && [ ! -e "$c/nowhere" ]; then ok "a real caller: a missing TMPDIR outside the checkout refused, nothing made"
else no "a real caller: a missing TMPDIR outside the checkout taken (status $(cat "$c/call.st"))"; rel=; fi
if [ -n "$rel" ]; then
  for v in / /.tmp/tmp; do
    lsb=$(ls -a / 2>&1)
    call "$v"
    if refused "$v" && [ "$(ls -a / 2>&1)" = "$lsb" ]; then ok "a real caller: TMPDIR $v refused, / as it was"
    else no "a real caller: TMPDIR $v taken (status $(cat "$c/call.st"))"; fi
  done
else no "a real caller: / and /.tmp/tmp not tried (a relative or missing TMPDIR was taken: they would write under /)"; fi
call ""
grep -q '^tmpdir.bash: ' "$c/call.out" || [ ! -d "$c/x/.tmp/tmp" ] && no "a real caller: an empty TMPDIR not the checkout's .tmp/tmp: $(head -2 "$c/call.out")" \
  || ok "a real caller: an empty TMPDIR the checkout's .tmp/tmp"
call "$c/out"
! grep -q '^tmpdir.bash: ' "$c/call.out" && [ -e "$c/out/llvm-pin.err" ] && ok "a real caller: an existing directory outside the checkout taken" \
  || no "a real caller: an existing directory outside the checkout: $(head -2 "$c/call.out")"
call "$c/x/.tmp/deep/tmp"
! grep -q '^tmpdir.bash: ' "$c/call.out" && [ -d "$c/x/.tmp/deep/tmp" ] && ok "a real caller: a missing TMPDIR inside the checkout made" \
  || no "a real caller: a missing TMPDIR inside the checkout: $(head -2 "$c/call.out")"
# the pin libraries keep no guard of their own (tmpdir.bash's is the one)
grep -l 'arbace_work_dir [a-z-]*-pin.bash' "$here"/bin/lib/*/*-pin.bash > /dev/null 2>&1 && no "a pin library keeps a TMPDIR guard of its own" \
  || ok "the pin libraries rely on tmpdir.bash's TMPDIR"

# 6. the pin libraries (bin/lib/*/*-pin.bash that write "$TMPDIR/...") sourced by hand with TMPDIR unset: each makes sure of TMPDIR
#    itself through tmpdir.bash (the checkout's .tmp/tmp), so its .err files never go to / (main's host held /apk-pin.err,
#    gcc-pin.err, llvm-pin.err, rustc-pin.err). Sourced from a fabricated checkout whose bin is the checkout's; its *_pin_path
#    called only when TMPDIR came out set inside it (a library that left it unset fails here, never writes under /)
p6=$S/pins; mkdir -p "$p6/x/.git" "$p6/cwd"; ln -s "$here/bin" "$p6/x/bin"
lsb=$(ls -a / 2>&1)
for lib in $(grep -lF '"$TMPDIR/' "$here"/bin/lib/*/*-pin.bash); do
  rel=${lib#$here/}; fn=$(grep -oE '^[a-z_]+_pin_path\(\)' "$lib" | head -1); fn=${fn%()}
  got=$(cd "$p6/cwd" && unset TMPDIR && root=$p6/x && . "$p6/x/$rel" > /dev/null 2>&1 && echo "${TMPDIR:-unset}" \
        && case ${TMPDIR:-} in "$p6/x/"*) [ -z "$fn" ] || "$fn" > /dev/null 2>&1 ;; esac)
  if [ "$(head -1 <<< "$got")" = "$p6/x/.tmp/tmp" ] && [ -d "$p6/x/.tmp/tmp" ]; then ok "$rel sourced with TMPDIR unset: TMPDIR the checkout's .tmp/tmp${fn:+ ($fn run)}"
  else no "$rel sourced with TMPDIR unset: TMPDIR '$(head -1 <<< "$got")', not the checkout's .tmp/tmp"; fi
done
[ -z "$(ls -A "$p6/cwd")" ] && [ "$(ls -a / 2>&1)" = "$lsb" ] && ok "the pin libraries wrote nothing outside the checkout (its cwd, /)" \
  || no "the pin libraries wrote outside the checkout: $(ls -A "$p6/cwd" | head -3 | tr '\n' ' ')"

[ "$(ls -la /.tmp 2>&1)" = "$slash_before" ] && ok "/.tmp as it was: $slash_before" || no "/.tmp changed: $(ls -la /.tmp 2>&1)"
echo "root-guard-test: $n checks, $bad failed"
[ "$bad" = 0 ]
