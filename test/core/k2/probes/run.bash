#!/bin/bash
# K2 slice 1 (doc/core/SPEC.md §15.5): Rust probes of what c2r prints, each through rust-front's own route with no record (an
# empty one): Arbace's pipeline to MIR, mono's native facts, codegen, rsi's lowering to C, ci's session (musl's forms linked) and
# cirun; rustc, rustdoc, cargo, gcc, cc and clang stubbed first on PATH (exit 99, counted). One line a probe: where it stopped, or
# its status and standard output. Light: one batch process and one ci session, under ulimit -v (K2_ULIMIT KiB, default 8 GiB).
#
#   test/core/k2/probes/run.bash [FILE.rs...]   default test/core/k2/probes/[pqrs]*.rs
#   K2_STD=1    the module std-linked (build-run batch's --std): undefined functions declared, linked from musl by ci, not
#               stubbed to abort (run-built's no_std default)
#   K2_WORK=D   the work directory's name under .tmp/k2probe/ (default work)
#   K2_DIR=D    the work directory itself, an absolute path (queue 827: c2r-controls' unsafety probes, under its own work)
#   K2_BUILT=1  the program's bodies as MIR building leaves them (run-built's default); else (since G1-G2) through the 21 passes to
#               runtime MIR's SimplifyCfg-pre-optimizations, as rsi-build's route takes them (BUILD_PASS; the exported core bodies
#               are runtime MIR too)
#   K2_CORE=0   no core bodies; else (G1, K2-Q2 (a)) c2r's vocabulary of core from the pack rust-c2r-core (bin/rust-front c2r-core
#               stage: test/core/k2/c2r-core-keys.txt's bodies, exported once from core's sources), RF_CORE_NATIVE, when its pin is
#               there (K2_CORE_FILE: another export file)
# A probe with a line `// expect: refused WORDS` is a negative control (G8's s04: a program rustc refuses, E0080): its line
# then ends `control: refused, as it must` when the front refused it with WORDS, else `control: FAIL (..)`, and the exit is 1.
# `// expect: failed WORDS` the same for the pipeline's failure (`the pipeline failed (..WORDS..`: queue 827's u14, inline
# assembly the unsafety check passes and MIR building refuses); `// expect: ready` a positive control (queue 827's twins): the
# front must leave it ready (`control: ready, as it must`, then run as any probe), else FAIL and the exit 1; with `// expect: prints
# TEXT` too, its run's status must be 0 and its standard output TEXT, each newline a `|` (rust-front-left-1223), its one control line. `// expect: line
# WORDS`: the run-built line holds WORDS, whatever it says (queue 827's u23: an inline const the unsafety check passes and
# codegen refuses, rust-front's const evaluation's gap). `// expect: ci WORDS`: ready, and ci (its checker or
# its link) refuses it with WORDS (b92x until 2026-12-27; no probe asks it now). `// expect: status N` (rust-tools-1222's h4): it runs, and exits N; with
# `// expect: says WORDS` too, its standard error holds WORDS, and with a bare `// expect: says` it is empty (rust-deref-item-1225's t65, t66).
set -uo pipefail
root=$(cd "$(dirname "$0")/../../../.." && pwd)
cd "$root"
. bin/lib/tmpdir.bash
ulimit -v "${K2_ULIMIT:-$((8<<20))}"
. bin/lib/tools.bash
. bin/lib/repr-rust/front-records.bash
work=$root/.tmp/rust-front
bw=${K2_DIR:-$root/.tmp/k2probe/${K2_WORK:-work}}; mkdir -p "$bw"
stubs=$bw/stubs; mkdir -p "$stubs"
for t in rustc rustdoc cargo gcc cc clang; do printf '#!/bin/sh\necho "stub $0 called" >> "%s/stubs.log"\nexit 99\n' "$stubs" > "$stubs/$t"; chmod +x "$stubs/$t"; done
: > "$stubs/stubs.log"
# the front's oracle data (std's names and interface, the closures' captures) from the packs, as run-built's records_front
std=$(rfr_stage std) || exit 1; cap=$(rfr_stage captures) || exit 1
fd=$bw/front; rm -rf "$fd"; mkdir -p "$fd"; ln -s "$std/std-names.edn" "$std/std-iface.edn" "$fd/"; for f in "$cap"/*.cap.edn; do ln -s "$f" "$fd/"; done
libsrc=$root/.tmp/repr-rust/apks/rust-src/usr/src/rust/library
[ -d "$libsrc" ] || bin/repr-rust src-take >&2
[ $# -gt 0 ] || set -- test/core/k2/probes/[pqrs]*.rs
[ "${K2_BUILT:-0}" = 1 ] || export BUILD_PASS=${BUILD_PASS:-SimplifyCfg-pre-optimizations}
core=""
if [ "${K2_CORE:-1}" != 0 ]; then
  if [ -n "${K2_CORE_FILE:-}" ]; then core=$K2_CORE_FILE
  elif [ -f test/rust/records/rust-c2r-core.sha256 ]; then core=$(bin/rust-front c2r-core stage) || exit 1; fi
fi
specs=(); names=()
for g in "$@"; do
  g=${g#"$root"/}; n=$(basename "$g" .rs); names+=("$n"); mkdir -p "$bw/$n"; rm -f "$bw/$n"/*; : > "$bw/$n/$n.record.edn"
  ab=""; grep -q '^#!\[no_std\]' "$g" && ab=:abort
  specs+=("$n$ab=$g")
done
(export RF_MONO_LIB=$libsrc RF_SRC_ROOT=$root; [ -z "$core" ] || export RF_CORE_NATIVE=$core; PATH=$stubs:$PATH arbace_tool -m arbace.rust.front.build-run batch "$root/test/rust/front/std-crates.edn" "$fd" "$bw" ${K2_STD:+--std} "${specs[@]}" 2>&1 |
   grep -v -E '^Reflection warning|recur arg|^Auto-boxing' > "$bw/batch.log")
printf '#include <stdlib.h>\n_Thread_local int cx$pending;\nvoid cx$uncaught(void) { abort(); }\nvoid cx$resume(void *o) { abort(); }\nvoid *cx$exception(void) { return 0; }\nint cx$catches(void *t) { return 0; }\n' > "$bw/driver.c"
: > "$bw/ci.list"; ids=()
for n in "${names[@]}"; do
  grep -q "^run-built: $n: ready$" "$bw/batch.log" || continue
  printf '%s\t%s\t%s\t%s\n' "$n" "$bw/$n/$n.nodes" "$bw/$n/$n.ours.c" "$bw/driver.c" >> "$bw/ci.list"; ids+=("$n")
done
if [ ${#ids[@]} -gt 0 ]; then
  (. bin/lib/repr-c/sysroot.bash
   c_sysroot && bin/ci musl prepare && bin/ci cirun-build --ensure && PATH=$stubs:$PATH arbace_tool -m arbace.rust.front.ci-batch "$ARBACE_C_HOST" "$bw/ci.list") 2>&1 |
     grep -v -E '^Reflection warning|recur arg|^Auto-boxing|^ *$' > "$bw/ci-batch.log"
fi
cirun=${CIRUN:-$root/.tmp/ci/cirun}
ctl=0; declare -A srcs; for sp in "${specs[@]}"; do srcs[${sp%%[:=]*}]=${sp#*=}; done
for n in "${names[@]}"; do
  if exp=$(sed -n 's|^// expect: refused ||p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    got=$(grep -E "^run-built: $n: " "$bw/batch.log" | head -1)
    if [[ $got == *"refused ($exp"* ]]; then echo "$n	control: refused, as it must: ${got#run-built: $n: }"
    else echo "$n	control: FAIL (not refused with $exp: ${got:-no line})"; ctl=1; fi
    continue
  fi
  if exp=$(sed -n 's|^// expect: failed ||p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    got=$(grep -E "^run-built: $n: " "$bw/batch.log" | head -1)
    if [[ $got == *"the pipeline failed ("*"$exp"* ]]; then echo "$n	control: failed, as it must: ${got#run-built: $n: }"
    else echo "$n	control: FAIL (no pipeline failure with $exp: ${got:-no line})"; ctl=1; fi
    continue
  fi
  if exp=$(sed -n 's|^// expect: line ||p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    got=$(grep -E "^run-built: $n: " "$bw/batch.log" | head -1)
    if [[ $got == *"$exp"* ]]; then echo "$n	control: as it must: ${got#run-built: $n: }"
    else echo "$n	control: FAIL (no line with $exp: ${got:-no line})"; ctl=1; fi
    continue
  fi
  if exp=$(sed -n 's|^// expect: ci ||p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    got=$(grep -hE "^ci-batch: $n " "$bw/ci-batch.log" 2>/dev/null | head -1)
    if [[ $got != *" ok" && $got == *"$exp"* ]]; then echo "$n	control: refused by ci, as it must: ${got#ci-batch: $n }"
    else echo "$n	control: FAIL (ci did not refuse it with $exp: ${got:-$(grep -E "^run-built: $n: " "$bw/batch.log" | head -1)})"; ctl=1; fi
    continue
  fi
  if grep -q '^// expect: ready$' "${srcs[$n]}"; then
    if grep -q "^run-built: $n: ready$" "$bw/batch.log"; then grep -q '^// expect: prints ' "${srcs[$n]}" || echo "$n	control: ready, as it must"   # (one line a probe)
    else echo "$n	control: FAIL (not ready: $(grep -E "^run-built: $n: " "$bw/batch.log" | head -1))"; ctl=1; continue; fi
  fi
  if grep -q '^// expect: \(status\|prints\) ' "${srcs[$n]}" && ! grep -q "^ci-batch: $n ok$" "$bw/ci-batch.log" 2>/dev/null; then
    echo "$n	control: FAIL (not run: $(grep -hE "^(run-built: $n:|ci-batch: $n) " "$bw/batch.log" "$bw/ci-batch.log" 2>/dev/null | head -1))"; ctl=1; continue
  fi
  if ! grep -q "^run-built: $n: ready$" "$bw/batch.log"; then echo "$n	front: $(grep -E "^run-built: $n: " "$bw/batch.log" | head -1)"; continue; fi
  if ! grep -q "^ci-batch: $n ok$" "$bw/ci-batch.log"; then echo "$n	ci: $(grep "^ci-batch: $n " "$bw/ci-batch.log" | head -1)"; continue; fi
  (ulimit -t 20; PATH=$stubs:$PATH "$cirun" "$bw/$n/$n.nodes" > "$bw/$n/ours.out" 2> "$bw/$n/ci.log"); st=$?
  if exp=$(sed -n 's/^\/\/ expect: prints //p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    got=$(tr '\n' '|' < "$bw/$n/ours.out")
    if [ "$st" = 0 ] && [ "$got" = "$exp" ]; then echo "$n	control: ready and prints what it must"; else echo "$n	control: FAIL (status $st, printed $got)"; ctl=1; fi
    continue
  fi
  if exp=$(sed -n 's|^// expect: status ||p' "${srcs[$n]}" | head -1) && [ -n "$exp" ]; then
    say="" told=""
    if grep -q '^// expect: says' "${srcs[$n]}"; then
      w=$(sed -n 's|^// expect: says ||p' "${srcs[$n]}" | head -1); told=", and says ${w:-nothing}"
      if [ -n "$w" ]; then grep -qF -e "$w" "$bw/$n/ci.log" || say=", nor says '$w'"; elif [ -s "$bw/$n/ci.log" ]; then say=", or says something"; fi
    fi
    if [ "$st" = "$exp" ] && [ -z "$say" ]; then echo "$n	control: status $st, as it must$told"
    else echo "$n	control: FAIL (status $st, wanted $exp$say: $(head -1 "$bw/$n/ci.log" | cut -c1-120))"; ctl=1; fi
    continue
  fi
  echo "$n	ran: status $st, stdout $(wc -c < "$bw/$n/ours.out") bytes: $(head -c 80 "$bw/$n/ours.out" | tr '\n' '|')$(head -1 "$bw/$n/ci.log" | cut -c1-120 | sed 's/^./; &/')"
done
echo "stub calls: $(wc -l < "$stubs/stubs.log")"
exit $ctl
