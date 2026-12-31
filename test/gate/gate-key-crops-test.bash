#!/bin/bash
# gate_key and gate_rest_key leave out the crops' files no build reads (queue 111, 054's finding 9): bin/arbace-go's
# gate_key and gate_rest_key and bin/lib/version.bash's arbace_embedded_sources, extracted and run alone on a
# fabricated checkout (one file at each path below), sha256sum, xargs and cut stubbed so the key's input is printed:
# the crops' check scripts (bin/lib/ci, oi, repr-cpp, crops, hsi), their Go forms (go/arbace/{oi,scm,hs}; ci, cinterp and crt are read since C9: the
# build copies them) and OCaml's
# runtime forms (jdk/ocaml) are absent, and what the builds read is present (the embedded arbace.o2j, arbace/http.ae,
# arbace/tls, goi, jrt, repr/go's Go forms, jdk/forms, jdk/data, bin/lib/tls-checks.bash, ...). Then the audit's
# identity of the hosts :gate and :prog (test/gate/audit.ae) names the same exclusions. No executable.
# C9: ci's namespaces (arbace/c, arbace/repr/c) and arbace.lang.CInterp are embedded, so the key hashes them.
# The re-seed after the backlog (the user, 2026-11-03): bin/lib/version.bash's arbace_runtime_key and
# bin/lib/javac-key.bash's arbace_javac_key leave out the crops' Go forms too (go/arbace/{oi,scm,scminterp,py,libm}),
# run for real (sha256sum) on the fabricated checkout: a change under each moves neither key, a change to jrt's, ci's
# or cinterp's Go forms moves both; the audit's :javac host names the same exclusions.
# W2 (doc/W-WINDOW.md, the keys at W2): repr/scheme, arbace/scheme, repr/cpp, repr/llvm, arbace/cpp, repr/python and arbace/python
# embedded, and the Go forms oi, scm, scminterp, py and libm copied into the program and javac's tool: all of them hashed by gate_key
# and the javac key (the audit's :gate and :javac name none of them), the Go forms left out of arbace_runtime_key alone
# (arbace_runtime_not, W-P3 (a)); C++'s oracle check tools (ncheck, tcheck, mutate and its expect, D341-1 (a); W-P4 (a)), rsi's and llvmi's tools (W-P5 (a),
# W-D4 (a)), repr/ocaml (W-D5 (a)) and oicapi, hs, expat, pyexpat and pyi's lazy modules (W-P6 (a)) stay out of every key.
# RV4 (2026-12-02): riscv64's decoder, printer and decode check (arbace/asm/riscv64/{decode,print,decode_check}.ae) out of every key.
# RV6 (2026-12-02): riscv64's linker, its views and lld's tests' runner (arbace/asm/riscv64/{link,linkview,lldcheck}.ae) likewise.
# RV5 (2026-12-02): riscv64's object assembler and object verdict (arbace/asm/riscv64/{obj,objcheck}.ae) out of every key.
# MLIR (queue 631, MLS21 (a)): repr/mlir, arbace/mlir, the shared arbace.filecheck, mliri's Go forms, their scripts' libraries, mlir/ and test/mlir/ out of every key.
# MLS6 (a) (queue 633): the TableGen the assembly and MLIR crops share, arbace/tablegen.ae (arbace/asm/tablegen.ae before), out of every key.
# JavaScript (queue 658, JS0): repr/js, arbace/js, go/arbace/js and jsi, their scripts' libraries out of every key.
# CR1 (doc/core/SPEC.md): the core's kernel, arbace/kernel.ae and arbace/kernel/ (CR2's arbace.kernel.c with them), out of every key.
# CR11's slices 2 (queues 707-724; the audit's rules since queue 808): the core's evaluators go/arbace/core{wasm,ocaml,py,hs}, each
# built into its light driver alone, out of every key.
# CR10-A28 (a) (doc/core/SPEC.md §17.12, queue 807): CR10's attach layer, arbace/attach.ae and arbace/attach/, out of every key.
# By hand: test/gate/gate-key-crops-test.bash [ARBACE_GO [VERSION_BASH [AUDIT_AE [JAVAC_KEY_BASH]]]]   (older copies to test)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
ago=${1:-$src/bin/arbace-go}
ver=${2:-$src/bin/lib/version.bash}
aud=${3:-$src/test/gate/audit.ae}
jkb=${4:-$src/bin/lib/javac-key.bash}
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
d=$(mktemp -d "$TMPDIR/gate-key-crops-test.XXXXXX"); trap 'rm -rf "$d"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
for f in gate_key gate_rest_key; do sed -n "/^$f() {/,/^}/p" "$ago"; done > "$d/fns.bash"
sed -n '/^arbace_embedded_sources() {/,/^}/p' "$ver" >> "$d/fns.bash"
sed -n '/^arbace_embedded_resources() {/,/^}/p' "$ver" >> "$d/fns.bash"
grep -q '^gate_rest_key() {' "$d/fns.bash" && grep -q '^arbace_embedded_sources() {' "$d/fns.bash" \
  && grep -q '^arbace_embedded_resources() {' "$d/fns.bash" \
  || { echo "FAIL: gate_key, gate_rest_key, arbace_embedded_sources or arbace_embedded_resources not found"; exit 1; }

