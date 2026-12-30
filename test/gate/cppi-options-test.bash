#!/bin/bash
# c-options-cpp-1223 (main's rulings, built as recommended, not ruled by the user): the C++ run corpora's options, on planted trees.
#  - bin/lib/cppi/lists.bash's run lists read every dg-options and dg-additional-options directive in the file's order, quoted,
#    braced or one bare word; dg-options replaces, dg-additional-options appends (DejaGnu); a directive with a target selector
#    counts when the selector holds on the reference host (test/cpp/dg-targets.edn, test/c/dg-targets.edn, the host's triple); one
#    whose selector names what neither table decides fails the list by name when it would change the program's STD or ARGS
#    (rulings 1 and 2); -ansi is c++98 in the STD column, the last -std= or -ansi wins
#  - cppi_opts: -fpermissive, an -fabi-version= or -fabi-compat-version= other than g++ 15.2's default, and an -O level of a
#    program that names __OPTIMIZE__ or __NO_INLINE__ reach ARGS, to be refused by name (rulings 4 and 5)
#  - bin/lib/cppi/route.bash's cppi_run_refusal: the options the run route refuses by name, whatever CPPI_ROUTE (rulings 4-6)
#    -ffreestanding and -fno-builtin kept and refused by name (c-options-1224, main's ruling 3)
#  - arbace.cpp.check/run-judge: a refused program's row `option-refused OPTION: WHY`, in test/cpp/divergences.edn's classes
#    permissive (-fpermissive) and option-refused (the rest)
#  - the reader's CP1-CP3: selectors as target-supports-dg.exp reads them (c++NN at the flags so far, two or three elements an
#    expression, one braced word that word (CP1R), any other list target triples), --std= as -std=; a comment or a literal naming __OPTIMIZE__, __NO_INLINE__ or
#    threads is not the program's (bin/lib/cppi/code.awk); -faligned-new=N kept, every spelling matched whole
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "cppi-options-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/cppi-options-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
root=$here; . "$here/bin/lib/tools.bash"; . "$here/bin/lib/cppi/lists.bash"; . "$here/bin/lib/core/ask.bash"

