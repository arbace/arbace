#!/bin/bash
# A function (or a subshell) that relies on `set -e` and is called where bash switches errexit off (`f || …`, `if f`, `x=$(f)`,
# `( f ) || exit`) passes over its failing commands (fail-open-3-1224). Held here, the worst of the sites: a key, a marker or a
# record written, or "ok" said, after a step that failed. Each runs the script's own function, taken from its text, on planted
# commands, in the way its caller calls it.
#  - bin/rsi runtime_ci: runtime-build --ci runs as a process of its own (lower-rt's failure; lowered.key not written)
#  - bin/repr-haskell corpus_fetch (a tarball not the corpus's digest passed; an extraction that failed marked done) and
#    target_libffi (the same marker)
#  - test/oracle-records/oracle.bash oracle_make, the packs' record writer (the manifest not written, the pin moved, "packed")
#  - bin/repr-ocaml floor --record (the floor not written, "recorded"), bin/rv64i-torture unpack (.ok), bin/hsi build_hsi (the
#    key beside the earlier executable), bin/pyi aot_module_rebuild (the runtime's key beside a print that failed)
#  - (fail-open-4-1224) bin/repr-scheme check, repr-haskell tree_level, repr-rust mirror, javad source_module, bin/rust-front's verbs
# No toolchain and no Arbace executable.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-errexit-test.XXXXXX"); trap 'rm -rf "${t:?}"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { # fn FILE NAME: the function's own text
  local b; b=$(sed -n "/^$2() {/,/^}/p" "$here/$1")
  [ -n "$b" ] || { echo "fail-open-errexit-test: no function $2 in $1" >&2; exit 2; }
  printf '%s\n' "$b"
}
# planted NAME: the script on stdin run as the scripts run (set -euo pipefail), its status in $rc, its output in $t/NAME.log
planted() { { echo 'set -euo pipefail'; cat; } > "$t/$1.bash"; rc=0; bash "$t/$1.bash" > "$t/$1.log" 2>&1 || rc=$?; }
held() { # held NAME WHAT MARK: the run failed and MARK was not written
  if [ "$rc" != 0 ] && [ ! -e "$3" ]; then ok "$2"; else no "$2 (rc $rc, $([ -e "$3" ] && echo "${3##*/} written" || echo "no ${3##*/}")): $(tail -3 "$t/$1.log" | tr '\n' ' ')"; fi
}

# ---- bin/rsi: runtime-ci's build of the lowered C, lower-rt failing
mkdir -p "$t/rsi/r/bin" "$t/rsi/std/ir/core"; : > "$t/rsi/std/ir/core/a.ll"
{ cat <<EOF
#!/bin/bash
set -euo pipefail
root=$t/rsi/r
std_ir_dir() { echo $t/rsi/std; }
std_ir_current() { :; }
std_pack_dir() { :; }
disk_ok() { :; }
lowered_key() { echo key; }
arbace_tool() {
  case \$3 in
    lower-list) cut -f3 "\$4" | while read -r d; do : > "\$d/lowered.c"; done ;;
    lower-rt) return 1 ;;
  esac
}
EOF
  fn bin/rsi runtime_build
  echo '[ "$1" = runtime-build ] && { shift; runtime_build "$@"; }'; } > "$t/rsi/r/bin/rsi"
chmod +x "$t/rsi/r/bin/rsi"
planted rsi <<EOF
root=$t/rsi/r
std_ir_dir() { echo $t/rsi/std; }
std_ir_current() { :; }
std_pack_dir() { :; }
disk_ok() { :; }
lowered_key() { echo key; }
lowered_current() { return 1; }
arbace_tool() { case \$3 in lower-list) cut -f3 "\$4" | while read -r d; do : > "\$d/lowered.c"; done ;; lower-rt) return 1 ;; esac; }
rc_reader() { :; }
rsi_cb_left_check() { :; }
chost=$t/rsi/std
$(fn bin/rsi runtime_build)
$(fn bin/rsi runtime_ci)
x=\$(runtime_ci $t/rsi/out) || exit 3
EOF
held rsi "rsi runtime-ci: a lowering that failed in runtime-build --ci writes no lowered.key" "$t/rsi/out/lowered.key"
grep -q 'aot-lib) shift; ci=$("$root/bin/rsi" runtime-ci "$@") || exit 1' "$here/bin/rsi" \
  && ok "rsi aot-lib: runtime-ci is a process of its own" || no "rsi aot-lib: runtime-ci is called in this shell"