excluded="bin/lib/ci/check bin/lib/oi/suite.bash bin/lib/repr-cpp/roundtrip bin/lib/crops/c2j-check bin/lib/hsi/check bin/lib/si/x bin/lib/pyi/x
bin/lib/crops/apk-pin.bash bin/lib/repr-python/python-pin.bash bin/lib/repr-scheme/chez-pin.bash bin/lib/repr-llvm/llvm-pin.bash
bin/lib/repr-scheme/chibi-pin.bash bin/lib/rv64i-torture/riscv-gcc-pin.bash bin/lib/repr-c/gcc-pin.bash bin/lib/repr-haskell/ghc-pin.bash
go/arbace/hs.ae go/arbace/hs/machine.ae go/arbace/oicapi.ae go/arbace/oicapi/x.ae go/arbace/expat.ae go/arbace/pyexpat/x.ae go/arbace/pysqlite3/x.ae go/arbace/pyssl.ae
jdk/ocaml/ocaml/rt.ae jdk/ocaml/ocaml/rt/NInt.ae
arbace/repr/cpp/ncheck.ae arbace/repr/cpp/tcheck.ae arbace/repr/llvm/mutate.ae arbace/repr/llvm/expect.ae arbace/rust.ae arbace/rust/x.ae arbace/llvm/run.ae
arbace/repr/ocaml.ae arbace/repr/ocaml/print.ae arbace/repr/haskell.ae arbace/repr/rust/x.ae
go/arbace/x86i.ae go/arbace/x86i/cpu.ae go/arbace/emu.ae go/arbace/emu/as.ae go/arbace/a64i.ae go/arbace/a64i/exec.ae go/arbace/rv64i.ae go/arbace/rv64i/exec.ae go/arbace/cix86.ae go/arbace/cix86/call.ae
arbace/repr/wasm.ae arbace/repr/wasm/x.ae arbace/wasm/x.ae go/arbace/wai.ae go/arbace/wai/x.ae bin/lib/repr-wasm/x bin/lib/wai/x
go/arbace/corewasm.ae go/arbace/corewasm/x.ae go/arbace/coreocaml.ae go/arbace/coreocaml/x.ae go/arbace/coreworlds.ae go/arbace/coreworlds/x.ae go/arbace/corepy.ae go/arbace/corepy/x.ae
go/arbace/corehs.ae go/arbace/corehs/x.ae go/arbace/hscompiled.ae go/arbace/hscompiled/x.ae
go/arbace/coreunits.ae go/arbace/coreunits/x.ae go/arbace/corecheck.ae go/arbace/corecheck/x.ae
bin/lib/rv64i/x bin/lib/rv64i/go-check.bash bin/lib/rv64i-torture/cc-wrap arbace/asm/riscv64/torture.ae arbace/asm/riscv64/torture_run.ae
arbace/repr/asm.ae arbace/repr/asm/dis.ae arbace/repr/asm/riscv64/gnu.ae arbace/repr/asm/riscv64/goasm.ae
arbace/repr/asm/riscv64/enc.ae arbace/repr/asm/riscv64/encheck.ae arbace/repr/asm/riscv64/matint.ae arbace/repr/asm/riscv64/relax.ae
asm/riscv64/go/cmd/vendor/golang_org/x/arch/riscv64/riscv64asm.ae
arbace/asm/riscv64/decode.ae arbace/asm/riscv64/print.ae arbace/asm/riscv64/decode_check.ae
arbace/asm/riscv64/link.ae arbace/asm/riscv64/linkview.ae arbace/asm/riscv64/lldcheck.ae
arbace/asm/riscv64/obj.ae arbace/asm/riscv64/objcheck.ae arbace/asm/riscv64/dgen.ae arbace/asm/riscv64/eval.ae
arbace/repr/jvm.ae arbace/repr/jvm/full.ae arbace/repr/jvm/symbolic.ae arbace/repr/jvm/assemble.ae arbace/repr/jvm/checks.ae arbace/repr/jvm/mutants.ae arbace/jvm/x.ae
arbace/repr/mlir.ae arbace/repr/mlir/lex.ae arbace/mlir/ods.ae arbace/mlir/lit.ae arbace/filecheck.ae arbace/filecheck/regex.ae go/arbace/mliri.ae go/arbace/mliri/x.ae
bin/lib/repr-mlir/x bin/lib/mliri/x mlir/ods.edn test/mlir/corpora.edn arbace/tablegen.ae
arbace/repr/js.ae arbace/repr/js/lex.ae arbace/js.ae arbace/js/x.ae go/arbace/js.ae go/arbace/js/x.ae go/arbace/jsi.ae go/arbace/jsi/x.ae
bin/lib/repr-js/x bin/lib/jsi/x
arbace/kernel.ae arbace/kernel/mlir.ae arbace/kernel/c.ae arbace/c/btf.ae arbace/attach.ae arbace/attach/server.ae arbace/attach/haskell.ae
bin/lib/attach/program.bash bin/lib/kernel-build"
kept="go/arbace/ci.ae go/arbace/ci/expr.ae go/arbace/cinterp.ae go/arbace/cinterp/natives.ae go/arbace/crt.ae go/arbace/crt/mem.ae
arbace/c.ae arbace/c/build.ae arbace/c/cinterp.ae arbace/repr/c.ae arbace/repr/c/lex.ae arbace/lang/CInterp.ae
arbace/repr/cpp.ae arbace/repr/cpp/convert.ae arbace/repr/llvm.ae arbace/repr/llvm/read.ae arbace/cpp/lower.ae arbace/cpp/rt/eh.c.ae
arbace/repr/scheme.ae arbace/repr/scheme/read.ae arbace/scheme/aot.ae arbace/repr/python.ae arbace/repr/python/print.ae
arbace/python.ae arbace/python/scope.ae
go/arbace/oi.ae go/arbace/oi/apply.ae go/arbace/scm.ae go/arbace/scm/eval.ae go/arbace/scminterp.ae go/arbace/scminterp/natives.ae
go/arbace/py.ae go/arbace/py/frame.ae go/arbace/libm.ae go/arbace/libm/libm.ae
go/arbace/clib/x.ae go/arbace/clib/worlds/worlds.ae go/arbace/pyctypes/x.ae go/arbace/pybz2/x.ae go/arbace/pyzstd.ae
go/arbace/gomath.ae go/arbace/gomath/sin.ae go/arbace/gomath/cmplx.ae go/arbace/gomath/cmplx/tan.ae
go/arbace/gomath/gcamd64.ae go/arbace/gomath/gcamd64/exp.ae
arbace/lang/SchemeInterp.ae arbace/scheme/interp.ae arbace/scheme/resource.ae scheme/psyntax/psyntax.pp.ae
arbace/core.ae arbace/o2j.ae arbace/http.ae arbace/tls/x.ae arbace/go/check.ae arbace/repr/go.ae
go/arbace.ae go/arbace/api.ae go/arbace/goi.ae go/arbace/goi/x.ae go/arbace/jrt/x.ae go/arbace/repr/go/godump.ae
go/arbace/gotable.edn go/arbace/cmd/arbace/image.ae go/arbace/cimore/x.ae arbace/lang/RT.ae
jdk/forms/java.base/x.ae jdk/data/x jdk/edge.edn jdk/sources.txt overlay/go/runtime.ae overlay/jdk/variants/x.ae
x509roots/x bin/lib/tls-checks.bash bin/lib/version.bash bin/lib/repr-go/x bin/lib/cimore/x test/java-fixtures/x.ae
tamago/goroot/x.ae tools/godump/main.go"
r=$d/root
for f in $excluded $kept; do mkdir -p "$r/$(dirname "$f")"; echo x > "$r/$f"; done
mkdir -p "$d/goroot"; echo go-fake > "$d/goroot/VERSION"

