#!/bin/bash
# test/gate/pins-no-exec-test.bash [ROOT]: queue 764's control (CLAUDE.md: host toolchains run only in the oracle tier, at their pins).
# Outside --oracle, bin/gate's pin environment (its startup lines: llvm_pin_env, ocaml_pin_env, chez_pin_env, chibi_pin_env,
# python_pin_env; riscv_pin_path as bin/rv64i-torture's verbs other than make call it), the pins step's crop commands (C++'s, LLVM's,
# Scheme's, Python's, as clean_pins runs them) and clean_pins' JDK and gcc blocks run no toolchain: not a host's on PATH, not a pinned
# tree's. Stand-ins first on PATH and in fake trees record every run; a leg fails when its log grew. The oracle tier still works: with
# --oracle the host's tools at the pin are named by their apks (a fake apk database, ARBACE_APK_DB) without a run, and C++'s pins
# command and the JDK block do run theirs. ROOT (default this checkout) is the tree under test: an old one (git archive, a VERSION
# file) shows the control failing. GCC's, GHC's and rustc's probes are queues 759's and 762's controls (test/c/gcc-pin-probe-test.bash,
# test/gate/host-tools-test.bash). Needs stage 0 (ARBACE_HOST_EXE, as the crop commands do); scratch in a directory of its own under TMPDIR.
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
R=$(cd "${1:-$here}" && pwd)
# (a directory a run: two nested runs of the gate's tests hold this one at the same time, as host-tools-test)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
w=$(mktemp -d "$TMPDIR/pins-no-exec-test.XXXXXX") && mkdir -p "$w/standin" "$w/none" "$w/tmp" || exit 2
export TMPDIR=$w/tmp LOG=$w/ran.log
fail=0
standin() { # DIR NAME...: scripts that record their run and fail
  local d=$1 t; shift; mkdir -p "$d"
  for t in "$@"; do printf '#!/bin/sh\necho "$0 $*" >> "%s"\nexit 97\n' "$LOG" > "$d/$t"; chmod 755 "$d/$t"; done
}
standin "$w/standin" gcc g++ clang clang++ ld.lld llvm-as opt lli FileCheck ocamlc ocamlopt chez chibi-scheme python3 \
  riscv-none-elf-gcc java javac apk
export PATH=$w/standin:$PATH
export ARBACE_APK_ARCH=x86_64 # the fake trees' markers: every pin names x86_64's apks (Chez's no other)
for t in LLVM GCC OCAML CHEZ CHIBI GHC RUSTC PYTHON RISCV_GCC; do export "ARBACE_${t}_HOME=$w/none"; done
unset REPR_LLVM_BIN ARBACE_CLANG ARBACE_CLANGXX ARBACE_LLD ARBACE_OCAMLC ARBACE_OCAMLOPT CHEZ CHIBI ARBACE_PYTHON ARBACE_RISCV_GCC \
  ARBACE_CHEZ_ROOT ARBACE_CHIBI_ROOT ARBACE_LLVM_ROOT ARBACE_PYTHON_ROOT ARBACE_RISCV_GCC_ROOT ARBACE_OCAML_LIB GATE_ORACLE
# every name bin/gate drops at its start and then gives its steps, this test's own among them (ARBACE_GHC and ARBACE_RUSTC were not in the
# list above: in the gate's step 3b's pins commands took the main checkout's trees for given and went on to the stand-ins)
eval "$(sed -n '/^gate_pin_vars="/,/"$/p' "$here/bin/gate")"; unset ${gate_pin_vars:?bin/gate has no gate_pin_vars}

