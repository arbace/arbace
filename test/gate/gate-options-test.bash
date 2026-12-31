#!/bin/bash
# gate-tests: light
# Two parts of bin/gate, cut out of its text and run by themselves (no gate starts, no executable, a second or two):
#  1. its options: --concurrent names no tier, so without --full, --nightly or --weekly it is refused by name. It used to mean --full
#     without a word: bin/gate --clean --concurrent would have run the full clean run (644 steps) for the essential one (2026-12-28)
#  2. steps_tree_why: git's warnings are not changes of the tree (a directory under .tmp that another process removed while git walked it
#     cost a green step its pass, 2026-12-27); its list is, and a git that fails is a reason, in each of its three calls
# Usage: test/gate/gate-options-test.bash [GATE-SCRIPT]
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
gate=${1:-$here/bin/gate}
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/gate-options.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }

# ---- 1. the options: from usage() to the last refusal of a combination, then what was chosen
awk '/^usage\(\) \{/ { on = 1 } on { print } on && /^\[ -n "\$mem_check" \] && \{/ { exit }' "$gate" > "$t/options"
grep -q '^while \[ \$# -gt 0 \]' "$t/options" && grep -q '^\[ -n "\$mem_check" \]' <<< "$(tail -1 "$t/options")" || { echo "FAIL bin/gate's options are not where this test cuts them"; exit 1; }
echo 'echo "chosen mode=$mode full=$full clean=$clean nightly=$nightly weekly=$weekly concurrent=$concurrent"' >> "$t/options"
options() { env -u GATE_CLEAN_INNER -u GATE_CLEAN_WHOLE -u GATE_LANE_RULE bash -u "$t/options" "$@" > "$t/out" 2>&1; st=$?; }
refused() { options "$@"; [ $st = 2 ] && ! grep -q '^chosen' "$t/out" && grep -q -- '--concurrent.*--full' "$t/out" && ok "$*: refused by name" || no "$*: status $st: $(cut -c1-160 "$t/out")"; }
chosen() { local w=$1; shift; options "$@"; [ $st = 0 ] && grep -qx "chosen $w" "$t/out" && ok "$*: $w" || no "$*: status $st: $(cut -c1-160 "$t/out")"; }
refused --clean --concurrent
refused --clean --concurrent --plan
refused --concurrent
refused --clean --concurrent --tag x --only failed
chosen "mode=full full=1 clean=1 nightly= weekly= concurrent=1" --full --clean --concurrent
chosen "mode=full full=1 clean=1 nightly= weekly= concurrent=1" --concurrent --clean --full
chosen "mode=nightly full=1 clean= nightly=1 weekly= concurrent=1" --nightly --concurrent
chosen "mode=full full=1 clean= nightly= weekly=1 concurrent=1" --weekly --concurrent
chosen "mode=essential full= clean=1 nightly= weekly= concurrent=" --clean

# ---- 2. steps_tree_why under a git of the test's: each call says $t/NAME.err on its standard error, prints $t/NAME.out, ends $t/NAME.st
sed -n '/^steps_tree_why() {/,/^}/p; /^steps_tree_git() {/,/^}/p' "$gate" > "$t/why"; echo steps_tree_why >> "$t/why"
[ "$(wc -l < "$t/why")" -gt 5 ] || { echo "FAIL bin/gate has no steps_tree_why"; exit 1; }
mkdir "$t/bin"
cat > "$t/bin/git" <<EOT
#!/bin/bash
for a; do case \$a in rev-parse|ls-files|status) n=\$a; break ;; esac; done
cat "$t/\$n.err" >&2; cat "$t/\$n.out"; exit "\$(cat "$t/\$n.st")"
EOT
chmod +x "$t/bin/git"
h=0123456789abcdef0123456789abcdef01234567
clean() { local n; for n in rev-parse ls-files status; do : > "$t/$n.err"; : > "$t/$n.out"; echo 0 > "$t/$n.st"; done; echo $h > "$t/rev-parse.out"; echo 'H bin/gate' > "$t/ls-files.out"; echo '!! .tmp/' > "$t/status.out"; }
why() { PATH=$t/bin:$PATH TMPDIR=$t commit=$h bash -u "$t/why" 2> "$t/why.err"; }
nothing() { local w; w=$(why); [ -z "$w" ] && [ ! -s "$t/why.err" ] && ok "$1: no reason" || no "$1: '$w' $(cat "$t/why.err")"; }
reason() { local w; w=$(why); grep -qE -- "$2" <<< "$w" && ok "$1: ${w:0:90}" || no "$1: '$w', not /$2/"; }
clean; nothing "a clean tree"
for n in rev-parse ls-files status; do
  clean; echo "warning: could not open directory '.tmp/judges.gnNvJj/': No such file or directory" > "$t/$n.err"; nothing "git $n warns and ends 0"
  clean; echo "fatal: the index is broken" > "$t/$n.err"; : > "$t/$n.out"; echo 128 > "$t/$n.st"; reason "git $n fails" 'the index is broken'
done
clean; echo '?? stray.txt' >> "$t/status.out"; echo "warning: w" > "$t/status.err"; reason "a stray file beside a warning" "not HEAD's commit .*stray\.txt"
grep -q 'warning: w' <<< "$(why)" && no "the warning is in the reason" || ok "the warning is not in the reason"
clean; echo 'h bin/gate' > "$t/ls-files.out"; reason "a file git is told not to look at" 'told to not look at files'
clean; echo ffff > "$t/rev-parse.out"; reason "another HEAD" 'HEAD was'
echo "gate-options-test: $bad failed"
[ $bad = 0 ]