# ---- the run lists on a planted g++.dg and libstdc++ testsuite
g=$t/gxx; mkdir -p "$g"
c() { local f=$1; shift; { echo '// { dg-do run }'; printf '%s\n' "$@"; echo 'int main () { return 0; }'; } > "$g/$f"; }
c addl.C '// { dg-options "-DA=1" }' '// { dg-additional-options "-DB=2" }'
c bare.C '// { dg-options -fno-rtti }'
c selected.C '// { dg-options "-DX" { target *-*-mingw* } }' '// { dg-options "-DY" }'
c replaced.C '// { dg-options "-DA" }' '// { dg-options "-DB" }'
c ansi.C '// { dg-options "-ansi -pedantic-errors" }'
c stdlater.C '// { dg-options "-std=c++14" }' '// { dg-additional-options "-std=c++20" }'
c ansilater.C '// { dg-options "-std=gnu++20" }' '// { dg-additional-options "-ansi" }'
c simulator.C '// { dg-options "-DS=1" { target simulator } }'
c ilp32.C '// { dg-additional-options "-DI" { target { { i?86-*-* x86_64-*-* } && ilp32 } } }'
c x86.C '/* { dg-additional-options "-DX86" { target { x86_64-*-* } } } */'
c notia32.C '// { dg-additional-options {-DN -DM} { target { ! ia32 } } }'
c cxx20.C '// { dg-additional-options "-DC20" { target c++20 } }'
{ echo '// { dg-do run { target c++20 } }'; echo '// { dg-additional-options "-DC20" { target c++20 } }'; echo 'int main () {}'; } > "$g/cxx20run.C"
c harmless.C '// { dg-additional-options "-w" { target nosuch_name } }'
c permissive.C '// { dg-options "-fpermissive -w" }'
c abi0.C '// { dg-options "-fabi-version=0 -w" }'
c abi8.C '// { dg-options "-fabi-version=8 -fabi-compat-version=8 -Wabi=0" }'
c compat13.C '// { dg-options "-fabi-compat-version=13" }'
c opt.C '// { dg-options "-O2 -fno-inline" }' '#if ! __NO_INLINE__' '#endif'
c optplain.C '// { dg-options "-O2" }'
c opt0.C '// { dg-options "-O2 -O0" }' '#if __OPTIMIZE__' '#endif'
# main's second rulings: the four drops (-funsigned-bitfields, -f(no-)range-for-ext-temps, -fstrong-eval-order, -fsanitize=)
c ubf.C '// { dg-options "-funsigned-bitfields" }'
c sbf.C '// { dg-options "-fsigned-bitfields -fno-unsigned-bitfields" }'
{ echo '// { dg-do run { target c++23 } }'; echo '// { dg-additional-options "-frange-for-ext-temps" }'; echo 'int main () {}'; } > "$g/rfe23.C"
c rfe17.C '// { dg-additional-options "-frange-for-ext-temps" }'
{ echo '// { dg-do run { target c++23 } }'; echo '// { dg-additional-options "-fno-range-for-ext-temps" }'; echo 'int main () {}'; } > "$g/nrfe23.C"
c nrfe17.C '// { dg-additional-options "-frange-for-ext-temps -fno-range-for-ext-temps" }'
c seo17.C '// { dg-options "-fstrong-eval-order" }'
c seo14.C '// { dg-options "-std=c++14 -fstrong-eval-order" }'
c seoall14.C '// { dg-options "-std=c++14 -fstrong-eval-order=all" }'
c nseo.C '// { dg-options "-fno-strong-eval-order" }'
c seosome14.C '// { dg-options "-std=c++14 -fstrong-eval-order=some" }'
c seosome17.C '// { dg-options "-fstrong-eval-order=some" }'
c seolast.C '// { dg-options "-fstrong-eval-order=none -fstrong-eval-order" }'
c san.C '// { dg-options "-fsanitize=undefined -fno-sanitize-recover=undefined -w" }'
# main's third rulings: C's :instr row's other options, the same class; -Wabi=N taken
c prof.C '// { dg-options "-fprofile-arcs -ftest-coverage" }'
c pgen.C '// { dg-options "-fprofile-generate" }'
c cov.C '// { dg-additional-options "--coverage -fcondition-coverage" }'
c wabi.C '// { dg-options "-Wabi=11 -fabi-version=0" }'
# the reader's CP1: selectors as target-supports-dg.exp reads them; c++NN at the flags so far; --std= read as -std=
c c98only.C '// { dg-options "-std=c++98" }' '// { dg-additional-options "-DONLY" { target c++98_only } }'
c c14then17.C '// { dg-options "-std=c++14" }' '// { dg-additional-options "-DS" { target c++17 } }'
c c17down.C '// { dg-options "-std=c++11" }' '// { dg-additional-options "-DD" { target { c++17_down } } }' '// { dg-additional-options "-DE" { target { ! c++14 } } }'
c twonames.C '// { dg-options "-DTWO" { target c++11 lp64 } }'
c bracedtwo.C '// { dg-options "-DBT" { target { c++11 lp64 } } }'
c bracedone.C '// { dg-options "-DBO" { target { c++11 } } }'
# the reader's CP1R: one braced word is selector_list's, which hands one word back to dg-process-target-1, a keyword
c onebr.C '// { dg-options "-std=c++17" }' '// { dg-additional-options "-DONEBR" { target { c++11 } } }'
c onebrlp.C '// { dg-options "-DLP" { target { lp64 } } }'
c onebronly.C '// { dg-options "-std=c++11" }' '// { dg-additional-options "-DOO" { target { c++11_only } } }'
c notbr.C '// { dg-options "-std=c++11" }' '// { dg-additional-options "-DNB" { target { ! { c++14 } } } }'
c andnot.C '// { dg-options "-DAN" { target { c++17 && { ! c++20 } } } }'
c andnot2.C '// { dg-options "-DAN2" { target { c++17 && ! c++20 } } }'
c chain.C '// { dg-options "-DCH" { target { c++11 && lp64 && c++14 } } }'
c oror.C '// { dg-options "-DOR" { target { ia32 || { lp64 && c++11 } } } }'
c trilist.C '// { dg-options "-DTL" { target { *-*-mingw* *-*-linux* } } }'
c tri2.C '// { dg-options "-DT2" { target *-*-darwin* x86_64-*-* } }'
c dashstd.C '// { dg-options "--std=c++20" }'
c dashsel.C '// { dg-options "--std=c++20" }' '// { dg-additional-options "-DX" { target c++20 } }'
# the reader's CP2: a comment or a string naming __OPTIMIZE__ or __NO_INLINE__ is not the program's
c optcomment.C '// { dg-options "-O2" }' '// this test once failed only without __OPTIMIZE__'
c optstring.C '// { dg-options "-O1" }' 'const char *s = "__NO_INLINE__";'
c optblock.C '// { dg-options "-Os" }' '/* #if __OPTIMIZE__' '   #endif */' "int n = 1'000;"
c optcode.C '// { dg-options "-O2" }' 'const char *s = "x"; int f () { return __OPTIMIZE__; }'
# the reader's CP3: one full match on both sides; -faligned-new=N kept
c alnew.C '// { dg-additional-options -faligned-new=2 }'
# options-silent-1224: the options that change the meaning and were dropped in silence; the last -O decides -Ofast; the defaults left out
c mpack.C '// { dg-options "-O2 -fpack-struct -fshort-enums" }'
c mfast.C '// { dg-options "-O2 -ffast-math" }'
c mofast.C '// { dg-options "-O2 -Ofast" }'
c mofastlost.C '// { dg-options "-Ofast -O2" }'
c mfep.C '// { dg-options "-fexcess-precision=fast" }'
c mfepstd.C '// { dg-options "-fexcess-precision=standard" }'
c mfepiso.C '// { dg-options "-std=c++20 -fexcess-precision=fast" }'
c minc.C '// { dg-options "-include string -DX" }'
c mcon17.C '// { dg-options "-fconcepts" }'
c mcon20.C '// { dg-options "-std=c++20 -fconcepts" }'
c mnce.C '// { dg-options "-fnon-call-exceptions -fnothrow-opt -fcheck-new" }'
c mchar.C '// { dg-options "-funsigned-char -ftrapv -fsigned-char" }'
want() { # NAME STD ARGS
  local got; got=$(awk -F'\t' -v i="gxx-dg-run/$1" '$1 == i { print $2 "|" $3 }' "$t/gxx.tsv")
  [ "$got" = "$2|$3" ] && ok "run list: $1: $2 [$3]" || no "run list: $1: [$got], want [$2|$3]"
}
cppi_gxxdg=$g
if ( run_list_gxxdg ) > "$t/gxx.tsv" 2> "$t/gxx.err"; then
  want addl.C gnu++17 "-DA=1 -DB=2 "
  want bare.C gnu++17 "-fno-rtti "
  want selected.C gnu++17 "-DY "
  want replaced.C gnu++17 "-DB "
  want ansi.C c++98 ""
  want stdlater.C c++20 ""
  want ansilater.C c++98 ""
  want simulator.C gnu++17 ""
  want ilp32.C gnu++17 ""
  want x86.C gnu++17 "-DX86 "
  want notia32.C gnu++17 "-DN -DM "
  want cxx20.C gnu++17 ""
  want cxx20run.C gnu++20 "-DC20 "
  want harmless.C gnu++17 ""
  want permissive.C gnu++17 "-fpermissive "
  want abi0.C gnu++17 ""
  want abi8.C gnu++17 "-fabi-version=8 -fabi-compat-version=8 "
  want compat13.C gnu++17 ""
  want opt.C gnu++17 "-O2 "
  want optplain.C gnu++17 ""
  want opt0.C gnu++17 ""
  want ubf.C gnu++17 "-funsigned-bitfields "
  want sbf.C gnu++17 ""
  want rfe23.C gnu++23 ""
  want rfe17.C gnu++17 "-frange-for-ext-temps "
  want nrfe23.C gnu++23 "-fno-range-for-ext-temps "
  want nrfe17.C gnu++17 ""
  want seo17.C gnu++17 ""
  want seo14.C c++14 "-fstrong-eval-order "
  want seoall14.C c++14 "-fstrong-eval-order=all "
  want nseo.C gnu++17 "-fno-strong-eval-order "
  want seosome14.C c++14 ""
  want seosome17.C gnu++17 "-fstrong-eval-order=some "
  want seolast.C gnu++17 ""
  want san.C gnu++17 "-fsanitize=undefined -fno-sanitize-recover=undefined "
  want prof.C gnu++17 "-fprofile-arcs -ftest-coverage "
  want pgen.C gnu++17 "-fprofile-generate "
  want cov.C gnu++17 "--coverage -fcondition-coverage "
  want wabi.C gnu++17 ""
  want c98only.C c++98 "-DONLY "
  want c14then17.C c++14 ""
  want c17down.C c++11 "-DD -DE "
  want twonames.C gnu++17 ""
  want bracedtwo.C gnu++17 ""
  want bracedone.C gnu++17 "-DBO "
  want onebr.C c++17 "-DONEBR "
  want onebrlp.C gnu++17 "-DLP "
  want onebronly.C c++11 "-DOO "
  want notbr.C c++11 "-DNB "
  want andnot.C gnu++17 "-DAN "
  want andnot2.C gnu++17 ""
  want chain.C gnu++17 ""
  want oror.C gnu++17 "-DOR "
  want trilist.C gnu++17 "-DTL "
  want tri2.C gnu++17 "-DT2 "
  want dashstd.C c++20 ""
  want dashsel.C c++20 ""
  want optcomment.C gnu++17 ""
  want optstring.C gnu++17 ""
  want optblock.C gnu++17 ""
  want optcode.C gnu++17 "-O2 "
  want alnew.C gnu++17 "-faligned-new=2 "
  want mpack.C gnu++17 "-fpack-struct -fshort-enums "
  want mfast.C gnu++17 "-ffast-math "
  want mofast.C gnu++17 "-Ofast "
  want mofastlost.C gnu++17 ""
  want mfep.C gnu++17 ""
  want mfepstd.C gnu++17 "-fexcess-precision=standard "
  want mfepiso.C c++20 "-fexcess-precision=fast "
  want minc.C gnu++17 "-include string -DX "
  want mcon17.C gnu++17 "-fconcepts "
  want mcon20.C c++20 ""
  want mnce.C gnu++17 "-fnon-call-exceptions -fnothrow-opt -fcheck-new "
  want mchar.C gnu++17 "-funsigned-char -ftrapv "
