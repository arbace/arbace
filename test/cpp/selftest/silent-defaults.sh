# needs-host
# cpp-silent-1224 (the code generator's silent defaults, read by hand and run on 2026-12-24): each program of
# silent/ compiled by our route alone (arbace.cpp.codegen gen: the native parser, sema, the code generator, the lowering), its C read,
# linked with musl, the exceptions' runtime (bin/cppi runtime) and silent/rt-stub.c (operator new and delete, the guards, the
# terminate handlers: what the lowered runtime would give) and run by ci: its stdout NAME.out, status 0 -- g++ 15.2's and clang++
# 23's runs, which agreed on every program (the queue's data/cpp-silent-1224/for-vm/, 2026-12-24) -- or, with NAME.refused, gen's
# refusal naming that text. Before the cures each printed another answer silently (case-range `20 30 20 30`, ovf `0 ... 0`, cleanup,
# dtor-attr and ctor-prio their calls missing or misordered, ms-struct `4 4`, weak-decl a fault); bitfield40 a control, right
# before and after (the references' too), controls.cpp the cures' other paths (g++'s and clang's output too, the queue's
# 50911871fb, once its overflow results had statements of their own). dead-case-*: main's review for cpp-dead-case-1224, their .out
# g++ 15.2's (clang++ 23 compiles each but dead-case-falls and dead-case-if-else, whose header says why g++ is followed);
# dead-case-throw and -noreturn vary main's u06 and u07 so that no exception runs, and dead-case-gnu-noreturn is the branch's
# own: their .out by the standard.
# cpp-inherit-virtual-1224: inherit-virtual (main's probe, g++ 15.2's and clang++ 23's output, clang's definitions as NAME.defs) and
# inherit-virtual-va (refused by name), constructors inherited through a virtual base; inherit-virtual-2 (the branch's probe), -byvalue (a
# class parameter by value handed on as the same object, N's without a virtual base too), -dropped (the arguments a base's call drops),
# -vbvb, -vbvb-nodef and -two (a58e's reading: a virtual base's virtual base, a double diamond).
# A program that throws at run time belongs to test/cpp/codegen, not here: the stub's __cxa_throw is abort() (cpp-goto-1224's three went there
# as goto-throw-*, what does not throw stayed; cpp-vector-order-1225's dtor-may-throw, noexcept-dtor-value and noexcept-late-specifier too).
# NAME.std: the standard the program is generated at (default c++23); one that defines operator new itself runs without the stub's
# (options-silent-1224: std-alloc-*, the allocation functions a standard has).
# cpp-enum-bool-1224: enum-bool, `enum E : bool` ((E)256 was 0, a constant one 1): clang++ 23.1.5's output, the standard's; g++ 15.2 keeps the low
# bit, its header says so. cpp-enum-bool-2-1224: enum-bool-consts, the same for constants read from the text; array-desig-index refused by name.
# cpp-headers-8-1224: dropped-overload, a call decided without a header's overload that was dropped, refused by name; -unused, the same header, taken.
# cpp-macro-heads-1225: dropped-definition, a member whose definition the header lost, refused by name at its use; -unused, the same header, taken.
# cpp-macro-heads-1225: tparam-ok-hidden-ool, -class, -tmpl and -local, a member's name against the parameter of a definition's header outside the class (300 was 44).
# And member-init-names, a default member initializer against the constructor's parameters (3 was 10).
# cpp-ordinary-cures-1225: constexpr-if-this, an if constexpr's condition in a member function, a member template and a lambda (requires { this->n; } had been
# false, its this unknown); bit-cast and bit-cast-std, __builtin_bit_cast and std::bit_cast in constants and at run time (refused before);
# bit-cast-ptr-const, a pointer's bit_cast in a constant expression, refused by [bit.cast]/3's reason.
# And constexpr-if-lambda-copy, -ref, -member, -this, -template and -nested, an if constexpr's condition in a lambda naming a constexpr local of the
# enclosing function: no odr-use, not captured, read as its constant (refused: read through the closure's this; with [this], "a variable the lambda does not capture").
# outside-default-*, specialization-default-argument and member-enum-underlying, a default argument or an underlying type no definition outside may have, refused;
# member-enum-nested, a member class's enumeration and a partial specialization's defined outside (clang++'s output; g++ refuses the program).
# cpp-this-param-1224: this-param-qualified and -override, an explicit object parameter where none may be, refused by name.
# cpp-this-param-1224: param-dtor, a by-value parameter's destructor where the argument is a braced list, its class from a header.
# cpp-this-param-1224: local-names and -2, names of entities local to qualified functions, NAME.names as g++ 15.2 and clang++ 23 write them.
# cpp-ref-cast-1224: ref-cast-ambiguous, a C-style cast to a reference that two conversion functions bind, refused by name.
# cpp-ref-cast-2-1224: ref-cast-unbound, a static_cast to a reference that only an explicit constructor could make a temporary for, refused.
# cpp-headers-7-1224: hdr7-fold-* (folds in a dependent decltype of a function template's signature) with NAME.names, the mangled names
# of the program's definitions but main's, sorted, as g++ 15.2 and clang++ 23 name them (alike, main's runs): a name no other unit
# could link to is silent here, the program's own calls naming it alike.
# c-va-align-1224: abi-int128-va, abi-va-aligned, variadic arguments aligned at 16 bytes or more, each at the next multiple of it. abi-va-registers:
# those that travel in registers instead (`struct alignas(16) E { long a, b; }`), right where ci lays them so, else refused by name (-odd, -half).
# -vector (GNU vectors, classes of them, empty classes), -float (an eightbyte of one float), -complex-lambda, abi-vector-result; -vector-union and -lambda-pointer refused by name.
# cpp-spec-key-1224: spec-keys, explicit specializations of one type kept apart by their template arguments.
# cpp-inline-vars-1224: header-vars, two-units-vars; unit2/NAME.cpp is the program's second unit, generated and linked with it;
# dropped-variable, a header's variable not built, whose initialization was lost: refused by name.
# cpp-param-shadow-1224: tparam-shadow-*, a template parameter's name declared again within its scope ([temp.local]/6), refused by name
# (generated silently before; refused by both g++ 15.2 and clang++ 23, main's runs); tparam-ok-*, the right neighbours ([temp.local]/7,
# /8, siblings, a friend's name) with their output by both compilers, and those the compilers differ on, which we take (using-nondep-base,
# member-nondep-base, init-capture) or both take (using-block). Not here: /7 in a member's definition outside its class, whose member
# hides the parameter of its name, which the generator gets wrong (it takes the parameter; checker-right/tparam-hidden-ool*).
# cpp-checker-five-1224: partial-friends, a friend class template's partial specializations, whose arguments name private members.
# cpp-checker-road-1224: noexcept-class-operand, a noexcept-specifier's operand of class type.
# cpp-explicit-inst-1224: explicit-inst, -2, -3 with NAME.names and NAME.vars, what explicit instantiations define; explicit-inst-no-*, one that
# defines nothing; static-local-dtor, static-scope-dtor.
# cpp-dep-bases-1225: dep-bases-*, which bases unqualified names are looked up in, and member classes explicitly specialized.
# cpp-dep-bases-1225: surrogate-or-member, an operator() beside a conversion to a pointer to function; -ambiguous, refused by name.
# cpp-owed-3-1225: constant-addresses*, constant-self-address, constant-temporaries*, forward-internal, objects whose initializers are constant
# expressions that hold addresses, read by an earlier dynamic initialization ([basic.start.static]/2: 0 before); static-member-through-object;
# asked-pointer-conversions, operand-conversions (-ambiguous, refused), the conversion function a built-in operator's operand takes ([over.built]);
# asked-hierarchy-casts*, casts within a hierarchy that a requirement asks for.
# cpp-owed-4-1225: mutable-members (1 for the 7 written since), mutable-read, -copy, -part and -assert, refused; operand-enumerations (-ambiguous, refused);
# constant-long-double, what follows one in a constant (6 bytes on before); constant-named-results, right before too.
# And constant-extended-both, a static object's temporaries beside those of a constexpr function's references; friend-declared-late, a friend's declaration seen before its namespace's.
# cpp-implicit-three-1225: throw-moves, -years, -17, -20 (g++'s output, clang++'s too at C++23), throw-parenthesized (clang++'s), what a throw's operand is
# copied or moved by; virtual-implicit-assign, virtual-assign-* (refused), an implicit operator= over a virtual one; virtual-slots (clang++'s, the ABI's
# order); defaulted-const-copy, a `const X &` copy defaulted where the implicit one takes `X &`.
# cpp-adl-off-1225: adl-off-*, where argument-dependent lookup is off ([basic.lookup.argdep]/1, /3): a name in parentheses, a class's member, a
# block's declaration (the associated namespace's function was called, 1 for 2); -wrong-*, a name nothing else finds, refused by name.
# cpp-override-ref-1225: override-ref and -none (g++'s alone), which virtual function one with a ref-qualifier overrides.
# cpp-assign-value-1225: assign-by-value, `X &operator=(X)` is a copy assignment, the copies counted, and which copy of a member a defaulted one calls;
# conv-virtual, a conversion function that overrides; conv-memptr, its pointer to member; abstract-bases, __is_abstract by the final overriders of every base.
# cpp-owed-4-1225: throw-in-operand, an operand that throws before it has its value; and in every row's gen.ll each phi's entries are the blocks that branch
# to its own (phis_wrong), as LLVM asks of the text: our lowering copies on the edges, so an entry too many was not seen in the output.
# (cpp-check-static-init-1225: static-init-readers, -member-before and class-incomplete-in-constants are right for the checker too, CPP_GEN_CHECK=1;
# checker-right/static-init-here.)
# SILENT_ONLY="NAME..." runs those alone. No compiler.
. "$(dirname "$0")/lib.bash"
d=$root/test/cpp/selftest/silent
cd "$root" || exit 1
"$root/bin/cppi" runtime "$t/rt.c" > "$t/rt.log" 2>&1 || die "the runtime's C: $(tail -2 "$t/rt.log")"
cpp_tree
# the control: the tree answers, not the host's /usr/include: with <compare> or <stdio.h> made an #error in a copy of the tree, the
# program that includes it is refused by that text (cpp-silent-sysroot-1224: both were read from the host, unseen where g++ is installed)
rm -rf "$t/planted"; cp -al "$cpp_gen_tree" "$t/planted" || die "no copy of the tree"
for h in c++/15.2.0/compare stdio.h; do
  p=$t/planted/usr/include/$h; [ -f "$p" ] || { bad "the control: the tree has no $h"; continue; }
  mv "$p" "$t/kept"; echo "#error planted ${h##*/}" > "$p"; echo "#include <${h##*/}>" > "$t/planted.cpp"; echo "int main() { return 0; }" >> "$t/planted.cpp"
  if cpp_gen_tree=$t/planted cpp_gen gen "$t/planted.cpp" "$t/planted.gen" --std c++23 > "$t/planted.log" 2>&1 || ! grep -qF "planted ${h##*/}" "$t/planted.log"
  then bad "the control: <${h##*/}> is not read from the tree"; else ok "the control: <${h##*/}> is the tree's"; fi
  rm "$p"; mv "$t/kept" "$p"
