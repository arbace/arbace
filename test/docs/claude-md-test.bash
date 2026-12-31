#!/bin/bash
# CLAUDE.md, the contract (GG4's trim, GGS17 (a), doc/GREAT-GREAT-SURVEY.md §5.2), holds its rules, and the sentences of it and of
# its reference doc/LAYOUT.md that name the code's lists and counts are the code's (the gate's step claude-md since GD1; review
# 045's corrections and queue 421's checks, kept on the reference since the layout moved there). Usage: test/docs/claude-md-test.bash
# CLAUDE_MD, LAYOUT_MD (queue 421): other files read as CLAUDE.md and doc/LAYOUT.md, the negative controls' (below)
here=$(cd "$(dirname "$0")/../.." && pwd)
claude=${CLAUDE_MD:-$here/CLAUDE.md}
layout=${LAYOUT_MD:-$here/doc/LAYOUT.md}
fail=0
at() { case $1 in CLAUDE.md) echo "$claude" ;; doc/LAYOUT.md) echo "$layout" ;; *) echo "$here/$1" ;; esac; }
# a sentence is matched on the file's text with its lines joined (a sentence may wrap)
flat_of() { tr '\n' ' ' < "$(at "$1")" | tr -s ' '; }
has() { grep -qF -- "$2" <<< "$(flat_of "$1")" && echo "ok   $1 has: $2" || { echo "FAIL $1 lacks: $2"; fail=1; }; }
# (a file that isn't there lacks everything)
lacks() { [ -s "$(at "$1")" ] || { echo "FAIL $1 is missing or empty: it lacks nothing by that: $2"; fail=1; return; }
  grep -qF -- "$2" <<< "$(flat_of "$1")" && { echo "FAIL $1 still has: $2"; fail=1; } || echo "ok   $1 lacks: $2"; }

# 1. the contract: CLAUDE.md's rules
n=$(wc -l < "$claude")
[ "$n" -ge 100 ] && [ "$n" -le 160 ] && echo "ok   CLAUDE.md is a contract of $n lines (100 to 160)" \
  || { echo "FAIL CLAUDE.md has $n lines: the contract is about 120-150 (GGS17 (a)), its detail in doc/LAYOUT.md"; fail=1; }
has CLAUDE.md "[doc/LAYOUT.md](doc/LAYOUT.md), a reference and not binding"
has doc/LAYOUT.md "**It is a reference, not the contract**"
has CLAUDE.md "Studying prior art and vendoring parts of it is always allowed."
has CLAUDE.md "it must stay reproducible from the record we keep."
has CLAUDE.md "\`doc/AGENDA.md\` holds the current state of the work."
has CLAUDE.md "\`doc/JOURNAL.md\` is append-only."
has CLAUDE.md "Never edit or delete past entries; correct them with a new entry."
has CLAUDE.md "and its license in \`LICENSE.md\`."
has CLAUDE.md "Licenses are stated nowhere else"
has CLAUDE.md "target the Clojure reader (\`read\`), not strict EDN"
has CLAUDE.md "Put temporary and scratch files in \`.tmp/\`, which is gitignored."
has CLAUDE.md "Never create or modify anything under \`.claude/\`."
has CLAUDE.md "\`bin/gate\` is the check every change to main must pass."
has CLAUDE.md "No build may use the host's \`go\`, and no build uses cgo (\`CGO_ENABLED=0\` everywhere)."
has CLAUDE.md "Nothing builds or runs a JVM Arbace of the checkout"
has CLAUDE.md 'ARBACE_HEAVY_CMD="$PWD/bin/heavy-lock"'
# queue 638: the libraries refuse a missing $root, the guard and its test named as they are
has CLAUDE.md "The libraries of \`bin/lib/\` refuse a missing \`\$root\`"
has CLAUDE.md "(\`bin/lib/root-guard.bash\`, queue 638"
has bin/lib/root-guard.bash "arbace_root_guard() {"
[ -f "$here/test/gate/root-guard-test.bash" ] && echo "ok   test/gate/root-guard-test.bash exists" || { echo "FAIL no test/gate/root-guard-test.bash"; fail=1; }
# the history and the data by pin (GG1, GG2, GG4)
has CLAUDE.md "A commit SHA cited in a kept document, record or comment names an arbace-2026 commit"
has CLAUDE.md "\`bin/arbace-2026 fetch|check|show|worktree|ancestors\`"
has CLAUDE.md "the main checkout's cache \`.tmp/seeds/SHA256.tar.xz\`"
has CLAUDE.md "\`ARBACE_SEED_OFFLINE=1\` never fetches"
has CLAUDE.md "(a kept stage 0 never downloads)"
[ -f "$here/doc/ARBACE-2026.md" ] && echo "ok   doc/ARBACE-2026.md exists" || { echo "FAIL no doc/ARBACE-2026.md (CLAUDE.md names it)"; fail=1; }
# GGS14 (a): the entangled box recorded, with its rule; the box's own parts gone
has CLAUDE.md "Entangled, deferred (GGS14 (a)"
has CLAUDE.md "No new code may depend on \`arbace.box.*\` or \`tamago/\` beyond that list."
lacks CLAUDE.md "bin/box-"
lacks CLAUDE.md "tamago/goos"
for p in box bin/box-vendor tamago/goos; do
  [ -e "$here/$p" ] && { echo "FAIL $p is here: it left at the trim (doc/ARBACE-2026.md)"; fail=1; } || echo "ok   $p left at the trim"