# listed FN: the files FN's key hashes (its input, stubbed)
listed() {
  env -i PATH="$PATH" ARBACE_GOROOT="$d/goroot" bash -c '
    root=$1; . "$4"; . "$2"
    xargs() { cat; }; sha256sum() { cat; }; cut() { cat; }
    "$3"' _ "$r" "$d/fns.bash" "$1" "$ver"
}
gk=$(listed gate_key); rk=$(listed gate_rest_key)
grep -qx go-fake <<< "$gk" && grep -qx arbace/core.ae <<< "$gk" || { echo "FAIL: gate_key's stubbed run printed no list"; echo "$gk" | head; exit 1; }
for f in $excluded; do
  if grep -qxF "$f" <<< "$gk"; then bad "gate_key hashes $f"; else ok "gate_key leaves out $f"; fi
done
for f in $kept; do
  if grep -qxF "$f" <<< "$gk"; then ok "gate_key hashes $f"; else bad "gate_key leaves out $f"; fi
done
for f in bin/lib/ci/check bin/lib/oi/suite.bash bin/lib/repr-cpp/roundtrip bin/lib/crops/c2j-check bin/lib/hsi/check; do
  if grep -qxF "$f" <<< "$rk"; then bad "gate_rest_key hashes $f"; else ok "gate_rest_key leaves out $f"; fi