else
  no "run list: the planted tree failed: $(cat "$t/gxx.err")"
fi
# a directive whose selector neither table decides fails the list by name when it changes the options
c undecided.C '// { dg-additional-options "-DU" { target nosuch_name } }'
( run_list_gxxdg ) > "$t/gxx.tsv" 2> "$t/gxx.err" && no "run list: an undecided selector that changes ARGS passed" \
  || { grep -q 'undecided.C.*nosuch_name' "$t/gxx.err" && ok "run list: an undecided selector that changes ARGS fails, named" \
         || no "run list: undecided: $(cat "$t/gxx.err")"; }
rm -f "$g/undecided.C"
# libstdc++'s: the util directory first, then the options
s=$t/ts; mkdir -p "$s/20_util/x" "$s/util"
printf '// { dg-do run }\n// { dg-additional-options "-DL=1" }\nint main () {}\n' > "$s/20_util/x/a.cc"
printf '// { dg-options "-std=gnu++20" }\n// { dg-do run }\n// { dg-additional-options "-fno-rtti" { target *-*-linux* } }\nint main () {}\n' > "$s/20_util/x/b.cc"
cppi_ts=$s
if ( run_list_libstdcxx ) > "$t/ts.tsv" 2> "$t/ts.err"; then
  [ "$(awk -F'\t' '$1 == "libstdcxx/20_util/x/a.cc" { print $2 "|" $3 }' "$t/ts.tsv")" = "gnu++17|-I$s/util -DL=1 " ] \
    && ok "run list: libstdc++'s dg-additional-options" || no "run list: libstdc++'s a.cc: $(cat "$t/ts.tsv")"
  [ "$(awk -F'\t' '$1 == "libstdcxx/20_util/x/b.cc" { print $2 "|" $3 }' "$t/ts.tsv")" = "gnu++20|-I$s/util -fno-rtti " ] \
    && ok "run list: libstdc++'s selected directive" || no "run list: libstdc++'s b.cc: $(cat "$t/ts.tsv")"
