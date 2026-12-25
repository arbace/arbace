# needs-host
# sysroot-libraries-1223: the libraries' headers of C's and C++'s sysroots (cpp/target/libraries.sha256, c/target/libraries.txt) come by
# digest from the store, never from the host by name: on 2026-12-23 the host's packages had moved, 11 headers were left out with a
# line on stderr, and the sysroot was cached as whole. On a store and places of its own (c_lib_store, c_lib_places) and a small tree
# for cpp_target_tree's: a header that is nowhere refuses, by name, the program that reaches it, in C and in C++, and no other
# program; the sysroot with that hole is not taken again once the header is found, nor one cached before with a hole; an altered
# store file is not taken; no short list of pins and no sysroot with a copy missing passes for whole; clang's recorded IR never stands
# in, under the route auto, for a source refused for such a hole. No compiler, no corpus. Outputs are read from files (under pipefail
# `echo | grep -q` fails by chance on a long one) and for names in no path.
. "$(dirname "$0")/lib.bash"
. "$root/bin/lib/repr-c/sysroot.bash"; . "$root/bin/lib/repr-cpp/sysroot.bash"
unset ARBACE_C_SYSROOT ARBACE_C_HOST ARBACE_C_TARGET
declare -F c_lib_held > "$t/fn" || die "bin/lib/repr-c/sysroot.bash has no store of the libraries' headers (c_lib_held)"
# the whole store first: a pinned header nowhere on this host is this test's failure too (the gate's C++ steps would refuse it)
/bin/grep -v '^#' "$root/c/target/libraries.txt" > "$t/c.pins"; pins=$root/cpp/target/libraries.sha256
cat "$t/c.pins" "$pins" > "$t/all.pins"; c_lib_held "$t/all.pins" > "$t/all.held"
all_here() { [ "$(wc -l < "$1")" = "$(/bin/grep -vc '^#' "$t/all.pins")" ] && ! /bin/grep -q '^nowhere' "$1"; }
all_here "$t/all.held" && ok "every pinned header is here ($(wc -l < "$t/all.held"))" || bad "pinned headers nowhere here: $(/bin/grep '^nowhere' "$t/all.held")"
# (gcc's record names some of them too: one digest a name)
as_gcc() { awk 'NR == FNR {d[$2] = $1; next} ($2 in d) && d[$2] != $1 {print $2; bad = 1} ($2 in d) {n++} END {exit bad || !n}' "$1" "$root/test/c/host/headers.sha256"; }
as_gcc "$t/all.pins" > "$t/apart" && ok "gcc's record has the same digests" || bad "not gcc's record's: $(cat "$t/apart")"
sed 's#^[0-9a-f]\{8\}\(.*/gmp\.h\)$#00000000\1#' "$t/all.pins" > "$t/apart.pins"
! as_gcc "$t/apart.pins" > "$t/apart" && [ "$(cat "$t/apart")" = /usr/include/gmp.h ] && ok "control: gmp.h's digest altered is not gcc's record's" || bad "control: gmp.h altered: $(cat "$t/apart")"
full=$(c_lib_store); own=$t/store; cp -r "$full" "$own"
c_lib_store() { echo "$own"; }
c_lib_places() { [ ! -f "$t/place$1" ] || echo "$t/place$1"; }
c_lib_pack() { return 1; }
hole=/usr/include/linux/random.h; h=$(awk -v i=$hole '$2 == i {print $1}' "$pins"); rm -f "$own/$h"

c_lib_held "$t/all.pins" > "$t/hole.held"; ! all_here "$t/hole.held" && ok "control: a header out of the store is not here" || bad "control: all here without $hole"
[ "$(c_lib_holes "$t/c.pins" "$pins")" = "nowhere-$h	$hole" ] && ok "the holes, for the runtime's key: that one" || bad "holes: $(c_lib_holes "$t/c.pins" "$pins")"
key() { ( set +u; cpr_live() { return 1; }; cpr_gcc() { return 1; }; cpr_clang_line() { :; }; rt_route() { echo auto; }; rt_ours_glob() { :; }
  eval "$(sed -n '/^runtime_key() {/,/^}/p' "$root/bin/cppi")"; runtime_key ) 2> "$t/key.err"; }
key > "$t/key.hole"; cp "$full/$h" "$own/$h"; key > "$t/key.whole"; rm -f "$own/$h"
[ "$(diff "$t/key.hole" "$t/key.whole" | sed 1d)" = "< nowhere-$h	$hole" ] \
  && /bin/grep -q '^route  auto' "$t/key.whole" && ok "the runtime's key names the hole, and nothing of it once the header is here" || bad "the runtime's key: $(diff "$t/key.hole" "$t/key.whole" | head -3)"