done
# the contract's counts and list against the code (queue 421's checks, CLAUDE.md's own)
same() {  # same WHAT DOC-LIST CODE-LIST: the two lists (one name a line) equal as sets
  local d c; d=$(printf '%s\n' "$2" | sed '/^$/d' | LC_ALL=C sort -u); c=$(printf '%s\n' "$3" | sed '/^$/d' | LC_ALL=C sort -u)
  if [ -n "$c" ] && [ "$d" = "$c" ]; then echo "ok   $1 as the code's"; else
    echo "FAIL $1: the document's not the code's (the document only: $(comm -23 <(echo "$d") <(echo "$c") | paste -sd' '); the code only: $(comm -13 <(echo "$d") <(echo "$c") | paste -sd' '))"; fail=1; fi; }
# some WHAT LIST: LIST, whose words a loop looks at, holds one
some() { [ -n "$2" ] || { echo "FAIL $1: none found: nothing is looked at"; fail=1; }; }
v=$here/bin/lib/version.bash steps=$here/test/gate/steps.edn
# the essential gate's core: test/gate/steps.edn's :pre, :build and :essential steps but the crops' (:essential-when-changed)
# and cpp-runtime (C++'s build, run when a C++ check needs it), pyi-aot-runtime likewise (pyi's AOT runtime, when a Python check
# needs it: python.edn spliced, queue 428), cpp-ppref likewise (pp-ref's libcpp reference build, when a C++ or C token check needs it),
# jsi-bun-build likewise (the Bun driver's build, when a JavaScript check on it needs it, 2026-12-17)
core=$(grep -E '^  \{:name ' "$steps" | grep -E ':phase :(pre|build|essential)\b' | grep -v ':essential-when-changed' | awk '{print $2}' | grep -vxE 'cpp-runtime|pyi-aot-runtime|cpp-ppref|jsi-bun-build')
same "CLAUDE.md: the essential gate's core" \
  "$(flat_of CLAUDE.md | grep -o 'The essential gate is the core ([^)]*)' | sed 's/.*core (//; s/)$//' | tr -d ' ' | tr ',' '\n')" "$core"
words=(zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen seventeen eighteen nineteen twenty)
nl=$(sed -n '/^{:languages \[/,/\]/p' "$here/test/reap/cells.edn" | grep -o ':[a-z0-9-]\+' | grep -vxc ':languages')
nc=$(grep -c '{:id :[a-z0-9-]* :name' "$here/test/crops/crops.edn")
has CLAUDE.md "There are ${words[$nc]} crops"
has CLAUDE.md "the REAP matrix has ${words[$nl]} rows, $((nl * 4)) cells since"

