# needs-host
# Item 226 (doc/core/SPEC.md §15.22): a global in .init_array or .fini_array lowered to C constructors and destructors of its
# section's priority, in order (init-array.ll); .preinit_array and an entry with parameters refused by name. No host toolchain.
# Item 226's fix round (the review of c2r-ctor-1222): every other name of the families refused by name, .init_array.foo, a
# priority of six digits, .fini_array.x (F1); .ctors and .dtors (F9); a refusal's line printable when the entry is bytes (F3);
# a section's entries and llvm.global_ctors' in the module's globals' order (F5, as llc and lld lay them out).
. "$(dirname "$0")/lib.bash"
s=$root/test/cpp/selftest
"$root/bin/cppi" lower "$s/init-array.ll" -o "$t/a.c" > "$t/lower.log" 2>&1 || bad "the lowering failed: $(grep -v -i 'warning\|boxing\|recur arg' "$t/lower.log" | head -3)"
w=$(grep -B1 -A3 'cx\$init\$\|cx\$fini\$' "$t/a.c" | grep -oE '__attribute__\(\((con|de)structor(\([0-9]+\))?\)\)|\b(one|two|three|four)\(\)' | paste -sd' ' -)
want='__attribute__((constructor(200))) two() __attribute__((constructor(200))) one() __attribute__((constructor)) three() __attribute__((destructor(101))) four()'
[ "$w" = "$want" ] && ok "the entries are constructors and a destructor of their sections' priorities, in order" || bad "the entries lowered as: $w"
grep -q 'section' "$t/a.c" && bad "a section in the lowered C" || ok "no section left in the C (ci places none)"
for x in preinit args foo digits6 finix dotctors dtors bytes; do
  if "$root/bin/cppi" lower "$s/init-array-$x.ll" -o "$t/$x.c" > "$t/$x.log" 2>&1; then bad "init-array-$x.ll lowered, not refused"
  elif grep -aq 'refused (init-array)' "$t/$x.log"; then ok "init-array-$x.ll refused by name: $(grep -ao 'refused (init-array).*' "$t/$x.log" | cut -c1-120)"
  else bad "init-array-$x.ll: $(grep -v -i 'warning\|boxing\|recur arg' "$t/$x.log" | head -2)"; fi
done
LC_ALL=C grep -q '[^[:print:]]' "$t/bytes.log" && bad "init-array-bytes.ll's refusal prints raw bytes" || ok "init-array-bytes.ll's refusal is printable"
for x in first last; do
  "$root/bin/cppi" lower "$s/init-array-gctors-$x.ll" -o "$t/g$x.c" > "$t/g$x.log" 2>&1 || bad "init-array-gctors-$x.ll: the lowering failed"
  o=$(grep -oE '^cx\$(init|ctor)\$[0-9$]*' "$t/g$x.c" | paste -sd' ' -)
  want='cx$ctor$0 cx$init$0$0'; [ $x = last ] && want='cx$init$0$0 cx$ctor$0'
  [ "$o" = "$want" ] && ok "init-array-gctors-$x.ll: the constructors in the globals' order ($o)" || bad "init-array-gctors-$x.ll: the constructors lowered in the order: $o"
done
finish