done
for f in bin/lib/tls-checks.bash bin/lib/cimore/x overlay/go/runtime.ae x509roots/x; do
  if grep -qxF "$f" <<< "$rk"; then ok "gate_rest_key hashes $f"; else bad "gate_rest_key leaves out $f"; fi
done

# the audit's identities: :gate's and :prog's vectors (up to the next host) name the same exclusions
host_block() { awk -v h="$1" '$0 ~ "^ *(\\{)?:" h " " {f=1} f && $0 ~ /^ *:[a-z-]+ / && $0 !~ "^ *(\\{)?:" h " " {exit} f' "$aud"; }
gb=$(host_block gate); pb=$(host_block prog)
[ -n "$gb" ] && [ -n "$pb" ] || { echo "FAIL: no :gate or :prog in $aud"; exit 1; }
# (bin/lib/crops/, e6f88eb3's c2j-check: in arbace_crop_paths since batch 1, so in crop-rules, checked below)
for p in '!bin/lib/ci/' '!bin/lib/oi/' '!bin/lib/repr-cpp/' '!jdk/ocaml/' '!bin/lib/hsi/' '!go/arbace/hs.ae' '!go/arbace/hs/' \
         'scheme/psyntax/psyntax.pp.ae'; do
  if grep -qF "\"$p\"" <<< "$gb"; then ok "audit :gate names $p"; else bad "audit :gate does not name $p"; fi
