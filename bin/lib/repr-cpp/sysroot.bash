# C++'s headers without the host's g++ (doc/cpp/CPP-SURVEY.md, "As built: cpp-indep", CP241 (b)): sourced by bin/repr-cpp and
# bin/cppi after $root, bin/lib/tmpdir.bash and bin/lib/tools.bash. REPR_CPP_HEADERS=arbace (unset) reads libstdc++'s headers from
# the tree test/cpp/target.ae makes from the pinned gcc-15.2.0 tarball and the target's facts (cpp/target/libstdcxx.edn; the C
# library's headers it probes are musl's as C's own target lays them out, bin/lib/repr-c/sysroot.bash) and the C library's from
# musl's tarball, no header of the host; REPR_CPP_HEADERS=libstdcxx the tree with the host's C library headers in place;
# REPR_CPP_HEADERS=host the host's installed trees in place, as before (the oracle tier's: `bin/repr-cpp target oracle`).
#   cpp_target_tree       the tree's directory .tmp/cpp-target/KEY (made when missing; KEY: the description, cpp.target, the
#                         tarball's pin, llvm-project's for clang's resource directory (P20 (b)) and musl's prepared headers): usr/include/c++/15.2.0,
#                         gcc's and clang's include directories (clang's with compiler-rt's public headers, decision 97 (a)), and roots.txt
#   cpp_sysroot           exports ARBACE_C_SYSROOT, the tree, which repr/c's preprocessor (C++'s too) reads a name under
#                         roots.txt from (the search lists' three libstdc++ directories), every other name from the host
# cpp_copy_list SRC DST LIST: copy each "i<TAB>s" line of LIST (s under SRC to i under DST; one field: the same name), failing on a
# copy that fails or a line it did not reach, so a staging whose copy was cut short (a killed run: the loop's reader ends at a
# truncated list as at its end) is never marked done (queue 514, 510's finding 3: a `-full` tree with 5 of 104 headers and its .ok)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cpp_copy_list() {
  local src=$1 dst=$2 list=$3 i s n=0 want
  want=$(grep -c . "$list") || want=0
  while IFS=$'\t' read -r i s; do
    [ -n "$i" ] || continue
    s=${s:-$i}
    mkdir -p "$dst/$(dirname "$i")" && cp "$src/$s" "$dst/$i" || return 1
    n=$((n + 1))
  done < "$list"
  [ "$n" = "$want" ] || { echo "cpp-target: copied $n of $want files of $list" >&2; return 1; }
}

# cpp_check_pins DIR PINS: each "SHA256  NAME" line of PINS the digest of DIR/NAME, else each one that is not said by name and 1
# (decision 97 (a): compiler-rt's headers at cpp/target/clang.edn's :compiler-rt-include :sha256); an empty PINS is refused too
cpp_check_pins() {
  local dir=$1 pins=$2 want f got bad=0 n=0
  while read -r want f; do
    [ -n "$f" ] || continue
    got=$(sha256sum < "$dir/$f" 2>/dev/null | cut -c1-64) || got=
    [ "$got" = "$want" ] || { echo "cpp-target: $f is not at its pin $want (cpp/target/clang.edn's :compiler-rt-include :sha256): ${got:-missing}" >&2; bad=1; }
    n=$((n + 1))
  done < "$pins"
  [ "$n" -gt 0 ] || { echo "cpp-target: no pins in $pins" >&2; return 1; }
  [ "$bad" = 0 ]
}

# cpp_mark_done STAGE DIR: STAGE renamed DIR, then DIR.ok written last; when another run finished DIR meanwhile (its .ok there), the
# stage is dropped instead of replacing a tree a reader may hold (queue 514)
cpp_mark_done() {
  local st=$1 d=$2
  if [ -f "$d.ok" ]; then rm -rf "$st"; return 0; fi
  rm -rf "$d" && mv "$st" "$d" && : > "$d.ok"
}