# ---- bin/repr-haskell corpus_fetch and target_libffi: a planted tarball that is no archive
mkdir -p "$t/hs"; echo 'not an archive' > "$t/hs/t.tar.xz"; sha=$(sha256sum < "$t/hs/t.tar.xz" | cut -c1-64)
corpus() { # corpus NAME SHA: corpus_fetch with SHA the corpus's digest, called as its callers do
  planted "$1" <<EOF
rh=$t/$1 live= ninputs_pin=$t/none
mkdir -p \$rh/corpus; cp $t/hs/t.tar.xz \$rh/corpus/
corpus_file() { echo f; }
arbace_tool() { case \$2 in *':url'*) echo "file:///none/t.tar.xz $2 0 top" ;; *) echo pkg ;; esac; }
haskell_take() { return 1; }
iface_conf() { :; }
corpus_configure() { :; }
hackage_link() { :; }
$(fn bin/repr-haskell corpus_fetch)
corpus_fetch c > $t/$1.out 2>&1 || exit 3
EOF
}
corpus hs-sha 0000
[ "$rc" != 0 ] && ok "repr-haskell corpus_fetch: a tarball that is not the corpus's digest fails" \
  || no "repr-haskell corpus_fetch: a wrong digest passed: $(cat "$t/hs-sha.log" "$t/hs-sha.out" | tr '\n' ' ')"
corpus hs-tar "$sha"
held hs-tar "repr-haskell corpus_fetch: an extraction that failed is not marked done" "$t/hs-tar/corpus/top.extracted"
mkdir -p "$t/ffi/root/test/haskell/target"; cp "$t/hs/t.tar.xz" "$t/ffi/root/t.tar.gz"
planted ffi <<EOF
root=$t/ffi/root rh=$t/ffi/rh
arbace_tool() { echo "file:///none $sha t.tar.gz top/"; }
haskell_take() { return 1; }
$(fn bin/repr-haskell target_libffi)
target_libffi || exit 3
EOF
held ffi "repr-haskell target_libffi: an extraction that failed is not marked done" "$t/ffi/rh/target/libffi.extracted"

# ---- oracle_make: the manifest cannot be written
mkdir -p "$t/om/stage/p" "$t/om/rec/p.tsv.new"; echo x > "$t/om/stage/p/a"; printf 'a\tk\n' > "$t/om/ids"
planted om <<EOF
root=$here
export ARBACE_ORACLE_PACKS=$t/om/store
. $here/test/oracle-records/oracle.bash
oracle_make $t/om/rec/p.sha256 $t/om/stage $t/om/ids planted none || exit 3
EOF
held om "oracle_make: a manifest that cannot be written moves no pin" "$t/om/rec/p.sha256"

# ---- bin/repr-ocaml floor --record: the new floors cannot be written
mkdir -p "$t/fl/floors.tsv.new"; printf 'cmi\tc\t9\n' > "$t/fl/floors.tsv"
planted floor <<EOF
FLOORS=$t/fl/floors.tsv RECORD=1
$(fn bin/repr-ocaml floor)
st=0; floor cmi c 3 || st=1; exit \$st
EOF
[ "$rc" != 0 ] && ! grep -q recorded "$t/floor.log" && ok "repr-ocaml floor --record: floors that cannot be written fail" \
  || no "repr-ocaml floor --record: $(tail -2 "$t/floor.log" | tr '\n' ' ')"

# ---- bin/rv64i-torture unpack: a pack that matches its pin and does not unpack
mkdir -p "$t/rv/packs"; echo junk > "$t/rv/packs/p.tar.xz"; (cd "$t/rv/packs" && sha256sum p.tar.xz > p.tar.xz.sha256)
have=$(cut -d' ' -f1 "$t/rv/packs/p.tar.xz.sha256")
planted rv <<EOF
work=$t/rv/work packs=$t/rv/packs
die() { echo "\$*" >&2; exit 1; }
$(fn bin/rv64i-torture unpack)
d=\$(unpack p) || exit 3
EOF
held rv "rv64i-torture unpack: a pack that does not unpack is not marked .ok" "$t/rv/work/unpacked/p/.ok-$have"

# ---- bin/hsi build_hsi: the new executable is not there to publish; the earlier one stays
mkdir -p "$t/hsi/r/go/arbace" "$t/hsi/w/bin" "$t/hsi/goroot/bin"
for d in hs libm crt ci x86i emu; do mkdir -p "$t/hsi/r/go/arbace/$d"; : > "$t/hsi/r/go/arbace/$d.ae"; done
mkdir -p "$t/hsi/r/test/haskell/hsi"
printf '#!/bin/bash\nexit 0\n' > "$t/hsi/goroot/bin/go"; chmod +x "$t/hsi/goroot/bin/go"
printf '#!/bin/bash\n' > "$t/hsi/w/bin/hsi"; chmod +x "$t/hsi/w/bin/hsi"
planted hsi <<EOF
root=$t/hsi/r WORK=$t/hsi/w ARBACE_GOROOT=$t/hsi/goroot
die() { echo "\$*" >&2; exit 1; }
runtime_print() { mkdir -p "\$1"; }
$(fn bin/hsi build_hsi)
e=\$(build_hsi) || exit 3
EOF
held hsi "hsi build_hsi: no new executable, no key beside the earlier one" "$t/hsi/w/bin/key"