# gcc_pin_path's own probe (gcc -dumpfullversion, bin/repr-cpp's first lines) is queue 759's, left out here
ran() { cut -d' ' -f1-2 "$LOG" 2>/dev/null | sed "s|$w/||" | grep -vx 'standin/gcc -dumpfullversion' | sort | uniq -c | tr -s ' ' | tr '\n' ';'; }
check() { # NAME WANT-RUNS [LOG ERE]: WANT-RUNS 0 (none ran) or 1 (some ran); with LOG and ERE, the command reached its probes too
  # (review 768c, M5: a command that stops before them runs nothing and would pass): LOG holds a line that its probe path prints
  local r reached=1; r=$(ran)
  [ $# -lt 4 ] || grep -Eq "$4" "$3" 2>/dev/null || reached=
  if [ -n "$reached" ] && { { [ "$2" = 0 ] && [ -z "$r" ]; } || { [ "$2" = 1 ] && [ -n "$r" ]; }; }; then echo "ok   $1${r:+ (ran:$r)}"
  elif [ -z "$reached" ]; then echo "FAIL $1: it did not reach its probes (no /$4/ in $3)${r:+; ran:$r}"; fail=1
  else echo "FAIL $1: ${r:-nothing ran}$([ "$2" = 1 ] && echo ', the oracle tier runs its probes')"; fail=1; fi
  : > "$LOG"
}
# the pin environment as bin/gate's startup sets it (its lines from rustc's to GHC's, gcc's, ghc's and rustc's left out: 759, 762)
genv() { # [oracle]: in a subshell's caller
  oracle=${1:-}; root=$R
  . "$R/bin/lib/tmpdir.bash"
  # a test never reaches for the network: bin/repr-python's pins fetch nothing that is not on the host (REPR_PYTHON_OFFLINE, its
  # refusal naming the file; a host without pyperformance's tarball fails the row rather than downloading it)
  export REPR_PYTHON_OFFLINE=1
  eval "$(sed -n '/^\. "\$root\/bin\/lib\/repr-python\/python-pin.bash"/,/^\. "\$root\/bin\/lib\/repr-llvm\/llvm-pin.bash"/p' "$R/bin/gate")"
}
names() { echo "llvm=$REPR_LLVM_BIN clang++=$ARBACE_CLANGXX ocamlc=$ARBACE_OCAMLC chez=$CHEZ chibi=$CHIBI python=$ARBACE_PYTHON" | sed "s|$w/||g"; }
: > "$LOG"

# 1. no tree taken, no --oracle: every host tool absent, none run
( genv; names > "$w/names.1"; root=$R; . "$R/bin/lib/rv64i-torture/riscv-gcc-pin.bash"; riscv_pin_path; echo "riscv=$ARBACE_RISCV_GCC" >> "$w/names.1" )
check "the pin environment, no tree, no --oracle: $(tr '\n' ' ' < "$w/names.1")" 0

# 2. the trees taken (fake, their tools stand-ins): named, none run
h=$w/trees; mkdir -p "$h"
( root=$R; . "$R/bin/lib/tmpdir.bash"
  export ARBACE_LLVM_HOME=$h/llvm ARBACE_OCAML_HOME=$h/ocaml ARBACE_CHEZ_HOME=$h/chez ARBACE_CHIBI_HOME=$h/chibi ARBACE_PYTHON_HOME=$h/python \
    ARBACE_RISCV_GCC_HOME=$h/riscv
  for l in repr-llvm/llvm repr-ocaml/ocaml repr-scheme/chez repr-scheme/chibi repr-python/python rv64i-torture/riscv-gcc; do . "$R/bin/lib/$l-pin.bash"; done
  standin "$h/llvm/bin" clang clang++ ld.lld llvm-as opt lli FileCheck llvm-mc llvm-tblgen; mkdir -p "$h/llvm/root" "$h/llvm/path"
  apk_pin_key "$llvm_pin_file" > "$h/llvm/root.extracted"; llvm_pin_wkey > "$h/llvm/bin.key"
  standin "$h/ocaml/bin" ocamlc ocamlopt; standin "$h/ocaml/root/usr/bin" ocamlc.opt; apk_pin_key "$ocaml_pin_file" > "$h/ocaml/root.extracted"
  standin "$h/chez/root/usr/bin" chez; mkdir -p "$h/chez/root/usr/lib/csv$(chez_pin_version)/ta6le"; apk_pin_key "$chez_pin_file" > "$h/chez/root.extracted"
  standin "$h/chibi/bin" chibi-scheme; standin "$h/chibi/root/usr/bin" chibi-scheme; mkdir -p "$h/chibi/root/usr/lib"
  : > "$h/chibi/root/usr/lib/libchibi-scheme.so.0.12.0"; apk_pin_key "$chibi_pin_file" > "$h/chibi/root.extracted"; chibi_pin_wkey > "$h/chibi/bin.key"
  standin "$h/python/bin" python3; standin "$h/python/root/usr/bin" python3; apk_pin_key "$python_pin_file" > "$h/python/root.extracted"
  standin "$h/riscv/root/usr/bin" riscv-none-elf-gcc; apk_pin_key "$riscv_pin_file" > "$h/riscv/root.extracted" )
export ARBACE_LLVM_HOME=$h/llvm ARBACE_OCAML_HOME=$h/ocaml ARBACE_CHEZ_HOME=$h/chez ARBACE_CHIBI_HOME=$h/chibi ARBACE_PYTHON_HOME=$h/python \
  ARBACE_RISCV_GCC_HOME=$h/riscv
: > "$LOG"
( genv; names > "$w/names.2"; grep -q "llvm=trees/llvm/bin clang++=trees/llvm/bin/clang++ ocamlc=trees/ocaml/bin/ocamlc chez=trees/chez/root/usr/bin/chez chibi=trees/chibi/bin/chibi-scheme python=trees/python/bin/python3" "$w/names.2" || echo "$0 names: $(cat "$w/names.2")" >> "$LOG" )
check "the pin environment, the trees taken: $(cat "$w/names.2")" 0

# 3. the pins step's crop commands as clean_pins runs them (bin/gate's environment, GATE_ORACLE empty), the trees taken
eval "$(sed -n '/^gate_crop_pins_list() {/,/^}/p' "$R/bin/gate")"
gate_crop_pins_list "$R/test/gate/steps.edn" > "$w/crop-pins.tsv"
for crop in cpp llvm scheme python; do
  cmd=$(awk -F'\t' -v c="$crop" '$1 == c { print $3 }' "$w/crop-pins.tsv")
  ( genv; cd "$R" && GATE_ORACLE= bash -c "$cmd" ) > "$w/crop-$crop.log" 2>&1
  # each command's line after its probes: C++'s oracle-tier line, LLVM's verdict after its version loop, Scheme's boot files
  # (after Chez's and Chibi's versions), Python's verdict
  case $crop in cpp) m="none run here" ;; llvm) m='^llvm pins: ' ;; scheme) m='petite[.]boot|^scheme pins: ' ;; python) m='^pins --check: ' ;; esac
  check "the pins step's :$crop ($cmd), no --oracle" 0 "$w/crop-$crop.log" "$m"