# (and one of C's list alone, so that C's list cannot be left out of the key's lines unseen)
ph0=$(awk '$2 == "/usr/include/pcre2.h" {print $1}' "$t/c.pins"); mv "$own/$ph0" "$t/pcre2.keep"; key > "$t/key.chole"; mv "$t/pcre2.keep" "$own/$ph0"
[ "$(diff "$t/key.chole" "$t/key.hole" | sed 1d)" = "< nowhere-$ph0	/usr/include/pcre2.h" ] && ok "the runtime's key names a hole of C's list" || bad "C's list in the key: $(diff "$t/key.chole" "$t/key.hole" | head -3)"

# a list cut short is no list: a write that fails, the last pin of a file with no newline at its end; and a copy is held to its pin
! c_lib_held "$pins" > /dev/full 2> "$t/full.err" && ok "a list that cannot be written fails" || bad "a list on a full disk: 0"
printf '%s' "$(cat "$pins")" > "$t/cut.pins"; c_lib_held "$pins" > "$t/whole.held"; c_lib_held "$t/cut.pins" > "$t/cut.held"
cmp -s "$t/whole.held" "$t/cut.held" && ok "the last pin of a file with no newline is held" || bad "no newline: $(wc -l < "$t/cut.held") of $(wc -l < "$t/whole.held")"
gh=$(awk '$2 ~ /gmp.h$/ {print $1}' "$t/c.pins"); cp "$own/$gh" "$t/gmp.keep"; c_lib_held "$t/c.pins" > "$t/c.held"; echo x >> "$own/$gh"
! c_lib_place "$t/c.held" "$t/placed" 2> "$t/placed.err" && /bin/grep -q 'gmp.h.s copy from the store is not at its pin' "$t/placed.err" \
  && ok "a store file altered after the list was made is not placed" || bad "placed an altered file: $(cat "$t/placed.err")"
cp "$t/gmp.keep" "$own/$gh"

# a tree in cpp_target_tree's place: a C library of one header, no libstdc++
tree=$t/tree; mkdir -p "$tree/usr/include" "$t/cs/usr/include"; echo 'int musl_here;' > "$t/cs/usr/include/here.h"
echo "$t/cs" > "$tree/c-sysroot"; : > "$tree/tree.sha256"
cpp_target_tree() { echo "$tree"; }
# one cached before this change: named by the list alone, marked done, the header left out
old=$tree-full-$(sha256sum < "$pins" | cut -c1-8); mkdir -p "$old/usr/include"; : > "$old.ok"

a=$(cpp_full_sysroot 2> "$t/a.err"); st=$?
[ $st = 0 ] && [ "$a" != "$old" ] && ok "a sysroot cached with a hole under the list's name is not taken" || bad "exit $st, ${a#"$t"/}"
/bin/grep -q "$hole (sha256 $h) is nowhere" "$t/a.err" && ok "the header that is nowhere is named" || bad "not named: $(cat "$t/a.err")"
printf '#include <linux/random.h>\nint reached_decl;\n' > "$t/reach.cpp"; printf '#include <here.h>\n#include <linux/types.h>\nint kept_decl;\n' > "$t/away.cpp"
pp() { ARBACE_C_SYSROOT=$1 "$root/bin/repr-cpp" pp "$2" > "$t/pp.out" 2>&1; }
refused_for() { /bin/grep -q "pinned header $1 (sha256 $2) is nowhere" "$t/pp.out"; }
read_whole() { /bin/grep -q "identifier	$1	" "$t/pp.out" && ! /bin/grep -q 'pinned header\|^#error' "$t/pp.out"; }
pp "$a" "$t/reach.cpp"; refused_for "$hole" "$h" && ok "C++: the program that reaches it is refused by its name" || bad "reached: $(tail -3 "$t/pp.out")"
/bin/grep -q 'identifier	reached_decl	' "$t/pp.out" && ! read_whole reached_decl && ok "control: a program with the hole's #error is not read, whatever else it says" || bad "control: read_whole on the refused program"
pp "$a" "$t/away.cpp"; read_whole kept_decl && ok "C++: a program that does not is read" || bad "away: $(tail -3 "$t/pp.out")"

# the header found, first in a place whose bytes are not the pin's
mkdir -p "$t/place/usr/include/linux"; { cat "$full/$h"; echo; } > "$t/place$hole"
b=$(cpp_full_sysroot 2> "$t/b.err"); [ "$b" = "$a" ] && [ ! -f "$own/$h" ] && ok "control: a place with other bytes is not taken" || bad "other bytes taken: ${b#"$t"/}"
cp "$full/$h" "$t/place$hole"
b=$(cpp_full_sysroot 2> "$t/b.err"); [ "$b" != "$a" ] && [ ! -s "$t/b.err" ] && cmp -s "$b$hole" "$full/$h" \
  && ok "the header found: a sysroot of another name, whole" || bad "found: ${b#"$t"/} $(cat "$t/b.err")"