# ---- bin/pyi aot_module_rebuild: the runtime's print fails
mkdir -p "$t/py/aot/mod" "$t/py/bin"; printf '#!/bin/sh\nexit 0\n' > "$t/py/bin/pyi-clib"; chmod +x "$t/py/bin/pyi-clib"
planted pyi <<EOF
root=$t/py AOT=$t/py/aot
die() { echo "\$*" >&2; exit 1; }
runtime_print() { return 1; }
pytls_pkgs() { :; }
$(fn bin/pyi aot_module_rebuild)
aot_module_rebuild key1 || exit 3
EOF
held pyi "pyi aot_module_rebuild: a print that failed writes no runtime.key" "$t/py/aot/mod/runtime.key"

# ---- fail-open-4-1224
# repr-scheme check: a corpus whose fetch fails is not prepared or judged
planted scheme <<EOF
root=$t/scheme sel=()
corpus_fetch() { return 1; }
arbace_tool() { : > $t/scheme.judged; }
unit_names() { :; }
$(fn bin/repr-scheme check)
check || exit 3
EOF
held scheme "repr-scheme check: a corpus not fetched is not judged" "$t/scheme.judged"
# repr-haskell tree_level: a record of dumps that does not serve ends the level before the compare
planted hsd <<EOF
rh=$t/hsd root=$t/hsd jobs=1 live=
dump_corpus() { return 1; }
read_files() { :; }
tree_jobs() { :; }
corpus_file() { echo f; }
arbace_tool() { case "\$*" in *' compare '*) : > $t/hsd.judged ;; esac; }
$(fn bin/repr-haskell tree_level)
tree_level c "" || exit 3
EOF
held hsd "repr-haskell tree level: dumps that are not there are not compared" "$t/hsd.judged"
# repr-rust mirror: a copy that fails ends it (else a side holds the originals, and the level compares them with themselves)
mkdir -p "$t/mi/src" "$t/mi/cand"; : > "$t/mi/files"
planted mirror <<EOF
cp() { case "\$*" in *remove-destination*) command cp "\$@" ;; *) return 1 ;; esac; }
$(fn bin/repr-rust mirror)
mirror $t/mi/src $t/mi/cand $t/mi/out $t/mi/files || exit 3
: > $t/mi/used
EOF
held mirror "repr-rust mirror: a printed tree not laid over the originals fails" "$t/mi/used"
# javad source: a module whose classes are not copied whole writes no list
mkdir -p "$t/jv/v/modules/m/p" "$t/jv/w"; : > "$t/jv/v/modules/m.ok"; : > "$t/jv/v/modules/m/p/A.class"
planted javad <<EOF
root=$t/jv
variant_dir() { echo $t/jv/v; }
platform_root() { echo $t/jv/pl; }
javac_exe() { echo true; }
cp() { case "\$1" in -rl) command mkdir -p "\$3"; return 1 ;; esac; :; }
decompile() { :; }
timeof() { echo -; }
peakof() { echo 0; }
roots() { :; }
build_options() { :; }
javac_script() { :; }
$(fn bin/javad source_module)
source_module g g m $t/jv/w || exit 3
EOF
held javad "javad source: classes not copied whole give no list" "$t/jv/w/m.list"
# bin/rust-front, no pipefail: no verb ends with the status of grep
bad=$(grep -nE '\| *grep .*-v .*;; *(#.*)?$' "$here/bin/rust-front" | grep -v PIPESTATUS | cut -d: -f1 | paste -sd' ')
[ -z "$bad" ] && ok "rust-front: no verb ends with grep's status" || no "rust-front: lines $bad end a verb with grep's status"

# ---- (gate-asked-0102) a bare `wait` ends 0 whatever its jobs did, so `wait || rc=1` asks nothing (bin/hsi dumps and jsi lower-check had
# it): each job by its PID, or its status in a file. `wait || true` says itself that nobody asks
barewait() { grep -rnE '(^|[;&{(]|then|do|if( !)?)[[:space:]]*wait[[:space:]]*(\|\||&&|; *then)' "$@" | grep -vE ':[0-9]+: *#|wait *\|\| *(true|:)'; }
w=$(barewait "$here/bin")
if [ -z "$w" ]; then ok "no script of bin/ asks a bare wait for its jobs' status"; else no "a bare wait asked for its jobs' status: $w"; fi
mkdir -p "$t/wait"; printf '  wait || rc=1\n' > "$t/wait/a"; printf '  if (( i )); then wait || rc=1; fi\n' > "$t/wait/b"; printf '  wait || true\n  wait "$p" || rc=1\n  put wait || exit\n  wait\n' > "$t/wait/c"
[ "$(barewait "$t/wait" | grep -c .)" = 2 ] && ok "control: two planted bare waits found, a wait by PID and a plain one not" || no "the bare waits' control: $(barewait "$t/wait")"

echo "fail-open-errexit-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
