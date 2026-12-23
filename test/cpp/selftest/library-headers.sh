# needs-host
# sysroot-libraries-1223: the libraries' headers of C's and C++'s sysroots (cpp/target/libraries.sha256, c/target/libraries.txt) come by
# digest from the store, never from the host by name: on 2026-12-23 the host's packages had moved, 11 headers were left out with a
# line on stderr, and the sysroot was cached as whole. On a store and places of its own (c_lib_store, c_lib_places) and a small tree
# for cpp_target_tree's: a header that is nowhere refuses, by name, the program that reaches it, in C and in C++, and no other
# program; the sysroot with that hole is not taken again once the header is found, nor one cached before with a hole; an altered
# store file is not taken. No compiler, no corpus.
. "$(dirname "$0")/lib.bash"
. "$root/bin/lib/repr-c/sysroot.bash"; . "$root/bin/lib/repr-cpp/sysroot.bash"
unset ARBACE_C_SYSROOT ARBACE_C_HOST ARBACE_C_TARGET
declare -F c_lib_held > "$t/fn" || die "bin/lib/repr-c/sysroot.bash has no store of the libraries' headers (c_lib_held)"
# the whole store first: a pinned header nowhere on this host is this test's failure too (the gate's C++ steps would refuse it)
/bin/grep -v '^#' "$root/c/target/libraries.txt" > "$t/c.pins"; pins=$root/cpp/target/libraries.sha256
cat "$t/c.pins" "$pins" > "$t/all.pins"; c_lib_held "$t/all.pins" > "$t/all.held"
! /bin/grep '^nowhere' "$t/all.held" && ok "every pinned header is here ($(wc -l < "$t/all.held"))" || bad "pinned headers nowhere here"
# (gcc's record names some of them too: one digest a name)
awk 'NR == FNR {d[$2] = $1; next} ($2 in d) && d[$2] != $1 {print $2; bad = 1} ($2 in d) {n++} END {exit bad || !n}' "$t/all.pins" "$root/test/c/host/headers.sha256" > "$t/apart" \
  && ok "gcc's record has the same digests" || bad "not gcc's record's: $(cat "$t/apart")"
full=$(c_lib_store); own=$t/store; cp -r "$full" "$own"
c_lib_store() { echo "$own"; }
c_lib_places() { [ ! -f "$t/place$1" ] || echo "$t/place$1"; }
c_lib_pack() { return 1; }
hole=/usr/include/linux/random.h; h=$(awk -v i=$hole '$2 == i {print $1}' "$pins"); rm -f "$own/$h"

# a tree in cpp_target_tree's place: a C library of one header, no libstdc++
tree=$t/tree; mkdir -p "$tree/usr/include" "$t/cs/usr/include"; echo 'int musl_here;' > "$t/cs/usr/include/here.h"
echo "$t/cs" > "$tree/c-sysroot"; : > "$tree/tree.sha256"
cpp_target_tree() { echo "$tree"; }
# one cached before this change: named by the list alone, marked done, the header left out
old=$tree-full-$(sha256sum < "$pins" | cut -c1-8); mkdir -p "$old/usr/include"; : > "$old.ok"

a=$(cpp_full_sysroot 2> "$t/a.err"); st=$?
[ $st = 0 ] && [ "$a" != "$old" ] && ok "a sysroot cached with a hole under the list's name is not taken" || bad "exit $st, ${a#"$t"/}"
/bin/grep -q "$hole (sha256 $h) is nowhere" "$t/a.err" && ok "the header that is nowhere is named" || bad "not named: $(cat "$t/a.err")"
printf '#include <linux/random.h>\nint reached;\n' > "$t/reach.cpp"; printf '#include <here.h>\n#include <linux/types.h>\nint away;\n' > "$t/away.cpp"
pp() { ARBACE_C_SYSROOT=$1 "$root/bin/repr-cpp" pp "$2" 2>&1; }
r=$(pp "$a" "$t/reach.cpp"); echo "$r" | /bin/grep -q "pinned header $hole (sha256 $h) is nowhere" && ok "C++: the program that reaches it is refused by its name" || bad "reached: $(echo "$r" | tail -3)"
r=$(pp "$a" "$t/away.cpp"); echo "$r" | /bin/grep -q away && ! echo "$r" | /bin/grep -q 'pinned header' && ok "C++: a program that does not is read" || bad "away: $(echo "$r" | tail -3)"