cpp_target_tree() {
  local main=${root%%/.tmp/worktrees/*} t want k d st cs
  main=${main%%/.tmp/gate-clean/*}
  t=${REPR_CPP_GCC_TARBALL:-$main/.tmp/c1/gcc/gcc-15.2.0.tar.xz}
  want=$(sed -n '/^ {:gcc-15.2.0$/,/:sha256/s/^ *:sha256 "\([0-9a-f]*\)".*/\1/p' "$root/test/cpp/corpora.edn" | head -1)
  # C's sysroot (musl's headers from its tarball, no compiler): the probes' C library
  cs=$( (unset ARBACE_C_SYSROOT ARBACE_C_HOST ARBACE_C_TARGET; . "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot > "$TMPDIR/cpp-target-c.log" 2>&1 && echo "$ARBACE_C_SYSROOT") ) \
    || { cat "$TMPDIR/cpp-target-c.log" >&2; echo "cpp-target: C's sysroot failed" >&2; return 1; }
  [ -n "$cs" ] || { cat "$TMPDIR/cpp-target-c.log" >&2; return 1; }
  # P20 (b): clang's resource directory from the pinned llvm-project tarball (test/cpp/corpora.edn's llvmorg-23.1.5)
  local lt lwant
  lt=${REPR_CPP_LLVM_TARBALL:-$main/.tmp/llvm/llvm-project-23.1.5.src.tar.xz}
  lwant=$(sed -n '/:tag "llvmorg-23.1.5"/,/:sha256/s/^ *:sha256 "\([0-9a-f]*\)".*/\1/p' "$root/test/cpp/corpora.edn" | head -1)
  k=$( { (cd "$root" && sha256sum cpp/target/libstdcxx.edn cpp/target/clang.edn test/cpp/target.ae bin/lib/repr-cpp/sysroot.bash); echo "$want $lwant"; basename "$cs"; } | sha256sum | cut -c1-16)
  d=$root/.tmp/cpp-target/$k
  if [ ! -f "$d.ok" ]; then
    [ "$(sha256sum < "$t" | cut -c1-64)" = "$want" ] || { echo "cpp-target: $t is not the pinned gcc-15.2.0 tarball (test/cpp/corpora.edn)" >&2; return 1; }
    st=$d.$$; rm -rf "$st"; mkdir -p "$st/src" "$st/usr/include/c++/15.2.0"
    tar -xJf "$t" -C "$st/src" gcc-15.2.0/libstdc++-v3/include gcc-15.2.0/libstdc++-v3/config gcc-15.2.0/libstdc++-v3/libsupc++ \
      gcc-15.2.0/libstdc++-v3/config.h.in gcc-15.2.0/libstdc++-v3/src/c++23 gcc-15.2.0/libgcc/gthr.h gcc-15.2.0/libgcc/gthr-single.h \
      gcc-15.2.0/libgcc/gthr-posix.h gcc-15.2.0/gcc/ginclude gcc-15.2.0/gcc/config/i386 gcc-15.2.0/gcc/gsyslimits.h gcc-15.2.0/gcc/limitx.h \
      gcc-15.2.0/gcc/glimits.h gcc-15.2.0/gcc/limity.h gcc-15.2.0/libgcc/unwind-generic.h gcc-15.2.0/libgcc/gcov.h \
      gcc-15.2.0/libgfortran/ISO_Fortran_binding.h gcc-15.2.0/libquadmath/quadmath.h gcc-15.2.0/libquadmath/quadmath_weak.h \
      gcc-15.2.0/libgomp/acc_prof.h gcc-15.2.0/libgomp/openacc.h gcc-15.2.0/libgomp/omp.h.in gcc-15.2.0/libsanitizer/include/sanitizer \
      || { rm -rf "$st"; return 1; }
    GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target plan "$st/src/gcc-15.2.0" "$st" > "$st/plan.log" 2>&1 || { cat "$st/plan.log" >&2; rm -rf "$st"; return 1; }
    GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target derive "$st/src/gcc-15.2.0" "$cs" "$st/usr/include/c++/15.2.0" > "$st/derive.log" 2>&1 \
      || { cat "$st/derive.log" >&2; rm -rf "$st"; return 1; }
    mv "$st/usr/include/c++/15.2.0/answers.tsv" "$st/answers.tsv"
    cpp_copy_list "$st/src/gcc-15.2.0" "$st/usr/include/c++/15.2.0" "$st/copy.tsv" || { rm -rf "$st"; return 1; }
    # the compiler's own include directory (gcc's; :compiler-include)
    local gi=$st/usr/lib/gcc/x86_64-alpine-linux-musl/15.2.0/include
    mkdir -p "$gi"
    GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target plan-compiler "$st/src/gcc-15.2.0" "$st" >> "$st/plan.log" 2>&1 \
      && GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target derive-compiler "$st/src/gcc-15.2.0" "$gi" >> "$st/derive.log" 2>&1 \
      || { cat "$st/plan.log" "$st/derive.log" >&2; rm -rf "$st"; return 1; }
    cpp_copy_list "$st/src/gcc-15.2.0" "$gi" "$st/copy-compiler.tsv" || { rm -rf "$st"; return 1; }
    (cd "$gi" && find . -type f | LC_ALL=C sort | xargs sha256sum) > "$st/compiler-tree.sha256" || { rm -rf "$st"; return 1; }
    rm -rf "$st/src"
    # clang's resource directory (P20 (b); cpp/target/clang.edn's :resource-include): clang/lib/Headers as its CMakeLists.txt installs it,
    # then compiler-rt's public headers (:compiler-rt-include); resource-tree.sha256 the whole directory's
    [ "$(sha256sum < "$lt" | cut -c1-64)" = "$lwant" ] || { echo "cpp-target: $lt is not the pinned llvm-project-23.1.5 tarball (test/cpp/corpora.edn)" >&2; rm -rf "$st"; return 1; }
    local ri=$st/usr/lib/llvm23/lib/clang/23/include
    mkdir -p "$st/src" "$ri"
    tar -xJf "$lt" -C "$st/src" llvm-project-23.1.5.src/clang/lib/Headers llvm-project-23.1.5.src/compiler-rt/include || { rm -rf "$st"; return 1; }
    GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target plan-resource "$st/src/llvm-project-23.1.5.src" "$st" >> "$st/plan.log" 2>&1 \
      || { cat "$st/plan.log" >&2; rm -rf "$st"; return 1; }
    cpp_copy_list "$st/src/llvm-project-23.1.5.src" "$ri" "$st/copy-resource.tsv" || { rm -rf "$st"; return 1; }
    # decision 97 (a): compiler-rt's public headers in the same directory (cpp/target/clang.edn's :compiler-rt-include), as
    # compiler-rt/include/CMakeLists.txt installs them at the build's options (sanitizer/asan_interface.h, clang's search list's)
    GOMEMLIMIT=1GiB arbace_tool -p "$root/test" -m cpp.target plan-compiler-rt "$st/src/llvm-project-23.1.5.src" "$st" >> "$st/plan.log" 2>&1 \
      || { cat "$st/plan.log" >&2; rm -rf "$st"; return 1; }
    cpp_copy_list "$st/src/llvm-project-23.1.5.src" "$ri" "$st/copy-compiler-rt.tsv" && cpp_check_pins "$ri" "$st/compiler-rt.sha256" \
      || { rm -rf "$st"; return 1; }
    (cd "$ri" && find . -type f | LC_ALL=C sort | xargs sha256sum) > "$st/resource-tree.sha256" || { rm -rf "$st"; return 1; }
    rm -rf "$st/src"
    # the roots: the libstdc++ directories of the target's search list (cpp/target/host/search-gxx.txt, CP244 (b)) and clang's
    # (cpp/target/host/search-clang.txt, the native parser's, CP248 (a)), their dot-dots resolved
    # lexically as the preprocessor names an opened file (/usr/include/c++/15.2.0, its target and backward directories)
    cat "$root"/cpp/target/host/search-gxx.txt "$root"/cpp/target/host/search-clang.txt | grep '/include/c++/' | while read -r r; do realpath -m -s "$r"; done \
      | awk '!s[$0]++' > "$st/roots.txt"
    (cd "$st/usr/include/c++/15.2.0" && find . -type f | LC_ALL=C sort | xargs sha256sum) > "$st/tree.sha256" || { rm -rf "$st"; return 1; }
    echo "$cs" > "$st/c-sysroot"
    cpp_mark_done "$st" "$d" || return 1
  fi
  echo "$d"
}

# cpp_lib FN ARG...: a function of C's sysroot library (its store of the libraries' headers), loaded when the caller has not
cpp_lib() { ( declare -F "$1" > "$TMPDIR/cpp-lib.fn" || . "$root/bin/lib/repr-c/sysroot.bash"; "$@" ); }

# cpp_full_sysroot: the libstdc++ tree with the C library's headers of C's own target beside it (musl 1.2.6's from its tarball, its
# usr/include), the compiler's own include directory made from the tarball too, and the libraries' headers of
# cpp/target/libraries.sha256 (fortify-headers' and linux-headers') by digest from the store C's gmp.h and pcre2.h come from
# (bin/lib/repr-c/sysroot.bash, "The libraries' headers"; one that is nowhere refuses the program that reaches it): every directory of
# g++'s and clang's search lists is a root, so no header is read from the host. The name says what it holds (sysroot-libraries-1223).
cpp_full_sysroot() {
  local d f cs held=$TMPDIR/cpp-target-held.$BASHPID
  d=$(cpp_target_tree) || return 1
  cs=$(cat "$d/c-sysroot")
  cpp_lib c_lib_held "$root/cpp/target/libraries.sha256" > "$held" || return 1
  f=$d-full-$(sha256sum < "$held" | cut -c1-8)
  if [ ! -f "$f.ok" ]; then
    rm -rf "$f.$$"; mkdir -p "$f.$$"; cp -al "$d/usr" "$f.$$/usr" || { rm -rf "$f.$$"; return 1; }
    # (queue 514: the C library's headers listed first, then copied from the list, every one checked: cpp_copy_list)
    (cd "$cs/usr/include" && find . -type f > "$f.$$/c-headers.found") && LC_ALL=C sort "$f.$$/c-headers.found" > "$f.$$/c-headers.txt" \
      && [ -s "$f.$$/c-headers.txt" ] && cpp_copy_list "$cs/usr/include" "$f.$$/usr/include" "$f.$$/c-headers.txt" || { rm -rf "$f.$$"; return 1; }
    cpp_lib c_lib_place "$held" "$f.$$" || { rm -rf "$f.$$"; return 1; }
    cat "$root"/cpp/target/host/search-gxx.txt "$root"/cpp/target/host/search-clang.txt | while read -r r; do realpath -m -s "$r"; done | awk 'NF && !s[$0]++' > "$f.$$/roots.txt"
    cp "$d/tree.sha256" "$f.$$/tree.sha256" || { rm -rf "$f.$$"; return 1; }
    cpp_mark_done "$f.$$" "$f" || return 1
  fi
  rm -f "$held"
  echo "$f"
}

cpp_sysroot() {
  [ -n "${ARBACE_C_SYSROOT:-}" ] && [ -f "$ARBACE_C_SYSROOT/tree.sha256" ] && return 0
  local d
  case ${REPR_CPP_HEADERS:-arbace} in
    host) return 0 ;;
    arbace) d=$(cpp_full_sysroot) || return 1 ;;
    libstdcxx) d=$(cpp_target_tree) || return 1 ;;
    *) echo "C++: REPR_CPP_HEADERS is arbace, libstdcxx or host, not $REPR_CPP_HEADERS" >&2; return 1 ;;
  esac
  export ARBACE_C_SYSROOT=$d
}