# 2. the reference: doc/LAYOUT.md's lists and counts as the code's, review 045's corrections (they moved there with the layout)
flat=$(flat_of doc/LAYOUT.md)
# 7. repr/c
has doc/LAYOUT.md '`arbace/repr/c/` (`arbace.repr.c.*`'
lacks doc/LAYOUT.md 'arbace/repr/c{.ae,/}'
lacks doc/LAYOUT.md 'CS1-CS51'
has doc/LAYOUT.md "against gcc"
# 8. toolSource
has doc/LAYOUT.md 'a namespace of a tool or of goi (`arbace/go/`;'
lacks doc/LAYOUT.md '(and every namespace of `arbace/go/`'
# 9. no heavy lock; heavy-lock by absolute path
has doc/LAYOUT.md 'under no heavy lock'
lacks doc/LAYOUT.md 'Go build, under no lock'
has doc/LAYOUT.md 'ARBACE_HEAVY_CMD="$PWD/bin/heavy-lock"'
# 1123: the big lock's two slots, memory-gated
has doc/LAYOUT.md 'two slots, `big.lock` and `big.lock.2`'
# 10. the survey names the queue task, not a scratch path; GTS121 says what the refusal covers; GTS126
lacks doc/GATE-SURVEY.md '.tmp/mac-queue/reports/040'
has doc/GATE-SURVEY.md 'GTS126 how a miss fills the directory'
has doc/GATE-SURVEY.md 'replaces only a directory it'
# 048: the miss's text
has doc/LAYOUT.md 'a miss replaces only a directory of its own making'
lacks doc/LAYOUT.md 'a miss never removes the directory of another key'
has doc/GATE-SURVEY.md '**Built: (a) with (b)**'
# queue 118, finding 7: repr/c and arbace/c embedded and in gate_key since C9, ci's Go forms too
lacks doc/LAYOUT.md 'evaluated from the checkout, not embedded, out of `gate_key`; C'"'"'s essential'
lacks doc/LAYOUT.md 'repr/rust, repr/c, `arbace/c`, repr/ocaml'
lacks doc/LAYOUT.md '`go/arbace/{ci,cinterp,crt,oi,scm}`'
has doc/LAYOUT.md 'embedded and compiled with the program since C9'
lacks arbace/j2g/embed.ae "repr/c's, which are not embedded"
grep -q '^;; repr/c' "$here/arbace/j2g/embed.ae" && { echo "FAIL arbace/j2g/embed.ae: a column-0 comment inside the exclusions"; fail=1; } || echo "ok   arbace/j2g/embed.ae: its comments indented"
# 1119: since W2 repr/scheme, repr/cpp, repr/llvm, repr/python and the Go forms oi, scm, scminterp, py, libm are embedded, out of arbace_crop_paths
lacks doc/LAYOUT.md "their namespaces (\`arbace/repr/{ocaml,scheme,cpp,llvm,python}\`"
lacks doc/LAYOUT.md '`go/arbace/{oi,scm,scminterp,py,'
has doc/LAYOUT.md "out of \`arbace_runtime_key\` alone (\`bin/lib/version.bash\`'s"
crop_list=$(sed -n '/^arbace_crop_paths=(/,/^)/p' "$v" | grep -v '^ *#')
# arbace_crop_paths' script libraries and Go forms
same "doc/LAYOUT.md: arbace_crop_paths' script libraries" \
  "$(printf '%s' "$flat" | grep -o "the crops' script libraries \`bin/lib/{[^}]*}\`" | sed 's/.*{//; s/}.*//; s/ //g' | tr ',' '\n')" \
  "$(printf '%s\n' "$crop_list" | grep -o "'bin/lib/[^/']*/\*'" | sed "s|'bin/lib/||; s|/\*'||")"