# the header found, first in a place whose bytes are not the pin's
mkdir -p "$t/place/usr/include/linux"; { cat "$full/$h"; echo; } > "$t/place$hole"
b=$(cpp_full_sysroot 2> "$t/b.err"); [ "$b" = "$a" ] && [ ! -f "$own/$h" ] && ok "control: a place with other bytes is not taken" || bad "other bytes taken: ${b#"$t"/}"
cp "$full/$h" "$t/place$hole"
b=$(cpp_full_sysroot 2> "$t/b.err"); [ "$b" != "$a" ] && [ ! -s "$t/b.err" ] && cmp -s "$b$hole" "$full/$h" \
  && ok "the header found: a sysroot of another name, whole" || bad "found: ${b#"$t"/} $(cat "$t/b.err")"
(cd "$b" && /bin/grep -v '^#' "$pins" | sed 's#  /#  #' | sha256sum -c --quiet) > "$t/sum.log" 2>&1 && ok "each of its headers at its pin" || bad "$(head -3 "$t/sum.log")"
r=$(pp "$b" "$t/reach.cpp"); echo "$r" | /bin/grep -q reached && ! echo "$r" | /bin/grep -q 'pinned header' && ok "C++: the refused program is read now" || bad "read: $(echo "$r" | tail -3)"

# an altered store file: taken again from its place, and with no place not used
echo x >> "$own/$h"; rm -rf "$b" "$b.ok"
c=$(cpp_full_sysroot 2> "$t/c.err"); [ "$c" = "$b" ] && cmp -s "$c$hole" "$full/$h" && ok "an altered store file is taken again" || bad "altered: ${c#"$t"/}"
echo x >> "$own/$h"; rm -rf "$t/place" "$b" "$b.ok"
c=$(cpp_full_sysroot 2> "$t/c.err"); [ "$c" = "$a" ] && ok "an altered store file with no place is not used" || bad "altered, no place: ${c#"$t"/}"

# C's own sysroot, pcre2.h nowhere (the rest of it as ever: musl's tree, c/include)
p=/usr/include/pcre2.h; ph=$(awk -v i=$p '$2 == i {print $1}' "$t/c.pins"); rm -f "$own/$ph"
(c_arbace_sysroot && echo "$ARBACE_C_SYSROOT") > "$t/cc.out" 2> "$t/cc.err"; cc=$(tail -1 "$t/cc.out")
printf '#define PCRE2_CODE_UNIT_WIDTH 8\n#include <pcre2.h>\nint reached;\n' > "$t/reach.c"; printf '#include <stdio.h>\n#include <gmp.h>\nint away;\n' > "$t/away.c"
cpre() { ARBACE_C_SYSROOT=$1 ARBACE_C_TARGET=arbace "$root/bin/repr-c" pp "$2" 2>&1; }
r=$(cpre "$cc" "$t/reach.c"); echo "$r" | /bin/grep -q "pinned header $p (sha256 $ph) is nowhere" && ok "C: the program that reaches pcre2.h is refused by its name" || bad "C reached: $(echo "$r" | tail -3)"
r=$(cpre "$cc" "$t/away.c"); echo "$r" | /bin/grep -q away && ! echo "$r" | /bin/grep -q 'pinned header' && ok "C: a program that does not is read" || bad "C away: $(echo "$r" | tail -3)"
case $cc in "$root"/.tmp/c-target/*) rm -rf "$cc" "$cc.ok" ;; esac
cp "$full/$ph" "$own/$ph"; (c_arbace_sysroot && echo "$ARBACE_C_SYSROOT") > "$t/cc.out" 2>> "$t/cc.err"; c2=$(tail -1 "$t/cc.out")
[ "$c2" != "$cc" ] && cmp -s "$c2$p" "$full/$ph" && ok "C: with pcre2.h a sysroot of another name, whole" || bad "C whole: $c2"
finish