done
rm -rf "$t/planted"
# the first phi of the .ll $1 whose entries' blocks are not the ones that branch to its own, as LLVM's verifier asks; nothing where each is right
phis_wrong() {
  awk '/^define/ { split("", e); split("", p); np = 0 }
    /^[-$._a-zA-Z0-9]+:/ { b = $1; sub(/:.*/, "", b); next }
    / = phi / { x = $0; while (match(x, /, %[-$._a-zA-Z0-9]+ \]/)) { np++; at[np] = b; from[np] = substr(x, RSTART + 3, RLENGTH - 5); line[np] = $0; x = substr(x, RSTART + RLENGTH) }; h[b] = $0; next }
    { x = $0; while (match(x, /label %[-$._a-zA-Z0-9]+/)) { e[substr(x, RSTART + 7, RLENGTH - 7), b] = 1; x = substr(x, RSTART + RLENGTH) } }
    /^}/ { for (i = 1; i <= np; i++) { p[at[i], from[i]] = 1; if (!((at[i], from[i]) in e)) { print line[i]; exit } }
      for (k in e) { split(k, q, SUBSEP); if (q[1] in h && !((q[1], q[2]) in p)) { print h[q[1]] " lacks %" q[2]; exit } }; split("", h) }' "$1"
}
# its controls: an entry of no predecessor, a predecessor without its entry, neither
phi_control() { printf 'define i32 @f(i1 %%c) {\nentry:\n  br i1 %%c, label %%a, label %%b\n\na:\n  br label %%e\n\nb:\n  %s\n\ne:\n  %%r = phi i32 [ 1, %%a ]%s\n  ret i32 %%r\n}\n' "$1" "$2" > "$t/phi.ll"; phis_wrong "$t/phi.ll"; }
if [ -n "$(phi_control unreachable ', [ 2, %b ]')" ] && [ -n "$(phi_control 'br label %e' '')" ] && [ -z "$(phi_control 'br label %e' ', [ 2, %b ]')" ] && [ -z "$(phi_control unreachable '')" ]
then ok "the control: a phi's entries are its predecessors"; else bad "the control: a phi's wrong entries are not found"; fi
names=${SILENT_ONLY:-$(cd "$d" && ls *.cpp | sed 's/\.cpp$//')}
for n in $names; do
  w=$t/$n; mkdir -p "$w"
  std=c++23; [ -f "$d/$n.std" ] && std=$(cat "$d/$n.std")
  own=(); grep -q '^void \*operator new' "$d/$n.cpp" && own=(-DOWN_ALLOC=1)
  cpp_gen gen "$d/$n.cpp" "$w/gen" --std "$std" > "$w/gen.log" 2>&1; gst=$?
  if [ -f "$d/$n.refused" ]; then
    if [ "$gst" != 0 ] && grep -qF "$(cat "$d/$n.refused")" "$w/gen.log"; then ok "$n: refused by name ($(cat "$d/$n.refused"))"
    else bad "$n: not refused as $(cat "$d/$n.refused") (gen exits $gst)"; fi
    continue
  fi
  r=$([ ! -f "$w/gen/gen.ll" ] || phis_wrong "$w/gen/gen.ll"); [ -z "$r" ] || { bad "$n: a phi whose entries are not its predecessors:$r"; continue; }
  # NAME.sig: the program's definitions but main's, as clang++ -O0 -S -emit-llvm writes them (the queue's), their names, linkage
  # words, parameter names and attribute groups dropped: the psABI's calling convention of each
  if [ -f "$d/$n.sig" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(grep '^define' "$w/gen/gen.ll" | grep -v '@main(' | sed -E 's/dso_local //; s/noundef //g; s/ (internal|linkonce_odr|weak_odr) / /; s/ \{$//; s/ #[0-9]+$//; s/ %[0-9A-Za-z._]+//g') "$d/$n.sig"
    then ok "$n: clang's signatures"
    else bad "$n: the signatures differ from clang's: $(grep '^define' "$w/gen/gen.ll" 2>/dev/null | grep -v '@main(' | head -3 | tr '\n' ' ')"; fi
  fi
  # (cpp-inherit-virtual-1224) NAME.defs: the same lines sorted, where the order is not judged (the definitions' order differs from
  # clang's there, the callee wanted before its arguments' constructors, as in every constructor call): the names and parameters.
  # NAME.calls: the calls of inheriting constructors (CI1, CI2), each callee and its arguments' types, sorted. Both made from
  # clang++ -O0 -S -emit-llvm's IR by the same functions, defs_of and calls_of: a CI2 that drops its arguments called with none, or with them beyond
  defs_of() { grep '^define' "$1" | grep -v '@main(' | sed -E 's/dso_local //; s/noundef //g; s/ (internal|linkonce_odr|weak_odr) / /; s/ \{$//; s/ nonnull align [0-9]+ dereferenceable\([0-9]+\)//g; s/ unnamed_addr//; s/ #[0-9]+( comdat( align [0-9]+)?)?$//; s/ %[0-9A-Za-z._]+//g' | LC_ALL=C sort; }
  calls_of() { grep -E '(call|invoke) void @_ZN[^(]*CI[12]' "$1" | sed -E 's/ to label .*$//; s/.*(call|invoke) void (@[^(]*)\((.*)\)$/\2(\3)/; s/getelementptr [^)]*\)//g; s/noundef //g; s/nonnull align [0-9]+ dereferenceable\([0-9]+\) //g; s/align [0-9]+ //g; s/ %[A-Za-z0-9._]+//g; s/ -?[0-9]+([,)])/\1/g; s/ptr  */ptr/g' | LC_ALL=C sort; }
  if [ -f "$d/$n.defs" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(defs_of "$w/gen/gen.ll") "$d/$n.defs"
    then ok "$n: clang's definitions"
    else bad "$n: the definitions differ from clang's: $(diff <(defs_of "$w/gen/gen.ll" 2>/dev/null) "$d/$n.defs" | grep '^[<>]' | head -3 | tr '\n' ' ')"; fi
  fi
  if [ -f "$d/$n.calls" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(calls_of "$w/gen/gen.ll") "$d/$n.calls"
    then ok "$n: clang's calls of the inheriting constructors"
    else bad "$n: the inheriting constructors' calls differ from clang's: $(diff <(calls_of "$w/gen/gen.ll" 2>/dev/null) "$d/$n.calls" | grep '^[<>]' | head -3 | tr '\n' ' ')"; fi
  fi
  # (cpp-explicit-inst-1224) NAME.vars: the variables defined, each with its linkage in the IR
  vars_of() { grep -E '^@_Z' "$1" | grep -vE '= (external|extern_weak|available_externally) ' | sed -E 's/^@([^ ]*) = ((weak_odr|linkonce_odr|internal) )?.*/\1 \3/' | sort -u; }
  if [ -f "$d/$n.vars" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(vars_of "$w/gen/gen.ll") "$d/$n.vars"
    then ok "$n: the variables defined"
    else bad "$n: the variables differ: $(diff <(vars_of "$w/gen/gen.ll" 2>/dev/null) "$d/$n.vars" | grep '^[<>]' | head -3 | tr '\n' ' ')"; fi
  fi
  names_of() { grep '^define' "$1" | sed -E 's/^[^@]*@(_Z[A-Za-z0-9_]*)\(.*/\1/; t; d' | sort -u; }
  if [ -f "$d/$n.names" ]; then
    if [ -f "$w/gen/gen.ll" ] && cmp -s <(names_of "$w/gen/gen.ll") "$d/$n.names"
    then ok "$n: the compilers' mangled names"
    else bad "$n: the mangled names differ from the compilers': $([ -f "$w/gen/gen.ll" ] && diff <(names_of "$w/gen/gen.ll") "$d/$n.names" | grep '^[<>]' | head -3 | tr '\n' ' ')"; fi
  fi
  [ -f "$w/gen/gen.c" ] || { bad "$n: no lowered C (gen exits $gst: $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$w/gen.log" | tail -2 | tr '\n' ' '))"; continue; }
  two=()
  if [ -f "$d/unit2/$n.cpp" ]; then
    cpp_gen gen "$d/unit2/$n.cpp" "$w/gen2" --std "$std" > "$w/gen2.log" 2>&1
    [ -f "$w/gen2/gen.c" ] || { bad "$n: no lowered C of its second unit ($(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$w/gen2.log" | tail -2 | tr '\n' ' '))"; continue; }
    two=("$w/gen2/gen.c")
  fi
  "$root/bin/ci" run ${own[@]+"${own[@]}"} "$w/gen/gen.c" ${two[@]+"${two[@]}"} "$t/rt.c" "$d/rt-stub.c" > "$w/out" 2> "$w/err" < /dev/null; st=$?
  if [ "$st" = 0 ] && cmp -s "$w/out" "$d/$n.out"; then ok "$n: status 0, the references' output"
  else bad "$n: status $st, $(diff "$w/out" "$d/$n.out" | grep '^[<>]' | head -4 | tr '\n' ' ') $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$w/err" | tail -1)"; fi
done
finish