done
# W2: the embedded crops' Go forms and namespaces are read (copied into the program, compiled with it), so the audit's :gate leaves
# none of them out (crop-rules neither: checked below with the list)
for p in '!go/arbace/oi.ae' '!go/arbace/oi/' '!go/arbace/scm.ae' '!go/arbace/scm/' '!go/arbace/scminterp.ae' '!go/arbace/py.ae' \
         '!go/arbace/py/' '!go/arbace/libm.ae' '!go/arbace/libm/' '!arbace/repr/cpp/' '!arbace/cpp/' '!arbace/scheme/' '!arbace/python/' \
         '!arbace/repr/scheme/' '!arbace/repr/python/' '!arbace/repr/llvm/'; do
  if grep -qF "\"$p\"" <<< "$gb$(sed -n '/^(def crop-rules/,/\])$/p' "$aud")"; then bad "audit :gate or crop-rules still name $p"
  else ok "audit :gate and crop-rules do not name $p"; fi
done
for p in '!bin/lib/ci/' '!bin/lib/oi/' '!bin/lib/repr-cpp/' '!bin/lib/hsi/'; do
  if grep -qF "\"$p\"" <<< "$pb"; then ok "audit :prog names $p"; else bad "audit :prog does not name $p"; fi
done
# the runtime's and javac's tool's keys (the re-seed after the backlog, the user 2026-11-03; W2): computed for real on the
# fabricated checkout, before and after a change to one file; the embedded crops' Go forms move the javac key and not the
# runtime key (W-P3 (a)), the crops' Go forms still out move neither, jrt's, ci's and cinterp's move both
sed -n '/^arbace_runtime_key() {/,/^}/p' "$ver" > "$d/keys.bash"
sed -n '/^arbace_javac_key() {/,/^}/p' "$jkb" >> "$d/keys.bash"
grep -q '^arbace_runtime_key() {' "$d/keys.bash" && grep -q '^arbace_javac_key() {' "$d/keys.bash" \
  || { echo "FAIL: arbace_runtime_key or arbace_javac_key not found"; exit 1; }
crop_go="go/arbace/oi.ae go/arbace/oi/apply.ae go/arbace/scm.ae go/arbace/scm/eval.ae go/arbace/scminterp.ae
go/arbace/scminterp/natives.ae go/arbace/py.ae go/arbace/py/frame.ae go/arbace/libm.ae go/arbace/libm/libm.ae
go/arbace/clib/x.ae go/arbace/clib/worlds/worlds.ae go/arbace/pyctypes/x.ae go/arbace/pybz2/x.ae go/arbace/pyzstd.ae
go/arbace/gomath.ae go/arbace/gomath/sin.ae go/arbace/gomath/cmplx/tan.ae go/arbace/gomath/gcamd64/exp.ae"
out_go="go/arbace/hs.ae go/arbace/hs/machine.ae go/arbace/oicapi.ae go/arbace/oicapi/x.ae go/arbace/expat.ae go/arbace/pyexpat/x.ae go/arbace/pysqlite3/x.ae go/arbace/wai.ae go/arbace/wai/x.ae go/arbace/pyssl.ae"
for f in seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256 \
         bin/arbace-go bin/j2g bin/repr-go bin/build-go bin/jrt bin/seed bin/goi bin/javac-vendor; do
  mkdir -p "$r/$(dirname "$f")"; echo x > "$r/$f"
done
keys() {
  env -i PATH="$PATH" ARBACE_GOROOT="$d/goroot" TMPDIR="$TMPDIR" bash -c '
    . "$3"; . "$2"; echo "runtime $(arbace_runtime_key "$1")"; echo "javac $(arbace_javac_key "$1")"' _ "$r" "$d/keys.bash" "$ver"
}
k0=$(keys)
grep -qE '^runtime [0-9a-f]{64}$' <<< "$k0" && grep -qE '^javac [0-9a-f]{64}$' <<< "$k0" \
  || { echo "FAIL: the keys' run printed no keys"; echo "$k0"; exit 1; }
for f in $out_go; do
  echo changed >> "$r/$f"
  k=$(keys)
  for n in runtime javac; do
    if [ "$(echo "$k" | grep "^$n ")" = "$(echo "$k0" | grep "^$n ")" ]; then ok "arbace_${n}_key unmoved by a change to $f"
    else bad "arbace_${n}_key moved by a change to $f"; fi
  done
