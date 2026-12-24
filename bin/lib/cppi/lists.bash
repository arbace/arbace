# The run corpora of bin/cppi's run checks (doc/cpp/CPP-SURVEY.md, "As built: CX8 (write-ahead)"), sourced by bin/cppi and
# bin/lib/cppi/{record-ref,check,check-aot}: run_list CORPUS prints the corpus's programs, one a line, tab-separated:
#   ID STD ARGS PATH
# ID is CORPUS/NAME (NAME the path under the corpus's root), STD the -std the program is compiled at by g++ (the reference)
# and by clang++ (the oracle) alike, ARGS the options both are given (the modelled ones: -I, -D, -U and the language
# switches below), PATH the source. The corpora:
#   samples     test/cpp/samples (CX4-CX6), c++23
#   runtime     test/cpp/runtime/samples (CX7's), c++23
#   libstdcxx   libstdc++-v3/testsuite's run tests as bin/cppi list libstdcxx selects them (every one: no compile, link,
#               preprocess or error directive, no threads, shared libraries, named locales, file I/O, debug mode or xfail),
#               -I util; linked with the testsuite's util/ library
#   gxx-dg-run  gcc/testsuite/g++.dg's `dg-do run` tests (the survey's §8), one file each: not modules/ (CX9's) or contracts/
#               (-fcontracts, which clang does not have), no
#               dg-additional-sources, -flto or xfail, no target selector naming only another architecture or OS; the
#               standard from the selector (target c++20 -> gnu++20, c++14_down -> gnu++14 ...; default gnu++17, g++'s; coroutines/
#               gnu++20, as coroutines.exp runs them), then the last -std= or -ansi (c++98) of its directives (cppi_dg_rows: every
#               dg-options and dg-additional-options, DejaGnu's order and selectors)
# Needs root (the checkout) and the extracted trees (cppi_extract).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cppi_gcc=$root/.tmp/cppi/gcc/gcc-15.2.0
cppi_ts=$cppi_gcc/libstdc++-v3/testsuite
cppi_gxxdg=$cppi_gcc/gcc/testsuite/g++.dg
cppi_corpora_all=samples,runtime,libstdcxx,gxx-dg-run
# the corpora bin/cppi check records and judges by default (185's DECISION (a): the cell judges what is recorded); libstdcxx and
# gxx-dg-run are sampled (their reference holds every 25th program), run with --corpus and --sample 25
cppi_corpora_recorded=samples,runtime

# cppi_scratch: this run's own scratch directory, $cppi_tmp, made on first use and removed on exit (a subshell makes and removes
# its own). The lists below were fixed $TMPDIR names: the gate runs steps side by side, and one run's list rewritten while
# another's loop read it cut that list short (night 13's asm-arm64-print-essential, bin/repr-asm's make_list)
cppi_scratch() {
  if [ -z "${cppi_tmp:-}" ] || [ "${cppi_tmp_pid:-}" != "$BASHPID" ] || [ ! -d "$cppi_tmp" ]; then
    cppi_tmp=$(mktemp -d "$TMPDIR/cppi.XXXXXX"); cppi_tmp_pid=$BASHPID; trap 'rm -rf "$cppi_tmp"' EXIT
  fi
}

# the pinned tarball extracted (the testsuite and g++.dg), its digest checked once per extraction
cppi_extract() {
  local t want main=$root
  case $root in */.tmp/gate-clean/*) main=${root%%/.tmp/gate-clean/*} ;; */.tmp/worktrees/*) main=${root%%/.tmp/worktrees/*} ;; esac
  [ -d "$cppi_ts/util" ] && [ -d "$cppi_gxxdg" ] && return 0
  t=${REPR_CPP_GCC_TARBALL:-$main/.tmp/c1/gcc/gcc-15.2.0.tar.xz}
  want=$(sed -n '/^ {:gcc-15.2.0$/,/:sha256/s/^ *:sha256 "\([0-9a-f]*\)".*/\1/p' "$root/test/cpp/corpora.edn" | head -1)
  [ -n "$want" ] && [ "$(sha256sum "$t" | cut -d' ' -f1)" = "$want" ] || { echo "cppi: $t is not the pinned tarball" >&2; return 1; }
  mkdir -p "$root/.tmp/cppi/gcc"
  tar -xJf "$t" -C "$root/.tmp/cppi/gcc" gcc-15.2.0/libstdc++-v3/testsuite gcc-15.2.0/gcc/testsuite/g++.dg
}

