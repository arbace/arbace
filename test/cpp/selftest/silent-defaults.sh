# needs-host
# cpp-silent-1224 (the code generator's silent defaults, read by hand and run on 2026-12-24): each program of
# silent/ compiled by our route alone (arbace.cpp.codegen gen: the native parser, sema, the code generator, the lowering), its C read,
# linked with musl, the exceptions' runtime (bin/cppi runtime) and silent/rt-stub.c (operator new and delete, the guards, the
# terminate handlers: what the lowered runtime would give) and run by ci: its stdout NAME.out, status 0 -- g++ 15.2's and clang++
# 23's runs, which agreed on every program (the queue's data/cpp-silent-1224/for-vm/, 2026-12-24) -- or, with NAME.refused, gen's
# refusal naming that text. Before the cures each printed another answer silently (case-range `20 30 20 30`, ovf `0 ... 0`, cleanup,
# dtor-attr and ctor-prio their calls missing or misordered, ms-struct `4 4`, weak-decl a fault); bitfield40 a control, right
# before and after (the references' too), controls.cpp the cures' other paths (g++'s and clang's output too, the queue's
# 50911871fb, once its overflow results had statements of their own). SILENT_ONLY="NAME..." runs those alone. No compiler.
# NAME.std: the standard the program is generated at (default c++23); one that defines operator new itself runs without the stub's
# (options-silent-1224: std-alloc-*, the allocation functions a standard has).
. "$(dirname "$0")/lib.bash"
d=$root/test/cpp/selftest/silent
cd "$root" || exit 1
"$root/bin/cppi" runtime "$t/rt.c" > "$t/rt.log" 2>&1 || die "the runtime's C: $(tail -2 "$t/rt.log")"
names=${SILENT_ONLY:-$(cd "$d" && ls *.cpp | sed 's/\.cpp$//')}
for n in $names; do
  w=$t/$n; mkdir -p "$w"
  std=c++23; [ -f "$d/$n.std" ] && std=$(cat "$d/$n.std")
  own=(); grep -q '^void \*operator new' "$d/$n.cpp" && own=(-DOWN_ALLOC=1)
  arbace_tool -m arbace.cpp.codegen gen "$d/$n.cpp" "$w/gen" --std "$std" > "$w/gen.log" 2>&1; gst=$?
  if [ -f "$d/$n.refused" ]; then
    if [ "$gst" != 0 ] && grep -qF "$(cat "$d/$n.refused")" "$w/gen.log"; then ok "$n: refused by name ($(cat "$d/$n.refused"))"
    else bad "$n: not refused as $(cat "$d/$n.refused") (gen exits $gst)"; fi
    continue
  fi
  # NAME.sig: the program's definitions but main's, as clang++ -O0 -S -emit-llvm writes them (the queue's), their names, linkage
  # words, parameter names and attribute groups dropped: the psABI's calling convention of each
  if [ -f "$d/$n.sig" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(grep '^define' "$w/gen/gen.ll" | grep -v '@main(' | sed -E 's/dso_local //; s/noundef //g; s/ (internal|linkonce_odr|weak_odr) / /; s/ \{$//; s/ #[0-9]+$//; s/ %[0-9A-Za-z._]+//g') "$d/$n.sig"
    then ok "$n: clang's signatures"
    else bad "$n: the signatures differ from clang's: $(grep '^define' "$w/gen/gen.ll" 2>/dev/null | grep -v '@main(' | head -3 | tr '\n' ' ')"; fi
  fi
  [ -f "$w/gen/gen.c" ] || { bad "$n: no lowered C (gen exits $gst: $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$w/gen.log" | tail -2 | tr '\n' ' '))"; continue; }
  "$root/bin/ci" run ${own[@]+"${own[@]}"} "$w/gen/gen.c" "$t/rt.c" "$d/rt-stub.c" > "$w/out" 2> "$w/err" < /dev/null; st=$?
  if [ "$st" = 0 ] && cmp -s "$w/out" "$d/$n.out"; then ok "$n: status 0, the references' output"
  else bad "$n: status $st, $(diff "$w/out" "$d/$n.out" | grep '^[<>]' | head -4 | tr '\n' ' ') $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$w/err" | tail -1)"; fi
done
finish