done

# 3b. Haskell's and Rust's pins commands, their trees absent: no ghc or rustc runs (bin/hsi's pins_ghc, bin/repr-rust's pins_check);
# their pin libraries' probes are queue 762's, so the leg runs on a tree that has them (ghc_pin_env --oracle), else says so
standin "$w/standin" ghc ghc-pkg rustc rustdoc
if grep -q 'ghc_pin_env ${oracle:+--oracle}' "$R/bin/gate"; then
  for crop in haskell rust; do
    cmd=$(awk -F'\t' -v c="$crop" '$1 == c { print $3 }' "$w/crop-pins.tsv")
    ( genv; eval "$(grep -E '^\. "\$root/bin/lib/(repr-rust/rustc|repr-haskell/ghc)-pin.bash"' "$R/bin/gate")"
      cd "$R" && GATE_ORACLE= bash -c "$cmd" ) > "$w/crop-$crop.log" 2>&1
    case $crop in haskell) m='no GHC at its pin here' ;; rust) m='rustc at the pin absent' ;; esac
    check "the pins step's :$crop ($cmd), its tree absent, no --oracle" 0 "$w/crop-$crop.log" "$m"
  done
else echo "skip the pins step's :haskell and :rust: this tree's ghc and rustc pin libraries are before queue 762's"; fi
rm -f "$w/standin/ghc" "$w/standin/ghc-pkg" "$w/standin/rustc" "$w/standin/rustdoc"

# 4. clean_pins' JDK and gcc blocks (extracted from bin/gate), no --oracle: no java, javac or gcc runs; with --oracle the JDK's do
sed -n '/^  jv=none jrel=none$/,/^  fj=none$/p' "$R/bin/gate" > "$w/jdk.bash"
sed -n "/^  # (the user's ruling of 2026-12-10: the gcc at its pin, ARBACE_GCC/,/^  # GTS211 (a)/p" "$R/bin/gate" > "$w/gcc.bash"
# (each block extracted, not empty: review 768c, M5)
[ -s "$w/jdk.bash" ] && [ -s "$w/gcc.bash" ] || { echo "FAIL clean_pins' JDK or gcc block not found in $R/bin/gate ($(wc -l < "$w/jdk.bash"), $(wc -l < "$w/gcc.bash") lines)"; fail=1; }
for o in "" 1; do
  ( oracle=$o root=$R st=0; export ARBACE_FROZEN_JAVA_HOME=$w/standin-jdk; mkdir -p "$w/standin-jdk/bin"; standin "$w/standin-jdk/bin" java javac
    . "$R/bin/lib/tmpdir.bash"; . "$w/jdk.bash" ) > "$w/jdk$o.log" 2>&1
  check "clean_pins' JDK block, $([ -n "$o" ] && echo with || echo no) --oracle" "${o:-0}" "$w/jdk$o.log" "$([ -n "$o" ] && echo 'no JDK 26|system JDK' || echo 'none run here')"