# the options a test's directives give both compilers (the modelled ones, each spelling matched whole: the reader's CP3; and
# -faligned-new=N), in their order, each followed by one space (the IR
# records' keys hold ARGS as written). c-options-cpp-1223 (main's rulings, built as recommended, not ruled by the user): and the
# ones the run route refuses by name (bin/lib/cppi/route.bash's cppi_run_refusal), so that the refusal names them:
# -fpermissive; an -fabi-version= other than g++ 15.2's default (c-family/c-opts.cc: latest_abi_version and default_abi_version
# 20, 0 the latest, a larger one warned of and 20 used) and an -fabi-compat-version= other than its default 13
# (abi_compat_default); the last -O level other than -O0 of a program PATH whose code (comments and literals aside) names __OPTIMIZE__ or __NO_INLINE__
# (neither side is given an -O level: the judge's -O0 is C's rule, so such a program's own text is not the one its test meant);
# -funsigned-bitfields and -fno-signed-bitfields (C's table refuses them for C++, :layout); C's :instr row (cppi_instr) and every -f(no-)sanitize spelling (C's
# table, :instr: a run with no report is not the test the option asks for); the last of -frange-for-ext-temps and
# -fno-range-for-ext-temps when it is not STD's default (on from C++23, c-opts.cc), and the last of -fstrong-eval-order,
# -fno-strong-eval-order (none) and -fstrong-eval-order=all|some|none when it is not STD's default (all from C++17, some
# before: c-opts.cc). What equals the default is taken, left out (a300's D4: what changes nothing ci computes is not given).
# c-options-cpp-1223 (main's third rulings, built as recommended, not ruled by the user): C's table's instrumentation row besides the
# sanitizers (arbace.repr.c.host/option-rules, :instr: calls the program does not make, files it does not write), refused by name
cppi_instr='^(-finstrument-functions.*|-fprofile-arcs|-ftest-coverage|--coverage|-coverage|-fprofile-generate.*|-fcondition-coverage|-fpath-coverage|-pg|-p|-mfentry.*|-mrecord-mcount|-mnop-mcount|-minstrument-return=.*|-mrecord-return)$'
# options-silent-1224: the options that change a program's meaning, that C's table (arbace.repr.c.host/option-rules, its :cpp column)
# refuses and the lists dropped in silence (24 programs of g++.dg's and one of libstdc++'s were compiled and judged without them):
# kept in ARGS, refused by name (bin/lib/cppi/route.bash). Left out still, their programs being the same without them: the PIC and
# -pthread macros, -fcf-protection, -fstack-protector, -fno-builtin-malloc and -free, -fopenmp-simd, -fno-weak, -fcheck-new's
# opposite, --param, the libraries (-l), -Werror, and -fno-implicit-constexpr and -fvtable-verify=none, the defaults.
# c-options-1224 (main's ruling 3, built as main ruled, not ruled by the user): -ffreestanding (g++ 15.2's __STDC_HOSTED__ 0, kept
# 0 by a later -fhosted) and -fno-builtin (a program's own printf or abs), dropped in silence before, kept and refused by name too
cppi_mean='^(-funsigned-char|-fno-signed-char|-fshort-wchar|-fshort-enums|-fpack-struct(=.*)?|-mms-bitfields|-mlong-double-(64|128)|-m32|-mx32|-m16|-mfpmath=.*387.*|-mfpmath=both|-mno-sse2?|-msoft-float|-mpc(32|64)|-ffast-math|-Ofast|-ffinite-math-only|-fno-signed-zeros|-fno-trapping-math|-fassociative-math|-freciprocal-math|-funsafe-math-optimizations|-fno-math-errno|-fcx-limited-range|-fcx-fortran-rules|-fsingle-precision-constant|-frounding-math|-fsignaling-nans|-fpermitted-flt-eval-methods=.*|-ftrapv|-fmerge-all-constants|-ftrivial-auto-var-init=(zero|pattern)|-fexec-charset=.*|-fwide-exec-charset=.*|-finput-charset=.*|-fopenmp|-fopenacc|-fgnu-tm|-fcontracts|-fcontract-.*|-fcheck-new|-fnon-call-exceptions|-fnothrow-opt|-fno-enforce-eh-specs|-fimplicit-constexpr|-fms-extensions|-ffreestanding|-fno-builtin|-include|-imacros)$'
# the reader's CP2: whether the program PATH's own text, its comments and literals left out (bin/lib/cppi/code.awk), matches ERE
cppi_code_names() { # cppi_code_names PATH ERE
  [ "$(awk -f "$root/bin/lib/cppi/code.awk" "$1" | grep -c -E "$2")" != 0 ]
}
cppi_std_year() { # cppi_std_year STD: its year, C++17's when it names none
  case $1 in
    *98|*03) echo 1998 ;; *11|*0x) echo 2011 ;; *14|*1y) echo 2014 ;; *17|*1z) echo 2017 ;; *20|*2a) echo 2020 ;;
    *23|*2b) echo 2023 ;; *26|*2c) echo 2026 ;; *) echo 2017 ;;
  esac
}
cppi_last_o() { # cppi_last_o OPTION...: the last -O's index (-Ofast counts when no other -O follows it), -1 when there is none
  local o i=0 k=-1; for o; do case $o in -O|-O[0-9]*|-Os|-Og|-Oz|-Ofast) k=$i ;; esac; i=$((i + 1)); done; echo $k
}
cppi_opts() { # cppi_opts [PATH [STD]] < OPTIONS
  local p=${1:-} y o out="" lasto="" i=0 at=-1 n rfe=-1 seo=-1 v arg=0 fep tv=-1 wv=-1 fb=-1
  y=$(cppi_std_year "${2:-}")
  case ${2:-gnu} in gnu*) fep=fast ;; *) fep=standard ;; esac # (c-family/c-opts.cc: flag_excess_precision's default)
  local -a toks
  read -r -d '' -a toks || true
  for o in ${toks[@]+"${toks[@]}"}; do
    case $o in
      -O|-O[0-9]*|-Os|-Og|-Oz|-Ofast) lasto=$o; at=$i ;;
      -frange-for-ext-temps|-fno-range-for-ext-temps) rfe=$i ;;
      -fstrong-eval-order|-fno-strong-eval-order|-fstrong-eval-order=*) seo=$i ;;
      # ftrapv-1224: -ftrapv kept, once, when its last spelling follows the last -fwrapv or -fno-strict-overflow (opts.cc: gcc's
      # last one wins), the code generator checking the program's signed arithmetic (arbace.cpp.codegen/trapv!); -fwrapv is ours
      -ftrapv) tv=$i ;;
      -fwrapv|-fno-strict-overflow) wv=$i ;;
      # c-options-1224 (a1385's reading): -fno-builtin dropped when a later -fbuiltin undoes it (gcc's one flag_no_builtin, the
      # last given wins; g++ has no -fhosted)
      -fbuiltin) fb=$i ;;
    esac
    i=$((i + 1))
  done
  if [ "$lasto" = -O0 ] || [ -z "$p" ] || [ $at -lt 0 ] || ! cppi_code_names "$p" '__OPTIMIZE|__NO_INLINE__'; then at=-1; fi
  if [ $rfe -ge 0 ]; then
    if [ "${toks[rfe]}" = -frange-for-ext-temps ]; then v=1; else v=0; fi
    [ $v = $((y >= 2023 ? 1 : 0)) ] && rfe=-1
  fi
  if [ $seo -ge 0 ]; then
    case ${toks[seo]} in -fstrong-eval-order) v=all ;; -fno-strong-eval-order) v=none ;; *) v=${toks[seo]#-fstrong-eval-order=} ;; esac
    if [ $y -ge 2017 ]; then [ "$v" = all ] && seo=-1; else [ "$v" = some ] && seo=-1; fi
  fi
  i=0
  for o in ${toks[@]+"${toks[@]}"}; do
    if [ $arg = 1 ]; then arg=0; out+="$o " # (-include's or -imacros' file)
    elif [ "$o" = -ftrapv ]; then [ $i = $tv ] && [ $tv -gt $wv ] && out+="$o "
    elif [ "$o" = -fno-builtin ] && [ $i -lt $fb ]; then :
    elif [[ $o =~ $cppi_mean ]]; then
      if [ "$o" != -Ofast ] || [ $i -ge "$(cppi_last_o "${toks[@]}")" ]; then out+="$o "; fi
      case $o in -include|-imacros) arg=1 ;; esac
    elif [ "$o" = -fconcepts ]; then [ "$y" -ge 2020 ] || out+="$o "
    elif [[ $o =~ ^-fexcess-precision=(.*)$ ]]; then [ "${BASH_REMATCH[1]}" = $fep ] || out+="$o "
    elif [[ $o =~ ^-(D.*|U.*|f(no-)?(exceptions|rtti|char8_t|sized-deallocation|aligned-new|elide-constructors|threadsafe-statics|new-ttp-matching|strict-enums|operator-names|access-control|implicit-templates)|faligned-new=[0-9]+)$ ]] \
       || [[ $o =~ ^-f(no-)?sanitize ]] || [[ $o =~ $cppi_instr ]] || [ "$o" = -fpermissive ] || [ "$o" = -funsigned-bitfields ] || [ "$o" = -fno-signed-bitfields ] \
       || [ $i = $at ] || [ $i = $rfe ] || [ $i = $seo ]; then out+="$o "
    elif [[ $o =~ ^-fabi-version=([0-9]+)$ ]]; then n=$((10#${BASH_REMATCH[1]})); [ $n = 0 ] || [ $n -ge 20 ] || out+="$o "
    elif [[ $o =~ ^-fabi-compat-version=([0-9]+)$ ]]; then [ $((10#${BASH_REMATCH[1]})) = 13 ] || out+="$o "
    fi
    i=$((i + 1))
  done
  printf '%s' "$out"
}

# c-options-cpp-1223 (main's rulings 1 and 2, built as recommended, not ruled by the user): the run lists' rows from
# ID<TAB>STD<TAB>PATH lines (STD the corpus's default or the dg-do selector's), PREFIX before each ARGS: every dg-options and
# dg-additional-options directive of PATH read as DejaGnu does (bin/lib/cppi/dgopts.awk), a target-selected one counted when its
# selector holds on the reference host, as target-supports-dg.exp reads it (test/cpp/dg-targets.edn's effective targets, then
# test/c/dg-targets.edn's, its triple; c++NN at the flags so far: the reader's CP1);
# STD the last -std=, --std= or -ansi (c++98) of them. A directive whose selector names what neither table decides fails the list, the
# program and the names named, when it would change the program's STD or ARGS (counted or not); one that changes neither is left.
cppi_dg_atoms() {
  local f
  for f in "$root/test/cpp/dg-targets.edn" "$root/test/c/dg-targets.edn"; do
    awk '/:effective \{/ { on = 1 } on { sub(/;.*/, ""); print; if (/\}/) exit }' "$f" \
      | grep -o '"[^"]*" \(true\|false\)' | sed 's/"\([^"]*\)" true/\1=1/; s/"\([^"]*\)" false/\1=0/'
  done | tr '\n' ' '
}
cppi_dg_rows() { # cppi_dg_rows PREFIX < ID STD PATH lines
  local prefix=$1 triple atoms id s0 f0 s1 f1 words p a0 a1 st=0
  triple=$(sed -n 's/.*:triple "\([^"]*\)".*/\1/p' "$root/test/c/dg-targets.edn" | head -1)
  atoms=$(cppi_dg_atoms)
  while IFS=$'\037' read -r id s0 f0 s1 f1 words p; do
    if [ "$id" = ERROR ]; then echo "cppi: $s0: $f0" >&2; st=1; continue; fi
    a0=$(printf '%s' "$f0" | cppi_opts "$p" "$s0")
    if [ -n "$words" ]; then
      a1=$(printf '%s' "$f1" | cppi_opts "$p" "$s1")
      if [ "$a0|$s0" != "$a1|$s1" ]; then
        echo "cppi: $id: a dg-options or dg-additional-options directive whose selector names $words, which test/cpp/dg-targets.edn and test/c/dg-targets.edn do not decide, changes its options ([$s0 $a0] or [$s1 $a1])" >&2
        st=1; continue
      fi
    fi
    printf '%s\t%s\t%s\t%s\n' "$id" "$s0" "$prefix$a0" "$p"
  done < <(awk -v triple="$triple" -v atoms="$atoms" -f "$root/bin/lib/cppi/dgopts.awk" | tr '\t' '\037')
  return $st
}

run_list_libstdcxx() {
  local f std
  cppi_scratch
  ( cd "$cppi_ts" && find . -name '*.cc' -path './[0-9][0-9]_*' | LC_ALL=C sort ) | sed 's|^\./||' > "$cppi_tmp/cppi-all.list"
  ( cd "$cppi_ts" && xargs grep -L -E "dg-do (compile|link|preprocess)|dg-error|dg-additional-sources|dg-require-(thread|effective-target pthread)|-pthread|dg-require-sharedlib|dg-require-namedlocale|dg-require-fileio|dg-require-gthreads|dg-require-debug-mode|xfail" < "$cppi_tmp/cppi-all.list" ) \
    | grep -v '^30_threads' > "$cppi_tmp/cppi-run.list" || true
  while read -r f; do
    std=gnu++17
    if grep -q -E 'target c\+\+26' "$cppi_ts/$f"; then std=gnu++26
    elif grep -q -E 'target c\+\+23' "$cppi_ts/$f"; then std=gnu++23
    elif grep -q -E 'target c\+\+2[0a]' "$cppi_ts/$f"; then std=gnu++20; fi
    printf 'libstdcxx/%s\t%s\t%s\n' "$f" "$std" "$cppi_ts/$f"
  done < "$cppi_tmp/cppi-run.list" | cppi_dg_rows "-I$cppi_ts/util "
}

run_list_gxxdg() {
  local f sel std
  cppi_scratch
  ( cd "$cppi_gxxdg" && grep -rl --include='*.C' --include='*.cc' -E 'dg-do run' . | LC_ALL=C sort ) | sed 's|^\./||' \
    | grep -v -E '^(modules|contracts)/' > "$cppi_tmp/cppi-gxx.list" || true
  while read -r f; do
    grep -q -E 'dg-additional-sources|-flto|dg-module' "$cppi_gxxdg/$f" && continue
    sel=$(grep -o -m1 'dg-do run.*' "$cppi_gxxdg/$f")
    case $sel in *xfail*) continue ;; esac
    # a selector naming targets: kept when one is x86_64's, i?86's or any Linux's (native, c++NN and the ABI's names kept)
    if printf '%s' "$sel" | grep -q -E '[a-z0-9?*]+-[*a-z0-9]+-[*a-z0-9]+'; then
      printf '%s' "$sel" | grep -q -E 'x86_64-|i\?86-|\*-\*-linux|\*-\*-gnu' || continue
      printf '%s' "$sel" | grep -q -E '!|mingw|darwin|ia64|hpux' && continue
    fi
    case $sel in *arm*-*|*ia64*|*mips*|*powerpc*|*sparc*|*aarch64*) continue ;; esac
    std=gnu++17
    case $sel in
      *c++98_only*|*c++98_down*) std=gnu++98 ;; *c++11_down*) std=gnu++11 ;; *c++14_down*) std=gnu++14 ;; *c++17_down*) std=gnu++17 ;; *c++11_only*) std=gnu++11 ;; *c++14_only*) std=gnu++14 ;; *c++17_only*) std=gnu++17 ;;
      *c++20_only*) std=gnu++20 ;; *c++26*) std=gnu++26 ;; *c++23*) std=gnu++23 ;; *c++20*|*c++2a*) std=gnu++20 ;;
    esac
    # coroutines.exp runs its tests at C++20 (and -fcoroutines, which C++20 implies)
    case $f in coroutines/*) [ "$std" = gnu++17 ] && std=gnu++20 ;; esac
    printf 'gxx-dg-run/%s\t%s\t%s\n' "$f" "$std" "$cppi_gxxdg/$f"
  done < "$cppi_tmp/cppi-gxx.list" | cppi_dg_rows ""
}

run_list() { # run_list CORPUS
  local f
  case $1 in
    samples) for f in "$root"/test/cpp/samples/*.cpp; do printf 'samples/%s\tc++23\t\t%s\n' "$(basename "$f")" "$f"; done ;;
    runtime) for f in "$root"/test/cpp/runtime/samples/*.cpp; do printf 'runtime/%s\tc++23\t\t%s\n' "$(basename "$f")" "$f"; done ;;
    libstdcxx) cppi_extract && run_list_libstdcxx ;;
    gxx-dg-run) cppi_extract && run_list_gxxdg ;;
    *) echo "cppi: no run corpus $1 ($cppi_corpora_all)" >&2; return 2 ;;
  esac
}

# the libraries a corpus's programs link natively (the reference's and the original's build): libstdcxx the testsuite's util/
# library as its testsuite links it (libtestc++, built by g++ once a run into DIR) and libstdc++exp
cppi_native_libs() { # CORPUS DIR
  local f
  case $1 in
    libstdcxx)
      if [ ! -f "$2/libtestc++.a" ]; then
        mkdir -p "$2/libtestc++"
        for f in testsuite_abi testsuite_allocator testsuite_character testsuite_hooks; do
          g++ -std=gnu++17 -O0 -I"$cppi_ts/util" -c "$cppi_ts/util/$f.cc" -o "$2/libtestc++/$f.o" || return 1
        done
        ar rcs "$2/libtestc++.a" "$2"/libtestc++/*.o
      fi
      echo "$2/libtestc++.a -lstdc++exp -lstdc++ -lm -latomic" ;;
    *) echo "-lstdc++ -lm -latomic" ;;
  esac
}

# cppi_only_whole WORK ONLY CORPUS... (fail-open-1222): every id the --only list ONLY names (# comments dropped) is a program of
# WORK/CORPUS/list.tsv, the run's plan; one the plan lacks (a corpus not run, g++'s :no-build, a program --sample skips, an id
# the corpus no longer holds) fails by name, 1. bin/lib/cppi/check and check-aot's plan took the listed ids it found and dropped
# the rest unsaid.
cppi_only_whole() {
  local work=$1 only=$2 c miss; shift 2
  [ -n "$only" ] || return 0
  # (main's review, finding 2: the plan read by getline, never as awk's first file, which an empty plan would make the --only list;
  # an empty plan refused by name)
  local plan="$work/only-plan.txt"
  for c; do [ -f "$work/$c/list.tsv" ] && cut -f1 "$work/$c/list.tsv"; done > "$plan"
  [ -s "$plan" ] || { echo "cppi check: --only $only: the run's plan is empty (no program of $* in WORK/CORPUS/list.tsv)" >&2; return 1; }
  miss=$(awk -v plan="$plan" 'BEGIN { while ((getline l < plan) > 0) have[l] = 1 } { sub(/[ \t]*#.*/, "") } $0 != "" && !($0 in have)' "$only" | tr '\n' ' ')
  [ -z "$miss" ] || { echo "cppi check: --only lists programs no corpus of the run plans: ${miss% }" >&2; return 1; }
}

# cppi_update_whole UNITS IR: runtime-build --update writes IR (test/cpp/runtime/ir.sha256's lines) only when it holds every unit
# of UNITS (units.tsv). rt_ir returns 0 whatever clang or the records answered, and a unit of our route with no oracle IR has
# no line: --update wrote the shorter record over the committed one (small-cures-1222).
cppi_update_whole() {
  local miss
  [ -s "$1" ] || { echo "runtime-build --update: refused: no units ($1): the record is left as it was" >&2; return 1; }
  miss=$(awk -v ir="$2" 'BEGIN { while ((getline l < ir) > 0) { sub(/^[0-9a-f]+  /, "", l); have[l] = 1 } }
    { split($0, f, "\t"); if (!(f[1] in have)) print f[1] }' "$1")
  [ -z "$miss" ] || { echo "runtime-build --update: refused: no oracle IR for $(wc -l <<< "$miss") unit(s), the record is left as it was: $(tr '\n' ' ' <<< "$miss")" >&2; return 1; }
}