(cd "$b" && /bin/grep -v '^#' "$pins" | sed 's#  /#  #' | sha256sum -c --quiet) > "$t/sum.log" 2>&1 && ok "each of its headers at its pin" || bad "$(head -3 "$t/sum.log")"
pp "$b" "$t/reach.cpp"; read_whole reached_decl && ok "C++: the refused program is read now" || bad "read: $(tail -3 "$t/pp.out")"

# an altered store file: taken again from its place, and with no place not used
echo x >> "$own/$h"; rm -rf "$b" "$b.ok"
c=$(cpp_full_sysroot 2> "$t/c.err"); [ "$c" = "$b" ] && cmp -s "$c$hole" "$full/$h" && ok "an altered store file is taken again" || bad "altered: ${c#"$t"/}"
echo x >> "$own/$h"; rm -rf "$t/place" "$b" "$b.ok"
c=$(cpp_full_sysroot 2> "$t/c.err"); [ "$c" = "$a" ] && ok "an altered store file with no place is not used" || bad "altered, no place: ${c#"$t"/}"

# C's own sysroot, pcre2.h nowhere (the rest of it as ever: musl's tree, c/include)
p=/usr/include/pcre2.h; ph=$(awk -v i=$p '$2 == i {print $1}' "$t/c.pins"); rm -f "$own/$ph"
# (first with one copy of musl's stdio.h failing, then one cut short, as on a full disk: no sysroot, and none marked done)
marks() { find "$root/.tmp/c-target" -maxdepth 1 -name '*.ok' | LC_ALL=C sort; }
marks > "$t/marks"
for cut in fails short; do
  ( cp() { case "$*" in *include/stdio.h\ *) [ $cut = short ] || return 1; head -c 100 "$1" > "$2"; return 0 ;; esac; command cp "$@"; }
    c_arbace_sysroot ) > "$t/cut.out" 2>&1; st=$?
  [ $st != 0 ] && marks | cmp -s - "$t/marks" && ok "C: a copy of stdio.h that $cut: no sysroot, none marked done" || bad "C: stdio.h $cut: exit $st, $(tail -1 "$t/cut.out")"