done
( oracle= root=$R st=0 ARBACE_GCC=gcc pt=$w; . "$w/gcc.bash" ) > "$w/gcc.log" 2>&1
check "clean_pins' gcc block (bin/repr-c host check), no --oracle" 0 "$w/gcc.log" 'no gcc run here'

# 5. the oracle tier: --oracle names the host's tools at the pin by their apks (a fake database), none run; C++'s pins command runs
# the compilers' probes
export ARBACE_LLVM_HOME=$w/none ARBACE_OCAML_HOME=$w/none ARBACE_CHEZ_HOME=$w/none ARBACE_CHIBI_HOME=$w/none ARBACE_PYTHON_HOME=$w/none
{ ver() { root=$R; . "$R/bin/lib/tmpdir.bash"; . "$R/bin/lib/repr-$1-pin.bash"; "${2}_pin_version"; }
  pkg() { printf 'P:%s\nV:%s\nF:%s\n' "$1" "$2" "${w#/}/standin"; shift 2; for f in "$@"; do printf 'R:%s\n' "$f"; done; echo; }
  pkg clang23 "$(ver llvm/llvm llvm)-r0" clang clang++ ld.lld
  pkg ocaml "$(ver ocaml/ocaml ocaml)-r0" ocamlc ocamlopt
  pkg chez-scheme "$(ver scheme/chez chez)-r2" chez
  pkg chibi-scheme "$(ver scheme/chibi chibi).0-r0" chibi-scheme
  pkg python3 "$(sed -n 's/^apk python3-//p' "$R/tools/pydump/PYTHON_VERSION")" python3; } > "$w/installed"
: > "$LOG"
( export ARBACE_APK_DB=$w/installed; genv 1; names > "$w/names.5"
  # (LLVM's tools at /usr/lib/llvm23/bin, REPR_LLVM_BIN, are a path no stand-in takes: named or not, never run)
  grep -qx 'llvm=[^ ]* clang++=standin/clang++ ocamlc=standin/ocamlc chez=chez chibi=standin/chibi-scheme python=standin/python3' "$w/names.5" \
    || echo "$0 oracle-names: $(cat "$w/names.5")" >> "$LOG" )
check "the pin environment with --oracle, the hosts' tools by their apks: $(cat "$w/names.5")" 0
cmd=$(awk -F'\t' '$1 == "cpp" { print $3 }' "$w/crop-pins.tsv")
( cd "$R" && GATE_ORACLE=1 bash -c "$cmd" ) > "$w/crop-cpp-oracle.log" 2>&1
check "the pins step's :cpp with --oracle" 1