done
for f in $crop_go; do
  k1=$(keys); echo changed >> "$r/$f"; k=$(keys)
  if [ "$(echo "$k" | grep "^runtime ")" = "$(echo "$k1" | grep "^runtime ")" ]; then ok "arbace_runtime_key unmoved by a change to $f"
  else bad "arbace_runtime_key moved by a change to $f"; fi
  if [ "$(echo "$k" | grep "^javac ")" != "$(echo "$k1" | grep "^javac ")" ]; then ok "arbace_javac_key moved by a change to $f (W2)"
  else bad "arbace_javac_key unmoved by a change to $f (W2: copied into javac's tool)"; fi
done
for f in go/arbace/jrt/x.ae go/arbace/ci/expr.ae go/arbace/cinterp/natives.ae arbace/lang/RT.ae; do
  k1=$(keys); echo changed >> "$r/$f"; k=$(keys)
  for n in runtime javac; do
    if [ "$(echo "$k" | grep "^$n ")" != "$(echo "$k1" | grep "^$n ")" ]; then ok "arbace_${n}_key moved by a change to $f"
    else bad "arbace_${n}_key unmoved by a change to $f"; fi
  done
done
jb=$(host_block javac)
[ -n "$jb" ] || { echo "FAIL: no :javac in $aud"; exit 1; }
for p in '!go/arbace/oi.ae' '!go/arbace/oi/' '!go/arbace/scm.ae' '!go/arbace/scm/' '!go/arbace/scminterp.ae' \
         '!go/arbace/scminterp/' '!go/arbace/py.ae' '!go/arbace/py/' '!go/arbace/libm.ae' '!go/arbace/libm/'; do
  if grep -qF "\"$p\"" <<< "$jb"; then bad "audit :javac still names $p (W2)"; else ok "audit :javac does not name $p (W2)"; fi
done
# PYS30 (a), the keys commit (doc/GATE-SURVEY.md, "As built: GT9 (write-ahead)"): bin/lib/version.bash's arbace_crop_paths, the one
# list of the crops' paths, out of all three keys: gate_key, arbace_runtime_key and arbace_javac_key computed for real on the
# fabricated checkout (gate_key with its scripts beside), a new file under each crop path moves none of them; an embedded path
# (the runtime's, jrt's, an embedded namespace) still moves those that hash it; embed.ae's excluded and the audit's crop-rules
# name the list's Arbace namespaces and paths alike
set -f  # the list's patterns are words here, never globs
sed -n '/^gate_key() {/,/^}/p' "$ago" > "$d/gk.bash"
cat "$d/keys.bash" "$d/gk.bash" > "$d/keys3.bash"
mkdir -p "$r/bin/lib"; cp "$ver" "$r/bin/lib/version.bash"; cp "$jkb" "$r/bin/lib/javac-key.bash"
keys3() {
  env -i PATH="$PATH" ARBACE_GOROOT="$d/goroot" TMPDIR="$TMPDIR" bash -c '
    root=$1; . "$2"; . "$3"
    echo "gate $(gate_key)"; echo "runtime $(arbace_runtime_key "$1")"; echo "javac $(arbace_javac_key "$1")"' _ "$r" "$ver" "$d/keys3.bash"
}
crops=$(env -i PATH="$PATH" bash -c '. "$1"; printf "%s\n" "${arbace_crop_paths[@]}"' _ "$ver")
[ "$(echo "$crops" | wc -l)" -ge 30 ] && ok "arbace_crop_paths: $(echo "$crops" | wc -l) patterns" || bad "arbace_crop_paths: $(echo "$crops" | wc -l) patterns"
b0=$(keys3)
grep -qE '^gate [0-9a-f]{64}$' <<< "$b0" && grep -qE '^runtime [0-9a-f]{64}$' <<< "$b0" && grep -qE '^javac [0-9a-f]{64}$' <<< "$b0" \
  || { echo "FAIL: the three keys' run printed no keys"; echo "$b0"; exit 1; }