done
(c_arbace_sysroot && echo "$ARBACE_C_SYSROOT") > "$t/cc.out" 2> "$t/cc.err"; cc=$(tail -1 "$t/cc.out")
printf '#define PCRE2_CODE_UNIT_WIDTH 8\n#include <pcre2.h>\nint reached_decl;\n' > "$t/reach.c"; printf '#include <stdio.h>\n#include <gmp.h>\nint kept_decl;\n' > "$t/away.c"
cpre() { ARBACE_C_SYSROOT=$1 ARBACE_C_TARGET=arbace "$root/bin/repr-c" pp "$2" > "$t/pp.out" 2>&1; }
cpre "$cc" "$t/reach.c"; refused_for "$p" "$ph" && ok "C: the program that reaches pcre2.h is refused by its name" || bad "C reached: $(tail -3 "$t/pp.out")"
cpre "$cc" "$t/away.c"; read_whole kept_decl && ok "C: a program that does not is read" || bad "C away: $(tail -3 "$t/pp.out")"
{ echo "#error	$p:1:2: planted"; cat "$t/pp.out"; } > "$t/planted"; cp "$t/planted" "$t/pp.out"
! read_whole kept_decl && ok "control: an #error in the first line of $(wc -c < "$t/planted") bytes is seen" || bad "control: the planted #error overlooked"
case $cc in "$root"/.tmp/c-target/*) rm -rf "$cc" "$cc.ok" ;; esac
cp "$full/$ph" "$own/$ph"; (c_arbace_sysroot && echo "$ARBACE_C_SYSROOT") > "$t/cc.out" 2>> "$t/cc.err"; c2=$(tail -1 "$t/cc.out")
[ "$c2" != "$cc" ] && cmp -s "$c2$p" "$full/$ph" && ok "C: with pcre2.h a sysroot of another name, whole" || bad "C whole: $c2"

# the route auto (bin/lib/cppi/route.bash's programs, bin/cppi's runtime units, C++ and C): a refusal for the hole fails by its name, an
# ordinary one (the control) takes clang's IR. The generator and clang in their places write what they would.
said="codegen: the preprocessor: $hole:1:2: \"arbace: the pinned header $hole (sha256 $h) is nowhere on this host: bin/oracle-records fetch library-headers\""
gen() { # the generator's part: LIST's D/gen.refused, for the hole when the source is named hole.*
  local x a d f; while IFS=$'\t' read -r x a d f; do mkdir -p "$d"
    case $x in *hole*) printf 'pp\t%s\n' "$said" ;; *) printf 'call\tcodegen: a gap of ours\n' ;; esac > "$d/gen.refused"; done < "$1"; }
# ($a, which is on disk: $b was removed above, and a sysroot that is not there has cpp_sysroot source sysroot.bash anew and build the
# cpp target tree in a checkout that keeps none, with the generator's stub for its tool)
( export ARBACE_C_SYSROOT=$a work=$t/route CPPI_GEN_JOBS=1 CPPI_ROUTE=auto; mkdir -p "$work/files"
  arbace_tool() { gen "${@: -1}"; }
  ir1() { rm -rf "$work/files/$1"; mkdir -p "$work/files/$1"; echo "clang's" > "$work/files/$1/x.ll"; echo 0 > "$work/files/$1/ir.status"; }; export -f ir1
  . "$root/bin/lib/cppi/lists.bash"; . "$root/bin/lib/cppi/route.bash"
  printf 'hole\tc++23\t\t/s/hole.cpp\ngap\tc++23\t\t/s/gap.cpp\n' > "$work/todo"; cppi_ir_route "$work/todo" 1 ) > "$t/route.log" 2>&1
f=$t/route/files; [ "$(cat "$f/hole/ir.status" "$f/hole/route")" = "98
ours" ] && [ ! -f "$f/hole/x.ll" ] && c_lib_refused "$f/hole/ir.log" && ok "auto: a program refused for the hole fails by its name" || bad "auto, the hole: $(cat "$f/hole/route") $(tail -2 "$t/route.log")"
[ "$(cat "$f/gap/ir.status" "$f/gap/route")" = "0
clang" ] && ok "control: auto: a gap of ours takes clang's IR" || bad "auto, a gap: $(cat "$f/gap/route")"
( set +u; export ARBACE_C_SYSROOT=$a rt=$t/rt gcc_root=$t/gcc
  mkdir -p "$rt" "$gcc_root/libstdc++-v3/libsupc++" "$gcc_root/libstdc++-v3/src/c++20" "$gcc_root/libiberty" "$gcc_root/include"
  : > "$gcc_root/libstdc++-v3/libsupc++/new_op.cc"; : > "$gcc_root/libstdc++-v3/src/c++20/tzdata.zi"; : > "$gcc_root/libiberty/cp-demangle.c"; : > "$rt/shims.txt"
  eval "$(sed -n '/^runtime_ours() {/,/^}/p; /^runtime_ours_c() {/,/^}/p' "$root/bin/cppi")"
  rt_route() { echo auto; }; rt_ours_glob() { echo all; }; rt_ours_match() { return 0; }; cppi_ci() { "$@"; }
  arbace_tool() { case "$*" in
      *gen-batch*) gen "${@: -1}" ;;
      *c-unit*) local d; while read -r d; do case $d in *hole*) echo "read-error: $said" ;; *) echo "check-error: a gap of ours" ;; esac > "$d/rt.status"; done < "${@: -1}" ;; esac; }
  for u in hole gap; do printf '%s.cc\t%s.cc\tc++17\t\n' $u $u; printf '%s-c\tlibiberty/%s.c\tc\t\n' $u $u; : > "$gcc_root/libiberty/$u.c"
    for d in "$rt/units/$u.cc" "$rt/units/$u-c"; do mkdir -p "$d"; echo "clang's" > "$d/x.ll"; echo 0 > "$d/ir.status"; done; done > "$rt/units.tsv"
  runtime_ours ) > "$t/rt.log" 2>&1
for u in .cc -c; do d=$t/rt/units
  [ "$(cat "$d/hole$u/ir.status")" = 98 ] && [ ! -f "$d/hole$u/x.ll" ] && c_lib_refused "$d/hole$u/ir.log" && ok "auto: a runtime's unit (hole$u) refused for the hole fails by its name" || bad "the runtime, hole$u: $(cat "$d/hole$u/route") $(tail -2 "$t/rt.log")"
  [ "$(cat "$d/gap$u/route")" = clang ] && [ -f "$d/gap$u/x.ll" ] && ok "control: auto: a runtime's unit of ours refused otherwise (gap$u) keeps the pack's IR" || bad "the runtime, gap$u: $(tail -2 "$t/rt.log")"
done
finish