else
  no "run list: the planted testsuite failed: $(cat "$t/ts.err")"
fi

# ---- the run route's refusals by name
. "$here/bin/lib/cppi/route.bash"
printf 'int main () { return 0; }\n' > "$t/plain.C"
printf '#include <thread>\nint main () { std::thread t ([] {}); t.join (); }\n' > "$t/threads.C"
refusal() { # ARGS PATH WANT (a regex over the refusal, or empty: none)
  local got; got=$(cppi_run_refusal "$1" "$2" 2>&1)
  if [ -z "$3" ]; then [ -z "$got" ] && ok "refusal: [$1] none" || no "refusal: [$1]: [$got], want none"
  else grep -q -E "$3" <<< "$got" && ok "refusal: [$1] $3" || no "refusal: [$1]: [$got], want $3"; fi
}
refusal "-fpermissive " "$t/plain.C" '^-fpermissive: '
refusal "-fabi-version=8 -fabi-compat-version=8 " "$t/plain.C" '^-fabi-version=8: '
refusal "-fabi-compat-version=0 " "$t/plain.C" '^-fabi-compat-version=0: '
refusal "-fnew-ttp-matching " "$t/plain.C" '^-fnew-ttp-matching: '
refusal "-fno-new-ttp-matching " "$t/plain.C" '^-fno-new-ttp-matching: '
refusal "-I/x -fno-implicit-templates " "$t/plain.C" '^-fno-implicit-templates: '
refusal "-O2 " "$t/plain.C" '^-O2: '
refusal "-fno-threadsafe-statics " "$t/threads.C" '^-fno-threadsafe-statics: '
refusal "-fno-threadsafe-statics " "$t/plain.C" ''
refusal "-DX=1 -fno-exceptions -fstrict-enums -fno-rtti -faligned-new " "$t/plain.C" ''
refusal "-funsigned-bitfields " "$t/plain.C" '^-funsigned-bitfields: '
refusal "-frange-for-ext-temps " "$t/plain.C" '^-frange-for-ext-temps: '
refusal "-fno-range-for-ext-temps " "$t/plain.C" '^-fno-range-for-ext-temps: '
refusal "-fstrong-eval-order=some " "$t/plain.C" '^-fstrong-eval-order=some: '
refusal "-fno-strong-eval-order " "$t/plain.C" '^-fno-strong-eval-order: '
refusal "-DX -fsanitize=undefined " "$t/plain.C" '^-fsanitize=undefined: '
refusal "-fno-sanitize-recover=undefined " "$t/plain.C" '^-fno-sanitize-recover=undefined: '
refusal "-fprofile-arcs -ftest-coverage " "$t/plain.C" '^-fprofile-arcs: '
refusal "-ftest-coverage " "$t/plain.C" '^-ftest-coverage: '
refusal "-fprofile-generate=dir " "$t/plain.C" '^-fprofile-generate=dir: '
refusal "--coverage " "$t/plain.C" '^--coverage: '
for o in -fpack-struct -fshort-enums -ffast-math -Ofast -fexcess-precision=standard "-include string" -fconcepts -fnon-call-exceptions \
  -funsigned-char -fcontracts -fopenmp -ftrivial-auto-var-init=zero -fexec-charset=ISO-8859-2; do refusal "-DX $o " "$t/plain.C" "^${o%% *}: "; done