# 6. review 768c, M2 (b): a caller's CHEZ, CHIBI, REPR_LLVM_BIN and ARBACE_RUSTC (stand-ins) through bin/gate's startup as --pins
# runs it (its scrubs and pin environment, from the essential gate's scrub to GHC's line; pins=1, no --oracle), then the pins step's
# Scheme, LLVM and Rust commands, the trees absent: the caller's are dropped, none runs
export ARBACE_LLVM_HOME=$w/none ARBACE_OCAML_HOME=$w/none ARBACE_CHEZ_HOME=$w/none ARBACE_CHIBI_HOME=$w/none ARBACE_PYTHON_HOME=$w/none
standin "$w/standin-llvm" llvm-as opt lli FileCheck clang
standin "$w/standin-rust" rustc rustdoc
# (with the names it drops, steps_env_ok and gate_heavy_ok, which stand above those lines since gate-steps-1223)
{ sed -n '/^gate_pin_vars="/,/"$/p; /^steps_env_ok() {/,/^}/p; /^gate_heavy_ok() {/,/^}/p' "$R/bin/gate"; sed -n '/^if \[ -z "\${GATE_CLEAN_INNER:-}" \] && \[ -z "\$pins" \]/,/^\. "\$root\/bin\/lib\/repr-haskell\/ghc-pin.bash"/p' "$R/bin/gate"; } > "$w/startup.bash"
grep -q gate_scrub_env "$w/startup.bash" || { echo "FAIL bin/gate's startup lines not found in $R/bin/gate"; fail=1; }
v762=; grep -q 'ghc_pin_env ${oracle:+--oracle}' "$R/bin/gate" && v762=1
for crop in scheme llvm $([ -n "$v762" ] && echo rust); do
  cmd=$(awk -F'\t' -v c="$crop" '$1 == c { print $3 }' "$w/crop-pins.tsv")
  ( export CHEZ=$w/standin/chez CHIBI=$w/standin/chibi-scheme REPR_LLVM_BIN=$w/standin-llvm ARBACE_RUSTC=$w/standin-rust/rustc
    oracle= pins=1 clean= plan_only= steps= root=$R; . "$R/bin/lib/tmpdir.bash"; cd "$R" && . "$w/startup.bash" 2>"$w/startup-$crop.err"
    GATE_ORACLE= bash -c "$cmd" ) > "$w/caller-$crop.log" 2>&1
  case $crop in scheme) m='PIN chez' ;; llvm) m='PIN no LLVM at the pin' ;; rust) m='rustc at the pin absent' ;; esac
  check "a caller's CHEZ, CHIBI, REPR_LLVM_BIN, ARBACE_RUSTC (stand-ins), bin/gate --pins's startup, then :$crop" 0 "$w/caller-$crop.log" "$m"
done
[ -n "$v762" ] || echo "skip :rust with a caller's ARBACE_RUSTC: this tree's rustc pin library is before queue 762's"

# 7. review 768c, M2 (a): the hosts' identities as bin/gate's plan_inputs makes them (its gt9-hosts functions and plan_inputs, the
# runner's base hosts.edn in its place), the fake trees taken and the stand-ins first on PATH: outside --oracle no toolchain host's
# recipe runs (each none) nor gate_gcc_id's gcc; with --oracle they run (the identities). The mode (--plan, --full, --clean) reaches
# none of this: whether the identities run is --oracle's alone
export ARBACE_LLVM_HOME=$h/llvm ARBACE_OCAML_HOME=$h/ocaml ARBACE_CHEZ_HOME=$h/chez ARBACE_CHIBI_HOME=$h/chibi ARBACE_PYTHON_HOME=$h/python
standin "$w/standin" ghc rustc
sed -n '/^# --- gt9-hosts begin/,/^# --- gt9-hosts end/p; /^# plan_inputs (bin\/lib\/gate-run.bash) followed/,/^# GTS216 (a)/p' "$R/bin/gate" > "$w/hosts.bash"
grep -q '^gate_host_ids()' "$w/hosts.bash" && grep -q '^plan_inputs()' "$w/hosts.bash" || { echo "FAIL bin/gate's host functions not found in $R/bin/gate"; fail=1; }
for o in "" 1; do
  mkdir -p "$w/hosts$o"
  ( oracle=$o root=$R; . "$R/bin/lib/tmpdir.bash"; genv "$o"; . "$R/bin/lib/tools.bash"; . "$R/bin/lib/gate-run.bash"; cd "$R"
    . "$w/hosts.bash"
    gate_plan_inputs_base() { printf '{:gate "g" :gcc "%s"}\n' "$(gate_gcc_id)" > "$1/hosts.edn"; }
    plan_inputs "$w/hosts$o" ) > "$w/hosts$o.log" 2>&1
  tr -d '\n' < "$w/hosts$o/hosts.edn" > "$w/hosts$o.edn" 2>/dev/null
  if [ -z "$o" ]; then
    check "the hosts' identities, no --oracle (:gcc :cxx :llvm :ocaml :chez :python :ghc :rustc none, unrun): $(grep -o ':[a-z-]* "none"' "$w/hosts.edn" | tr '\n' ' ')" 0 \
      "$w/hosts.edn" ':cxx "none".*:llvm "none"'
  else
    check "the hosts' identities with --oracle" 1 "$w/hosts1.edn" ':gcc "[0-9a-f]{64}".*:cxx "[0-9a-f]{64}"'
  fi
done
[ $fail = 0 ] && { echo "pins-no-exec-test: ok"; [ -n "${KEEP:-}" ] || rm -rf "$w"; } || { echo "pins-no-exec-test: FAILED ($w)"; exit 1; }
