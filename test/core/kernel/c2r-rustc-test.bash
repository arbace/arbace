#!/bin/bash
# Queue 875: the tests of bin/core-kernel c2r-rustc (bin/lib/core/c2r-rustc), the oracle step's logic with no rustc and no gcc: a
# c2r-sample directory made by hand and stub compilers that answer as rustc 1.99.1 answered (the texts of after-tag 225's
# pass: E0308's and the linker's), each program's source saying which answer. The controls' raises are c2r's own. Queue 883:
# the programs rust-front's own checks refused (verdicts types and unsafety) judged by rustc too, refused with the front's code.
#
#   test/core/kernel/c2r-rustc-test.bash DIR     DIR an absolute scratch directory (c2r-controls' rustc/)
#
# A line a case (`   ok   control rustc CASE: ..`, else FAIL); 1 when one fails. Needs a host for c2r (bin/lib/tools.bash's).
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
cd "$root"
d=${1:-}; case $d in /?*) ;; *) echo "c2r-rustc-test: an absolute scratch directory" >&2; exit 2 ;; esac
s=$d/sample b=$d/bin; mkdir -p "$s/rs" "$s/judge" "$b"
: > "$s/c2r.tsv"; : > "$s/judge/verdict.tsv"
# prog N VERDICT STATUS OUTPUT SOURCE: a row of the sample, ci's run and the printed text (`//stub MODE ANSWER`, `//run LINE`)
prog() {
  local n=$1; mkdir -p "$s/$n" "$s/judge/$n"
  printf 'case/%s\t%s\tok\n' "$n" "$n" >> "$s/c2r.tsv"
  printf '%s' "$4" > "$s/judge/$n/ci.out"
  printf '%s' "$4" | sed -E 's/0x(1[0-9a-f]{8}|7f[0-9a-f]{10})\b/0x@/g' | sha256sum | cut -d' ' -f1 > "$s/judge/$n/ci.out.unaddr"
  printf '%s\t%s\tx\t%s\t%s\t0\t\t%s \n' "$n" "$2" "$3" "$(printf '%s' "$4" | sha256sum | cut -d' ' -f1)" "$3" >> "$s/judge/verdict.tsv"
  printf '%s\n' "$5" > "$s/rs/$n.rs"
}
prog p0 equal 0 'one' '//run printf one'
prog p1 equal 0 'x' '//stub any E0308'
prog p2 equal 0 'x' '//run printf y'
prog p3 both-fault 134 'four' '//run printf four; kill -ABRT $$'
prog p4 address 0 'at 0x7ffffefffee0' '//run printf "at 0x7ffffefffe20"'
prog p5 address 0 'at 0x7ffffefffee0' '//run printf "by 0x7ffffefffe20"'
prog p6 equal 3 'x' '//run printf x; exit 4'
prog p7 equal 0 'x' '//stub opt E0308
//run printf x'
prog p8 equal 0 'tu' '//run printf tu'; echo '//stub any E0133' > "$s/rs/p8.tu.rs"
prog p9 equal 0 'shim' '//need shim.c.o
//run printf shim'; echo 'int f;' > "$s/p9/shim.c"
prog p10 equal 0 'x' '//stub any uncoded'
prog p11 refused - 'x' '//run printf x'
echo 'case/p12	p12	not-yet' >> "$s/c2r.tsv"
# front N VERDICT CODE SOURCE: a program rust-front's own check refused (queue 883), its line's code CODE
front() {
  mkdir -p "$s/$1"; printf 'case/%s\t%s\tok\n' "$1" "$1" >> "$s/c2r.tsv"
  printf '%s\t%s\trun-built: %s: refused (%s: the front'"'"'s words)\t-\t-\t-\t-\t-\n' "$1" "$2" "$1" "$3" >> "$s/judge/verdict.tsv"
  printf '%s\n' "$4" > "$s/rs/$1.rs"
}
front p13 types E0308 '//stub any E0308'
front p14 types E0308 '//run printf x'
front p15 unsafety E0133 '//stub any E0308'
cat > "$b/gcc" <<'G'
#!/bin/bash
for a; do case $a in *.c|*.s) [ -f "$a" ] || exit 1 ;; esac; done
while [ $# -gt 0 ]; do [ "$1" = -o ] && echo object > "$2"; shift; done
G
cat > "$b/rustc" <<'R'
#!/bin/bash
[ "$1" = --version ] && { echo "rustc 1.99.1 (a stub)"; exit 0; }
mode=debug exe= rs= eh= args=" $* "
while [ $# -gt 0 ]; do case $1 in -O) mode=opt ;; -o) exe=$2; shift ;; *.rs) rs=$1 ;; link-arg=*/eh.o) eh=1 ;; esac; shift; done
case "$args" in *"--edition 2024 "*"--target x86_64-alpine-linux-musl "*"-C panic=abort "*"-D unsafe_op_in_unsafe_fn "*) ;; *) echo "error: the stub: $args"; exit 1 ;; esac
refuse() {
  case $1 in
    E0308) printf 'error[E0308]: mismatched types\n  --> %s:8:9\n   |\n8  |         abort()\n   |         ^^^^^^^ expected `!`, found `()`\n' "$rs" ;;
    E0133) printf 'error[E0133]: access to union field is unsafe and requires unsafe block\n  --> %s:9:5\n' "$rs" ;;
    uncoded) echo 'error: expected expression, found `;`' ;;
  esac
  echo; echo 'error: aborting due to 1 previous error; 5 warnings emitted'; exit 1
}
case $rs in
  */control-unsafe-bare/*) [ "${STUB_CONTROLS:-}" = accept ] || refuse "${STUB_CONTROLS:-E0133}" ;;
  */control-handler-const/*) grep -q 'as \*const _' "$rs" || { echo "error: the stub: no fault in the text"; exit 1; }; refuse E0308 ;;
  */control-volatile-infer/*) ! grep -q 'read_volatile::<' "$rs" || { echo "error: the stub: no fault in the text"; exit 1; }; refuse E0308 ;;
esac
a=$(sed -n -E "s#^//stub (any|$mode) ##p" "$rs" | head -1); [ -z "$a" ] || refuse "$a"
case $args in *" --crate-type lib "*) echo object > "$exe"; exit 0 ;; esac
[ -n "$eh" ] || { printf 'error: linking with `gcc` failed: exit status: 1\n  = note: undefined reference to `rust_eh_personality`\n\nerror: aborting due to 1 previous error\n'; exit 1; }
need=$(sed -n 's|^//need ||p' "$rs"); [ -z "$need" ] || case $args in *"/$need "*) ;; *) refuse uncoded ;; esac
{ echo '#!/bin/bash'; sed -n 's|^//run ||p' "$rs"; } > "$exe"; chmod +x "$exe"
R
chmod +x "$b/gcc" "$b/rustc"
mkdir -p "$d/good"; cp -r "$s/rs" "$s/judge" "$s/p9" "$d/good/"; awk -F'\t' '$2 ~ /^p([0349]|13)$/' "$s/c2r.tsv" > "$d/good/c2r.tsv"
export ARBACE_RUSTC=$b/rustc ARBACE_GCC=$b/gcc CORE_KERNEL_WORK=$d/work
bin/core-kernel c2r-rustc --from "$s" > "$d/out.txt" 2>&1; rc=$?
STUB_CONTROLS=E0308 bin/core-kernel c2r-rustc --from "$d/good" > "$d/code.txt" 2>&1
STUB_CONTROLS=accept bin/core-kernel c2r-rustc --from "$d/good" > "$d/accept.txt" 2>&1
bin/core-kernel c2r-rustc --from "$d/good" > "$d/good.txt" 2>&1; grc=$?
bad=0
# want CASE FILE REGEX: a line of FILE matches
want() { local l; if l=$(grep -m1 -E -- "$3" "$2"); then echo "   ok   control rustc $1: $(sed 's/^ *//' <<< "$l" | cut -c1-220)"; else echo "   FAIL control rustc $1: no line $3 in $2"; bad=1; fi; }
want equal "$d/out.txt" '^   ok   case/p0 +debug=equal opt=equal tu=-$'
want refused "$d/out.txt" '^   FAIL case/p1 +debug=refused E0308 \(error\[E0308\]: mismatched types p1\.rs:8:9\) opt=refused E0308 '
want output "$d/out.txt" '^   FAIL case/p2 +debug=differs \(status 0, the standard output: 1 bytes, ci 1\)'
want signal "$d/out.txt" '^   ok   case/p3 +debug=equal opt=equal'
want address "$d/out.txt" '^   ok   case/p4 +debug=address opt=address'
want not-address "$d/out.txt" '^   FAIL case/p5 +debug=differs'
want status "$d/out.txt" '^   FAIL case/p6 +debug=differs \(status 4, ci 3\)'
want opt-only "$d/out.txt" '^   FAIL case/p7 +debug=equal opt=refused E0308'
want tu "$d/out.txt" '^   FAIL case/p8 +debug=equal opt=equal tu=refused E0133'
want shim "$d/out.txt" '^   ok   case/p9 +debug=equal opt=equal'
want uncoded "$d/out.txt" '^   FAIL case/p10 +debug=refused uncoded \(error: expected expression'
want not-judged "$d/out.txt" '^   not judged case/p11: '
want by-code "$d/out.txt" '^   refused E0308: 3 builds$'
want plant-E0133 "$d/out.txt" '^   ok   control unsafe-bare: .*refused E0133 '
want plant-E0308 "$d/out.txt" '^   ok   control handler-const: .*refused E0308 '
want plant-infer "$d/out.txt" '^   ok   control volatile-infer: .*refused E0308 '
want plant-code "$d/code.txt" '^   FAIL control unsafe-bare: .*refused E0308 .*, not E0133$'
want plant-accepted "$d/accept.txt" '^   FAIL control unsafe-bare: rustc accepts '
want summary "$d/out.txt" '^core\.kernel c2r-rustc: rustc 1\.99\.1: 11 programs, debug and -O: 9 builds equal to ci, 2 but for printed addresses, refused 5, not linked or differing 6; TUs alone 0, refused 1; '
want front-code "$d/out.txt" '^   ok   case/p13 +front=types E0308 rustc=refused E0308 \(error\[E0308\]: mismatched types p13\.rs:8:9\)$'
want front-built "$d/out.txt" '^   FAIL case/p14 +front=types E0308 rustc=builds: the front.s refusal false \(rust-front.s failure, not c2r.s\)$'
want front-other "$d/out.txt" '^   FAIL case/p15 +front=unsafety E0133 rustc=refused E0308 \(error\[E0308\]: mismatched types p15\.rs:8:9\), not E0133$'
want front-summary "$d/out.txt" '; the front.s refusals 3: refused by rustc with the front.s code 1, built by rustc 1, refused with another code 1; [0-9]+ s$'
want front-good "$d/good.txt" '^   ok   case/p13 +front=types E0308 rustc=refused E0308 '
if [ "$rc" = 1 ] && [ "$grc" = 0 ]; then echo "   ok   control rustc exit: 1 with the failing programs, 0 without them"; else echo "   FAIL control rustc exit: $rc with the failing programs, $grc without ($(tail -1 "$d/good.txt" | cut -c1-200))"; bad=1; fi
exit $bad