# ftrapv-1224: -ftrapv taken, not refused (our route's generator checks the program's signed arithmetic): cppi_opts keeps it, no refusal
tv=$(echo '-DX -ftrapv' | cppi_opts "$t/plain.C" gnu++17); tr=$(cppi_run_refusal "-DX -ftrapv " "$t/plain.C" 2>&1)
[ "$tv" = "-DX -ftrapv " ] && [ -z "$tr" ] && ok "-ftrapv taken: [$tv], no refusal" || no "-ftrapv taken: cppi_opts [$tv], want [-DX -ftrapv ]; refusal [$tr], want none"
refusal "-DX=-ftrapv " "$t/plain.C" ''
# c-options-1224 (main's ruling 3): -ffreestanding and -fno-builtin kept in ARGS and refused by name, where the lists dropped them;
# -fno-builtin-abs still left out (g++ 15.2 calls a program's own abs with or without it)
refusal "-ffreestanding " "$t/plain.C" '^-ffreestanding: a freestanding program'
refusal "-fno-builtin " "$t/plain.C" "^-fno-builtin: gcc's builtins off"
a=$(printf '%s' '-ffreestanding -fhosted -fno-builtin -fbuiltin -fno-builtin-abs' | cppi_opts); b=$(printf '%s' '-fbuiltin -fno-builtin -fno-builtin -fbuiltin -fno-builtin' | cppi_opts)
# a1385's reading: gcc's one flag_no_builtin, the last given wins: -fno-builtin dropped when a later -fbuiltin undoes it
[ "$a" = "-ffreestanding " ] && ok "cppi_opts: -ffreestanding kept, -fno-builtin undone by a later -fbuiltin, -fno-builtin-abs left out" \
  || no "cppi_opts: -ffreestanding -fhosted -fno-builtin -fbuiltin -fno-builtin-abs gave [$a], want [-ffreestanding ]"