for p in $crops; do
  f=${p%\*}; case $p in *'*') f=${f}gt9-new.ae ;; esac
  mkdir -p "$r/$(dirname "$f")"; echo new > "$r/$f"
  k=$(keys3)
  if [ "$k" = "$b0" ]; then ok "a file at $f moves no key (gate, runtime, javac)"
  else bad "a file at $f moves $(for n in gate runtime javac; do [ "$(echo "$k" | grep "^$n ")" = "$(echo "$b0" | grep "^$n ")" ] || printf '%s ' "$n"; done)"; fi
  rm -f "$r/$f"
done
for spec in "arbace/core.ae gate javac" "arbace/repr/java/read.ae javac" "arbace/lang/RT.ae gate runtime javac" "go/arbace/jrt/x.ae gate runtime javac" \
            "go/arbace/ci/expr.ae gate runtime javac" "arbace/o2j.ae gate javac" "jdk/forms/java.base/x.ae gate runtime javac" \
            "arbace/repr/cpp/convert.ae gate javac" "arbace/cpp/lower.ae gate javac" "arbace/scheme/rt.ae gate javac" \
            "arbace/python/scope.ae gate javac" "arbace/repr/python/print.ae gate javac" "go/arbace/oi/apply.ae gate javac" \
            "go/arbace/py/frame.ae gate javac" "go/arbace/scminterp/natives.ae gate javac" "arbace/lang/SchemeInterp.ae gate runtime javac"; do
  set -- $spec; f=$1; shift
  k1=$(keys3); mkdir -p "$r/$(dirname "$f")"; echo "moved $RANDOM" >> "$r/$f"; k=$(keys3)
  moved=$(for n in gate runtime javac; do [ "$(echo "$k" | grep "^$n ")" = "$(echo "$k1" | grep "^$n ")" ] || printf '%s ' "$n"; done)
  [ "$moved" = "$* " ] && ok "a change to $f moves $*" || bad "a change to $f moves '${moved}', not '$* '"
done
# the list and its mirrors
emb=$(sed -n '/^(def excluded/,/^   "arbace\/instant_timestamp.ae"\])/p' "$src/arbace/j2g/embed.ae")
for p in $(echo "$crops" | grep '^arbace/'); do
  q=${p%\*}
  if grep -qF "\"$q\"" <<< "$emb"; then ok "embed.ae's excluded names $q"; else bad "embed.ae's excluded does not name $q"; fi
done
cr=$(sed -n '/^(def crop-rules/,/\])$/p' "$aud")
for p in $crops; do
  q="!$(sed 's|/\*$|/|' <<< "$p")"   # (a directory's rule ends in its slash; a name's beginning, bin/lib/kernel-*, keeps its star)
  if grep -qF "\"$q\"" <<< "$cr"; then ok "the audit's crop-rules name $q"; else bad "the audit's crop-rules do not name $q"; fi
done
# queue 808: each rule names a path of the list, by name (the count below then only confirms it)
# (no pipe into grep -q: it leaves at the first match, and under pipefail the writer's SIGPIPE is then the pipe's failure)
bare=$(sed 's|/\*$|/|' <<< "$crops")
for q in $(echo "$cr" | grep -o '"![^"]*"' | tr -d '"'); do
  if grep -qxF "${q#!}" <<< "$bare"; then ok "arbace_crop_paths names the audit's rule $q"
  else bad "arbace_crop_paths does not name the audit's rule $q"; fi
done
[ "$(echo "$cr" | grep -o '"![^"]*"' | wc -l)" = "$(echo "$crops" | wc -l)" ] && ok "the audit's crop-rules are the list, no more" \
  || bad "the audit's crop-rules: $(echo "$cr" | grep -o '"![^"]*"' | wc -l) rules, the list $(echo "$crops" | wc -l)"
[ "$(grep -c 'crop-rules seed-pins build-scripts)' "$aud")" = 4 ] && ok "the audit's :gate, :javac, :prog and :javac-prog take crop-rules" \
  || bad "crop-rules in $(grep -c 'crop-rules seed-pins build-scripts)' "$aud") of the audit's four hosts"

[ $fails = 0 ] && { echo "PASS: gate-key-crops-test"; exit 0; }
echo "FAIL: gate-key-crops-test, $fails failures"; exit 1