same "doc/LAYOUT.md: arbace_crop_paths' Go forms" \
  "$(printf '%s' "$flat" | grep -o "the Go forms \`go/arbace/{[^}]*}\`, pyi's lazy modules \`go/arbace/{[^}]*}\`" | grep -o '{[^}]*}' | tr -d '{} ' | tr ',' '\n')" \
  "$(printf '%s\n' "$crop_list" | grep -o 'go/arbace/[a-z0-9]*\.ae' | sed 's|go/arbace/||; s|\.ae||')"
# arbace_runtime_key's exclusions (but j2g's edge, named as such) in its sentence
rk=$(printf '%s' "$flat" | grep -o "\`arbace_runtime_key\`: \`arbace/lang\`[^)]*)")
excl=$(sed -n '/^arbace_runtime_key() {/,/^}/p' "$v" | grep -o "! -path '\?[^ ']*'\?" | sed "s/! -path //; s/'//g; s/\*$//" | grep -v '^jdk/edge.edn$')
some "arbace_runtime_key's exclusions" "$excl"
for x in $excl; do
  case $rk in *"\`$x\`"*) echo "ok   doc/LAYOUT.md: arbace_runtime_key's sentence names $x" ;; *) echo "FAIL doc/LAYOUT.md: arbace_runtime_key leaves out $x (bin/lib/version.bash), its sentence does not say so"; fail=1 ;; esac
done
same "doc/LAYOUT.md: the essential gate's core" \
  "$(printf '%s' "$flat" | grep -o 'the essential gate is the core ([^)]*)' | sed 's/.*core (//; s/)$//' | tr -d ' ' | tr ',' '\n')" "$core"
# the crops tier's steps it names are crops' essential steps
tier=$(printf '%s' "$flat" | grep -o 'where their keys agree ([^;]*;' | grep -o '`[a-z0-9-]*`' | tr -d '`')
some "doc/LAYOUT.md's steps of the crops tier" "$tier"
for n in $tier; do
  grep -qE "^  \{:name $n .*:phase :essential .*:essential-when-changed" "$steps" && echo "ok   doc/LAYOUT.md: $n a crop's essential step" \
    || { echo "FAIL doc/LAYOUT.md names $n among the crops tier's steps: not an essential step :essential-when-changed in test/gate/steps.edn"; fail=1; }
done
# every :phase :weekly step named
weekly=$(grep -E '^  \{:name [^ ]+ .*:phase :weekly\b' "$steps" | awk '{print $2}')
some "test/gate/steps.edn's weekly steps" "$weekly"
for n in $weekly; do
  grep -qw -- "$n" <<< "$flat" && echo "ok   doc/LAYOUT.md names the weekly step $n" || { echo "FAIL doc/LAYOUT.md does not name the weekly step $n (test/gate/steps.edn)"; fail=1; }
done
# the REAP matrix's rows and the crops, counted
has doc/LAYOUT.md "${words[$nl]} rows, $((nl * 4)) cells since"
has doc/LAYOUT.md "each of the ${words[$nc]} crops'"
# stale sentences corrected (queue 421)
lacks doc/LAYOUT.md "stay out of \`--full\` until their"
lacks doc/LAYOUT.md "\`roundtrip --cmi samples stdlib\`"
lacks doc/LAYOUT.md "\`ocaml-dumps\`, \`oi-check\`"
lacks doc/LAYOUT.md "Chez 10.3.0 run live"
lacks doc/LAYOUT.md "\`--full\` all of \`test/programs/\`"
lacks doc/LAYOUT.md "the live parts wait in"
lacks doc/LAYOUT.md "The fragments of later batches (haskell,"
has doc/LAYOUT.md "\`gate-run.bash\`, \`cover.bash\` and since JO1 \`jdk26u.bash\`"
has doc/LAYOUT.md "\`arbace_embedded_resources\` (si's \`scheme/psyntax/psyntax.pp.ae\`)"
# GG1, GG2 (doc/GREAT-GREAT-SURVEY.md): the seed out of git, the old history by pin
has doc/LAYOUT.md "since JO1 \`jdk26u.bash\`, keyed with the pin \`jdk/javac/platform.sha256\`, and since GG2 \`arbace2026.bash\`"
has doc/LAYOUT.md "\`test/gate/ancestors-arbace-2026.txt\`"
lacks doc/LAYOUT.md "- \`seed/arbace-seed-go.tar.xz\` is the seed of the bootstrap"
lacks doc/LAYOUT.md "\`bin/seed --check\` checks the hash;"
# queue 637: the oracles CPython 3.14.10 and Chez 10.3.0 at their pins, extracted from pinned apks, never installed
has doc/LAYOUT.md "\`.tmp/python-3.14.10/root\` with the wrapper"
has doc/LAYOUT.md "\`.tmp/chez-10.3.0/root\` (\`bin/repr-scheme chez fetch|take|which\`"
has doc/ALPINE.md "never installed, into \`.tmp/python-3.14.10/root\` and \`.tmp/chez-10.3.0/root\`"
# GG4: the box's paragraph says what left and what stays
has doc/LAYOUT.md "left at the fresh repository's trim (GG4; doc/ARBACE-2026.md)"
lacks doc/LAYOUT.md "\`bin/box-vendor\` checks"