[ "$b" = "-fno-builtin " ] && ok "cppi_opts: the last -fno-builtin kept, the two a later -fbuiltin undoes dropped" \
  || no "cppi_opts: -fbuiltin -fno-builtin -fno-builtin -fbuiltin -fno-builtin gave [$b], want [-fno-builtin ]"
printf '// pthread and std::thread named in a comment alone\nconst char *s = "<thread>";\nint main () {}\n' > "$t/tsthr.C"
refusal "-fno-threadsafe-statics " "$t/tsthr.C" ''
printf '#include "pthread.h"\nint main () {}\n' > "$t/tsinc.C"
refusal "-fno-threadsafe-statics " "$t/tsinc.C" '^-fno-threadsafe-statics: '

# ---- run-judge: a refused program's row and its class
mkdir -p "$t/j/gxx-dg-run" "$t/j/files/gxx-dg-run/eh/spec5.C" "$t/j/files/gxx-dg-run/abi/m.C"
printf 'gxx-dg-run/eh/spec5.C\tgnu++17\t-fpermissive \tx\ngxx-dg-run/abi/m.C\tgnu++17\t-fabi-version=8 \tx\n' > "$t/j/gxx-dg-run/list.tsv"
printf 'gxx-dg-run/eh/spec5.C\tir-missing\t\t\t\ngxx-dg-run/abi/m.C\tir-missing\t\t\t\n' > "$t/j/gxx-dg-run/nodes.tsv"; : > "$t/j/gxx-dg-run/run.tsv"
for i in eh/spec5.C abi/m.C; do echo 98 > "$t/j/files/gxx-dg-run/$i/ir.status"; echo refused > "$t/j/files/gxx-dg-run/$i/route"; done
cppi_run_refusal "-fpermissive " "$t/plain.C" > "$t/j/files/gxx-dg-run/eh/spec5.C/ir.log"
cppi_run_refusal "-fabi-version=8 " "$t/plain.C" > "$t/j/files/gxx-dg-run/abi/m.C/ir.log"
{ echo '{:id "gxx-dg-run/eh/spec5.C" :status 0 :stdout "00"}'; echo '{:id "gxx-dg-run/abi/m.C" :status 0 :stdout "00"}'; } > "$t/ref.edn"
(cd "$here" && CI_SUBSET=1 CPPI_RUN_REF=$t/ref.edn arbace_tool -m arbace.cpp.check run-judge "$t/j" eval gxx-dg-run) > "$t/j.out" 2>&1
r() { grep -F "[\"gxx-dg-run/$1\"" "$t/j/results-eval.edn"; }
out_has ':option-refused "-fpermissive: .*" :permissive\]' -- r eh/spec5.C && ok "run-judge: -fpermissive's row, class permissive" \
  || no "run-judge: spec5.C: $(r eh/spec5.C; tail -3 "$t/j.out")"
out_has ':option-refused "-fabi-version=8: .*" :option-refused\]' -- r abi/m.C && ok "run-judge: -fabi-version=8's row, class option-refused" \
  || no "run-judge: m.C: $(r abi/m.C; tail -3 "$t/j.out")"

echo "cppi-options-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