# the negative controls (queue 421): each wrong claim below (FILE, a tab, a sed expression), put into a copy of FILE, must fail
# this test
if [ -z "${CLAUDE_MD_CONTROL:-}" ]; then
  ctl=${TMPDIR:-$here/.tmp/tmp}/claude-md-control.$$
  mkdir -p "${ctl%/*}"
  while IFS=$'\t' read -r f e; do
    [ -n "$e" ] || continue
    sed "$e" "$(at "$f")" > "$ctl"
    if cmp -s "$ctl" "$(at "$f")"; then echo "FAIL control: $f: $e changed nothing"; fail=1; continue; fi
    case $f in CLAUDE.md) var=CLAUDE_MD ;; doc/LAYOUT.md) var=LAYOUT_MD ;; *) echo "FAIL control: $f is not a controlled file"; fail=1; continue ;; esac
    if env "$var=$ctl" CLAUDE_MD_CONTROL=1 "$0" > "$ctl.log" 2>&1; then echo "FAIL control: $f: $e passed"; fail=1
    else echo "ok   control: $f: $e fails ($(grep -c '^FAIL' "$ctl.log") FAIL)"; fi
  done <<'CONTROLS'
CLAUDE.md	s/There are eighteen crops/There are seventeen crops/
CLAUDE.md	s/eighteen rows, 72 cells since/seventeen rows, 68 cells since/
CLAUDE.md	s/claude-md, caches-table,/claude-md, gate-tests, caches-table,/
CLAUDE.md	s/refuse a missing `\$root`/accept any `\$root`/
CLAUDE.md	s/Never create or modify anything under `.claude\/`./Create what you need under `.claude\/`./
CLAUDE.md	s/`doc\/JOURNAL.md` is append-only./`doc\/JOURNAL.md` is rewritten freely./
CLAUDE.md	s/^- No new code may depend on/- New code may depend on/
CLAUDE.md	$a\- `bin/box-vendor` checks the box's forms.
doc/LAYOUT.md	s/,repr-wasm,wai}`)/,wai}`)/
doc/LAYOUT.md	s/wai,cix86,corewasm,coreocaml,corepy,corehs,hscompiled}`, pyi's/wai,cix86,corewasm,coreocaml,corepy,corehs}`, pyi's/
doc/LAYOUT.md	s/`jdk\/provenance.edn`, `jdk\/platform\/`, /`jdk\/provenance.edn`, /
doc/LAYOUT.md	s/claude-md,$/claude-md, gate-tests,/
doc/LAYOUT.md	s/`wasm-essential`, `llvm-essential`,/`wasm-check-essential`, `llvm-essential`,/
doc/LAYOUT.md	s/ si-ecraven-aot, / /
doc/LAYOUT.md	s/eighteen rows, 72 cells since/seventeen rows, 68 cells since/
doc/LAYOUT.md	s/each of the eighteen crops'/each of the seventeen crops'/
doc/LAYOUT.md	s/since GG2 `arbace2026.bash`, its pins/its pins/
CONTROLS
  rm -f "$ctl" "$ctl.log"
fi
echo "claude-md-test: $( [ $fail = 0 ] && echo passed || echo FAILED )"
exit $fail
