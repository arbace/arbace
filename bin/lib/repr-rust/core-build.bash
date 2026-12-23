# RF12 (doc/rust/FRONTEND-SURVEY.md, "As built: RF12 (first slice)"): the front end over core's own sources, module by module.
# Sourced by bin/rust-front (root, work, libsrc set there).
#
#   bin/rust-front core-oracle      the oracle tier, by hand: the helper as rustc 1.99.1 over the copy of rust-src's core, -Zdump-mir=built
#                                   (--emit=metadata, -C opt-level=0 -C debuginfo=0 -C overflow-checks=off, the paths remapped to
#                                   library/), into .tmp/rust-front/core/oracle/{mir/,index.tsv}; the copy patches the two statics of
#                                   task/wake.rs whose closures name themselves (rustc's dump cycles on them: E0391), the rest as pinned
#   bin/rust-front core-records make
#                                   the pack rust-core-built (test/rust/records/rust-core-built.{sha256,tsv}): core-oracle's bodies of
#                                   the first slice's modules (test/rust/front/core-modules.txt, every body whose key starts with one of
#                                   their module paths) and their index; an entry's key the copy's tree digest, the helper's digest and
#                                   the flags (no rustc at check time)
#   bin/rust-front core-check [--records] [FILE...]
#                                   arbace.rust.front.core-check over core's module files (default: core-modules.txt's first-slice
#                                   list), one process, GOMEMLIMIT 1800MiB, std's data from the pack rust-front-std, the oracle above
#                                   (--records: rustc's bodies from the pack rust-core-built, no helper); caches in .tmp/rust-front/core/
#                                   (index.edn: core's macros and names; native-iface.edn: core's interface from its sources so far)

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
core_lib() {
  local d=$work/core/lib src
  if [ ! -f "$d/.done" ]; then
    rf_libsrc_take || { echo "core: no rust-src library (bin/repr-rust src-take)" >&2; return 1; }
    src=${RF_MONO_LIB:-$libsrc}
    rm -rf "$d"; mkdir -p "$d"
    cp -r "$src/core" "$d/core"
    ln -s "$src/stdarch" "$d/stdarch"; ln -s "$src/portable-simd" "$d/portable-simd"
    sed -i 's/|this| RawWaker::new(this, &VTABLE),/|this| RawWaker::new(this, loop {}),/' "$d/core/src/task/wake.rs"
    : > "$d/.done"
  fi
  echo "$d"
}

core_modules() {
  local lib m=$work/core/modules.txt
  lib=$(core_lib) || return 1
  if [ ! -s "$m" ]; then
    (cd "$root" && GOMEMLIMIT=1800MiB arbace_tool -m arbace.rust.front.core-check "$lib" --list > "$m.tmp" 2> "$m.err") || { cat "$m.err" >&2; return 1; }
    mv "$m.tmp" "$m"
  fi
  echo "$m"
}

core_oracle() {
  local lib o=$work/core/oracle f
  lib=$(core_lib) || return 1
  rm -rf "$o"; mkdir -p "$o/mir"
  [ -x "$helper" ] || { echo "core-oracle: no helper (bin/repr-rust helper)" >&2; return 1; }
  # the helper as rustc, as build-oracles runs it (its driver leaves trimmed_def_paths off, so the dumps print full paths as the
  # programs' oracles do; rustc's own driver turns it on)
  # shellcheck disable=SC2086
  (cd "$o" && RUSTC_BOOTSTRAP=1 "$helper" rustc -- $core_flags -o core.rmeta "--remap-path-prefix=$lib=library" -Zdump-mir-dir=mir \
     "$lib/core/src/lib.rs" > rustc.log 2>&1) || { echo "core-oracle: rustc failed (see $o/rustc.log)" >&2; return 1; }
  (cd "$o/mir" && for f in *; do printf '%s\t' "$f"; head -1 "$f" | sed 's/^\/\/ MIR for `\(.*\)` after built$/\1/'; done) > "$o/index.tsv"
  echo "core-oracle: $(wc -l < "$o/index.tsv") bodies"
}

core_flags="--edition 2024 --crate-type lib --crate-name core -A warnings -C opt-level=0 -C debuginfo=0 -C overflow-checks=off --emit=metadata -Zdump-mir=built"
core_pin=$root/test/rust/records/rust-core-built.sha256

# the entry's key: the copy of core's sources (the patched wake.rs among them), the helper, the flags
core_key() {
  local lib; lib=$(core_lib) || return 1
  { (cd "$lib/core" && find . -type f -name '*.rs' -print0 | LC_ALL=C sort -z | xargs -0 sha256sum); rfr_helper_hash; echo "$core_flags"; } | sha256sum | cut -c1-64
}

# the first slice's bodies: the oracle's files whose key starts with a listed module's path (`ops-arith-`; lib.rs's: none)
core_records_make() {
  local o=$work/core/oracle d=$work/core/records/make key m p
  [ -f "$o/index.tsv" ] || { echo "core-records: no oracle (bin/rust-front core-oracle first)" >&2; return 1; }
  key=$(core_key) || return 1
  rm -rf "$d"; mkdir -p "$d/rust-core-built"
  : > "$d/prefixes"
  while read -r m; do
    p=${m%.rs}; p=${p%/mod}; p=${p//\//-}
    echo "core.$p-" >> "$d/prefixes"; echo "core.$p." >> "$d/prefixes"
  done < "$root/test/rust/front/core-modules.txt"
  awk -F'\t' 'NR==FNR {pre[NR]=$0; n=NR; next} {for (i=1; i<=n; i++) if (index($1, pre[i]) == 1) {print; break}}' "$d/prefixes" "$o/index.tsv" > "$d/rust-core-built/index.tsv"
  # one member a module (its bodies' dumps one after another, each after a line `//// FILE`): a short manifest
  rm -rf "$d/rust-core-built/mir"; mkdir -p "$d/rust-core-built/bodies"
  while read -r m; do
    p=${m%.rs}; p=${p%/mod}; p=${p//\//-}
    awk -F'\t' -v a="core.$p-" -v b="core.$p." 'index($1, a) == 1 || index($1, b) == 1 {print $1}' "$d/rust-core-built/index.tsv" |
      while read -r f; do printf '//// %s\n' "$f"; cat "$o/mir/$f"; done > "$d/rust-core-built/bodies/$p.mir"
  done < "$root/test/rust/front/core-modules.txt"
  (cd "$d/rust-core-built" && find . -type f -printf '%P\n' | LC_ALL=C sort | awk -v k="$key" '{print $0 "\t" k}') > "$d/ids"
  oracle_make "$core_pin" "$d" "$d/ids" "bin/rust-front core-records make" rustc
}

# the pack staged: prints the directory holding mir/ and index.tsv; STALE when the key moved
core_records_stage() {
  local man key got u
  man=$(oracle_manifest "$core_pin")
  [ -f "$core_pin" ] || { echo "core-check: no pin $core_pin (bin/rust-front core-records make, by hand with rustc)" >&2; return 1; }
  key=$(core_key) || return 1
  got=$(awk -F'\t' '!/^#/ && $1 == "index.tsv" {print $2; exit}' "$man")
  [ "$got" = "$key" ] || { echo "core-check: STALE: rust-core-built (core's copy, the helper or the flags changed since the record)" >&2; return 1; }
  u=$(oracle_unpack "$core_pin") || return 1
  echo "$u/rust-core-built"
}

core_check() {
  local lib m fd od=$work/core/oracle
  lib=$(core_lib) || return 1
  m=$(core_modules) || return 1
  fd=$(records_front) || return 1
  # (K2: CORE_ORACLE_DIR another staged oracle of the same layout, c2r-core's rust-c2r-core-built)
  if [ "${1:-}" = --records ]; then shift; if [ -n "${CORE_ORACLE_DIR:-}" ]; then od=$CORE_ORACLE_DIR; else od=$(core_records_stage) || return 1; fi; fi
  [ -f "$od/index.tsv" ] || { echo "core-check: no oracle (bin/rust-front core-oracle, by hand with rustc; or --records)" >&2; return 1; }
  if [ $# -eq 0 ]; then set -- $(sed "s|^|$lib/core/src/|" "$root/test/rust/front/core-modules.txt"); fi
  cd "$root" && GOMEMLIMIT=$(rf_gomemlimit "${LIB_UNIT_GOMEMLIMIT:-}" "${GOMEMLIMIT:-1800MiB}") GOGC=$(rf_gogc "${LIB_UNIT_GOGC:-}") arbace_tool -m arbace.rust.front.core-check "$lib" --check "$fd" "$od" "${CORE_CACHE_DIR:-$work/core}" "$m" "$@" 2>&1 |
    grep --line-buffered -v -E '^Reflection warning|recur arg|^Auto-boxing'
}

# RF12-P1 (a): the essential step rust-core-essential: core-check --records over test/rust/front/core-essential.txt (no helper, no
# rustc: stubs first on PATH, their log empty), its per-module lines and total held to test/rust/front/core-essential-known.txt
# (--record rewrites it, by hand), the crossed control (an equal body's text against another body's rustc text) differing
core_essential() {
  local rec=0 ess=$work/core-essential stubs st=0 lib known=$root/test/rust/front/core-essential-known.txt t calls
  [ "${1:-}" = --record ] && rec=1
  mkdir -p "$ess"; stubs=$ess/stubs; mkdir -p "$stubs"
  for t in rustc rustdoc cargo gcc cc clang; do printf '#!/bin/sh\necho "stub $0 called" >> "%s/stubs.log"\nexit 99\n' "$stubs" > "$stubs/$t"; chmod +x "$stubs/$t"; done
  : > "$stubs/stubs.log"
  lib=$(core_lib) || return 1
  # its own caches, made afresh (core's index from the sources, no native interface of another run)
  rm -rf "$ess/cache"; mkdir -p "$ess/cache"
  # shellcheck disable=SC2046
  CORE_CACHE_DIR=$ess/cache PATH=$stubs:$PATH core_check --records $(sed "s|^|$lib/core/src/|" "$root/test/rust/front/core-essential.txt") > "$ess/check.log" 2>&1 ||
    { echo "rust-core essential: FAIL: core-check exited ($ess/check.log)"; st=1; }
  grep -E '^core-check: (core::|total)' "$ess/check.log" > "$ess/summary.txt"
  cat "$ess/summary.txt"
  if grep -q '^core-check: control .*differs, as it must' "$ess/check.log"; then echo "rust-core essential: control: differs, as it must"
  else echo "rust-core essential: FAIL: the crossed control did not differ ($ess/check.log)"; st=1; fi
  calls=$(wc -l < "$stubs/stubs.log")
  [ "$calls" = 0 ] || { echo "rust-core essential: FAIL: $calls calls of a stubbed toolchain ($stubs/stubs.log)"; st=1; }
  if [ $rec = 1 ]; then cp "$ess/summary.txt" "$known"; echo "rust-core essential: recorded $known"
  elif ! diff "$known" "$ess/summary.txt" > "$ess/known.diff"; then
    echo "rust-core essential: FAIL: the summary differs from $known:"; head -20 "$ess/known.diff"; st=1
  else echo "rust-core essential: the summary is test/rust/front/core-essential-known.txt's"; fi
  # K2: the pack rust-c2r-core held to its judge record (test/core/k2/c2r-core-judge.edn): every body equal or in a named class
  ( c2r_core check ) > "$ess/c2r-judge.log" 2>&1 || { echo "rust-core essential: FAIL: c2r-core check ($ess/c2r-judge.log)"; st=1; }
  grep -E '^c2r-core check: [0-9]+ bodies' "$ess/c2r-judge.log"
  return $st
}

# queue 600l (slice 33b, review batch H finding 4): an export's whole-file check, after core_check's export-line: no Clojure
# reader position (`:line N, :column M`, a quoted literal's of the front end) left in FILE; its count on the standard error
# and status 1 when one is
rf_export_positions() {
  local n; n=$(grep -c -E ':line [0-9]+, :column [0-9]+' "$1") || true
  [ "${n:-0}" = 0 ] && return 0
  echo "$2: $n lines of $1 hold a Clojure reader position (:line N, :column M; export-line strips them)" >&2
  return 1
}

# RF12-P6: bin/rust-front core-export: the core bodies of test/rust/front/core-native.txt (a regex of names, then module files)
# built by core-check through the 21 passes and written with their equality to rustc's built MIR (the pack rust-core-built)
# into .tmp/rust-front/core/native-core.edn, which `run-built --native-core` takes (RF_CORE_NATIVE) in place of the record's
# core bodies where equal; about 40 minutes (num/mod.rs), 2.3 GB at GOMEMLIMIT=2000MiB
#   bin/rust-front core-export --rsi [NAME...]
#                                   RUST-90 S4 (C2, doc/rust/FRONTEND-SURVEY.md, "As built: S4's first slice"): the spec from rsi's
#                                   programs (their stems; default the samples' five eval cases) by core_rsi_spec, the bodies into
#                                   .tmp/rust-front/core/native-core-rsi.edn, which `rsi-build --native-core` takes; since 479-2 (a)
#                                   built without debug assertions, as rsi's std is, an entry not equal to rust-core-built's
#                                   (built with them) judged at the instance at the run
#   bin/rust-front core-export --rsi-outside FILE-REGEX [NAME...]
#                                   queue 448: the programs' core defs outside rust-core-built's modules (no oracle) in the module
#                                   files FILE-REGEX matches (`^fmt/|^iter/traits/`), by their keys (CORE_EXPORT_KEYS), each
#                                   entry :judge :instance (judged against the record's instance at the run, as alloc's and
#                                   std's), into native-core-rsi-outside.edn, which `rsi-build --native-core` takes beside core's
core_export() {
  local lib spec=$root/test/rust/front/core-native.txt re files out=$work/core/native-core.edn
  lib=$(core_lib) || return 1
  if [ "${1:-}" = --rsi-outside ]; then
    local fre=${2:?usage: core-export --rsi-outside FILE-REGEX [NAME...]} keys=$work/core/native-core-rsi-outside.keys
    shift 2; out=$work/core/native-core-rsi-outside.edn; : > "$keys"; rm -f "$out"
    CORE_RSI_OUTSIDE=$keys core_rsi_spec "$@" > "$work/core/native-core-rsi-outside.txt" || return 1
    # queue 448b: a vendored module's file (portable-simd's core_simd, outside core/src) keeps its absolute path
    files=$(awk -F'\t' -v re="$fre" '$2 ~ re {print $2}' "$keys" | LC_ALL=C sort -u | sed "\\#^/#! s|^|$lib/core/src/|")
    [ -n "$files" ] || { echo "core-export --rsi-outside: no module file matches $fre" >&2; return 1; }
    awk -F'\t' -v re="$fre" '$2 ~ re {print $1}' "$keys" > "$keys.sel"
    echo "core-export --rsi-outside: $(wc -l < "$keys.sel") keys in $(printf '%s\n' "$files" | wc -l) files"
    # queue 472: the crate-private functions of rust-core-built's modules that the outside bodies call (ub_checks'
    # check_language_ub, maybe_is_aligned_and_not_null, is_valid_allocation_size: assert_unsafe_precondition!'s), whose
    # signatures std's interface lacks, collected with the extra interface files (test/rust/front/core-outside-iface-extra.txt)
    cat "${CORE_IFACE_EXTRA:-$root/test/rust/front/core-iface-extra.txt}" "$root/test/rust/front/core-outside-iface-extra.txt" > "$work/core/native-core-rsi-outside.iface-extra"
    # shellcheck disable=SC2086
    CORE_IFACE_EXTRA=$work/core/native-core-rsi-outside.iface-extra CORE_EXPORT_KEYS=$keys.sel CORE_EXPORT=$out core_check --records $files
    [ -s "$out" ] && echo "core-export: $(grep -c '^(core/body' "$out") bodies in $out ($(grep -c ':judge :instance' "$out") judged at the instance)"
    [ -s "$out" ] && { rf_export_positions "$out" core-export || return 1; }
    return 0
  fi
  local dbg=1
  if [ "${1:-}" = --rsi ]; then
    # 479-2 (a): rsi's bodies built as rsi's std build builds core, without debug assertions (core_check.ae's -main); a body that
    # then differs from rust-core-built's (built with them) is judged at the instance at the run, as --rsi-outside's are
    shift; spec=$work/core/native-core-rsi.txt out=$work/core/native-core-rsi.edn dbg=0
    core_rsi_spec "$@" > "$spec.tmp" || { rm -f "$spec.tmp"; return 1; }
    mv "$spec.tmp" "$spec"
  fi
  re=$(grep -v '^#' "$spec" | head -n 1)
  files=$(grep -v '^#' "$spec" | tail -n +2 | sed "s|^|$lib/core/src/|")
  rm -f "$out"
  # shellcheck disable=SC2086
  CORE_DEBUG_ASSERTIONS=$dbg CORE_ONLY="$re" CORE_EXPORT_NAMES="$re" CORE_EXPORT=$out core_check --records $files
  [ -s "$out" ] && echo "core-export: $(grep -c '^(core/body' "$out") bodies in $out ($(grep -c ':judge :instance' "$out") judged at the instance)" &&
    rf_export_positions "$out" core-export
}

# RUST-90 S4 (C2): the core bodies rsi's programs NAME... (default the eval cell's five samples) instantiate, as a core-export spec:
# each body of the pack rust-front-rsi's records (an Item instance of core: shims are drop-shim-plan's) whose key
# (`ptr-mut_ptr-{impl#0}-cast`) the pack rust-core-built holds (core-check's 37 modules, the only oracle the export's :equal can be
# judged by: RFP51), the regex of their names as core-check prints them (each quoted, \Q..\E), then their module files; the
# defs outside the 37 modules counted on the standard error
core_rsi_spec() {
  local rs od m n names=("$@")
  [ ${#names[@]} -gt 0 ] || names=(intrinsics panics std unwind vectors)
  rs=$(rfr_stage rsi) || return 1
  od=$(core_records_stage) || return 1
  m=$(core_modules) || return 1
  for n in "${names[@]}"; do
    [ -f "$rs/$n/$n.record.edn" ] || { echo "core-export --rsi: no record of $n in the pack rust-front-rsi" >&2; return 1; }
    grep '^(mir/body' "$rs/$n/$n.record.edn" | grep -o ':def-id "DefId([0-9]*:[0-9]* ~ core\[[0-9a-f]*\]::[^)]*)" :phase "[a-z]*" :instance "Item(' |
      sed -E 's/^:def-id "DefId\([0-9]+:[0-9]+ ~ core\[[0-9a-f]+\]::([^)]*)\)".*/\1/'
  done | LC_ALL=C sort -u | awk -F'\t' -v mods="$m" -v outf="${CORE_RSI_OUTSIDE:-}" '
    # each def in the module file of its longest module path (core-check --list'\''s modules.txt: `core::a::b FILE`)
    BEGIN { while ((getline l < mods) > 0) { split(l, a, " "); f = a[2]; sub(/.*\/core\/src\//, "", f); file[a[1]] = f } }
    NR == FNR { k = $1; sub(/^core\./, "", k); sub(/\.1-1-[0-9]+\.built\.after\.mir$/, "", k); name[k] = $2; next }
    { k = $0; gsub(/::/, "-", k)
      if (!(k in name)) { out++
        # queue 448: with CORE_RSI_OUTSIDE, each such key and its module file (by the longest module path) into that file
        if (outf != "") { n = split($0, seg, "::"); p = "core"; best = ""
          for (i = 1; i <= n; i++) { p = p "::" seg[i]; if (p in file) best = file[p] }
          if (best != "") print k "\t" best > outf }
        next }
      re = re (re == "" ? "" : "|") "\\Q" name[k] "\\E"; got++
      n = split($0, seg, "::"); p = "core"; best = ""
      for (i = 1; i <= n; i++) { p = p "::" seg[i]; if (p in file) best = file[p] }
      if (best != "") used[best] = 1 }
    END { print "^(" re ")$"; for (f in used) print f | "LC_ALL=C sort"; close("LC_ALL=C sort")
          printf "core-export --rsi: %d of the programs'\'' core defs in rust-core-built'\''s modules, %d outside them (no oracle: RFP51)\n", got, out > "/dev/stderr" }
  ' "$od/index.tsv" -
}

# RF19: bin/rust-front core-attrs: the codegen attributes of core's functions after expansion (the macro-made ones core's sources
# do not show as items: int_impl!'s and uint_impl!'s methods, the operator impls' macros, cmp's), from the interface pass (no body
# built) over test/rust/front/core-attrs.txt's module files, into .tmp/rust-front/core/core-attrs.edn ({def-path [names]}), which
# rsi-build gives mono (RF_CORE_ATTRS); kept by a key (the list, the copy of core's sources, the front end's expansion, resolution,
# lowering and collection, mono.ae, whose local-attrs names them, and repr/rust's reader under it: review 1111, finding 3) in
# core-attrs.edn.key; light: one process, about 23
# minutes (num/mod.rs 18), 2.3 GB
core_attrs_key() {
  local lib=$1
  { cat "$root/test/rust/front/core-attrs.txt"
    (cd "$lib/core/src" && grep -v '^#' "$root/test/rust/front/core-attrs.txt" | xargs sha256sum)
    (cd "$root" && sha256sum arbace/rust/front/{expand,expand_derive,expand_format,resolve,lower,collect,core_check,mono}.ae \
       arbace/repr/rust.ae $(find arbace/repr/rust -name '*.ae' | LC_ALL=C sort))
    cat "$(records_front)/std-iface.edn" | sha256sum; } | sha256sum | cut -c1-64
}

core_attrs() {
  local lib m fd out=$work/core/core-attrs.edn key
  lib=$(core_lib) || return 1
  m=$(core_modules) || return 1
  fd=$(records_front) || return 1
  key=$(core_attrs_key "$lib")
  if [ -s "$out" ] && [ "$(cat "$out.key" 2>/dev/null)" = "$key" ]; then echo "core-attrs: current ($out)"; return 0; fi
  rm -f "$out" "$out.key"
  (cd "$root" && GOMEMLIMIT=${GOMEMLIMIT:-1800MiB} arbace_tool -m arbace.rust.front.core-check "$lib" --attrs "$fd" "$work/core" "$m" "$out" \
     $(grep -v '^#' "$root/test/rust/front/core-attrs.txt" | sed "s|^|$lib/core/src/|") 2>&1 | grep --line-buffered -v -E '^Reflection warning|recur arg|^Auto-boxing')
  [ -s "$out" ] || { echo "core-attrs: no $out"; return 1; }
  echo "$key" > "$out.key"
}

# RIND9 (a) (doc/rust/FRONTEND-SURVEY.md, "As built: RIND9 (a), alloc's pass"): bin/rust-front alloc-iface: alloc's interface built
# natively crate by crate, on core-check's interface pass (arbace.rust.front.alloc-check): rust-src's library/alloc in place (no
# copy: nothing patched), std's names and std's interface from the pack rust-front-std with every alloc fact taken out, the pass
# writing alloc's facts in the helper's --std-iface shape into .tmp/rust-front/alloc/alloc-iface.edn and comparing them fact by
# fact with the helper's (alloc-iface.edn.report; the summary printed, a negative control beside)
#   bin/rust-front alloc-iface [FILE...]   the pass over every module file of alloc (or FILEs) then the compare: two rounds (the
#                                         second reads every module's first-round facts; ALLOC_IFACE_ROUNDS=1 one), about 50 minutes, 2.3 GB
#   bin/rust-front alloc-iface --list      alloc's module files
#   bin/rust-front alloc-iface --units [--record]
#                                         the unit cases (test/rust/front/alloc_iface_test.ae), light: the pure cases (GOMEMLIMIT
#                                         500MiB), then each module of test/rust/front/alloc-iface-units.txt passed alone and compared
#                                         (GOMEMLIMIT 600MiB, one process a module), the summary lines held to
#                                         test/rust/front/alloc-iface-units-known.txt (--record rewrites it, by hand); a line
#                                         of several files passes the earlier ones first as context, the last compared
alloc_modules() {
  local m=$work/alloc/modules.txt
  mkdir -p "$work/alloc"
  if [ ! -s "$m" ]; then
    (cd "$root" && GOMEMLIMIT=600MiB arbace_tool -m arbace.rust.front.alloc-check --list "$libsrc" > "$m.tmp" 2> "$m.err") || { cat "$m.err" >&2; return 1; }
    grep -E '^alloc(::| )' "$m.tmp" > "$m"; rm -f "$m.tmp"
  fi
  echo "$m"
}

alloc_iface() {
  local m fd rec=0 u=$work/alloc-units st=0 f known=$root/test/rust/front/alloc-iface-units-known.txt filt='^Reflection warning|recur arg|^Auto-boxing'
  rf_libsrc_take || { echo "alloc-iface: no $libsrc (bin/repr-rust src-take)" >&2; return 1; }
  case ${1:-} in
    --list) m=$(alloc_modules) || return 1; cat "$m" ;;
    --units)
      [ "${2:-}" = --record ] && rec=1
      fd=$(records_front) || return 1
      # alloc's index (macros and names from the sources, about 5 minutes) kept in $work/alloc beside the whole pass's (remove it
      # after a change to the reader or the expansion: core-check's index.edn likewise)
      rm -rf "$u"; mkdir -p "$u" "$work/alloc"
      (cd "$root" && GOMEMLIMIT=${ALLOC_UNITS_GOMEMLIMIT:-500MiB} arbace_tool -p "$root/test" -m rust.front.alloc-iface-test "$libsrc" 2>&1 | grep -v -E "$filt") | tee "$u/pure.log"
      grep -q '^alloc-iface units: passed' "$u/pure.log" || st=1
      : > "$u/summary.txt"
      while read -r f; do
        case $f in ''|'#'*) continue ;; esac
        # a line's files: its earlier ones passed first as context (round 52: vec/drain.rs after vec/mod.rs), the last compared
        local fs=() x last
        for x in $f; do fs+=("$libsrc/alloc/src/$x"); last=$x; done
        (cd "$root" && GOMEMLIMIT=${ALLOC_UNITS_MODULE_GOMEMLIMIT:-600MiB} arbace_tool -p "$root/test" -m rust.front.alloc-iface-test "$libsrc" "$fd" "$work/alloc" "${fs[@]}" 2>&1 |
           grep -v -E "$filt") > "$u/module.log"
        cat "$u/module.log"
        grep -q '^alloc-iface units: passed' "$u/module.log" || st=1
        cp "$TMPDIR/alloc-iface-alloc-$(printf '%s' "${last%.rs}" | sed 's|/mod$||; s|/|-|g').report" "$u/" 2>/dev/null || true
        { echo "# $f"; grep -E '^alloc-iface: (round|fns|adts|traits|impls|consts|total)' "$u/module.log" | sed 's/ ([0-9]* s)$//'; } >> "$u/summary.txt"
      done < "$root/test/rust/front/alloc-iface-units.txt"
      if [ $rec = 1 ]; then
        [ $st = 0 ] || { echo "alloc-iface units: not recorded: a case failed"; return 1; }
        cp "$u/summary.txt" "$known"; echo "alloc-iface units: recorded $known"
      elif ! diff "$known" "$u/summary.txt" > "$u/known.diff"; then
        echo "alloc-iface units: FAIL: the modules' summary differs from $known:"; head -20 "$u/known.diff"; st=1
      else echo "alloc-iface units: the modules' summary is test/rust/front/alloc-iface-units-known.txt's"; fi
      return $st ;;
    *)
      m=$(alloc_modules) || return 1
      fd=$(records_front) || return 1
      # shellcheck disable=SC2046
      cd "$root" && GOMEMLIMIT=${GOMEMLIMIT:-1800MiB} arbace_tool -m arbace.rust.front.alloc-check --pass "$libsrc" "$fd" "$work/alloc" "$m" "$work/alloc/alloc-iface.edn" "$@" 2>&1 |
        grep --line-buffered -v -E "$filt" ;;
  esac
}

# RIND9 (a), std (doc/rust/FRONTEND-SURVEY.md, "As built: RIND9 (a), std's pass"; round 54): bin/rust-front std-iface: std's
# interface built natively as alloc's is (arbace.rust.front.alloc-check --crate std), over the linux `sys` (core's cfg: x86_64,
# linux, musl), std's names and std's interface from the pack rust-front-std with every std fact taken out (core's and alloc's
# facts read from it), its facts into .tmp/rust-front/std/std-iface.edn and compared with the helper's (std-iface.edn.report);
# queue 400: std's vendored dependencies libc and hashbrown (library/vendor; their names and facts are none of the helper's) read
# natively first, their module files, index and interface pass (DEPS_IFACE_ROUNDS, default 3; about 20 minutes, libc's 48 files
# and hashbrown's 17) cached in .tmp/rust-front/std/deps/, each file by the key of its inputs beside it (FILE.key, alloc-check's
# deps-key: the pass's sources, std's names and interface, the library, the rounds; queue 600, the host's batch G), so a stale one
# is made again on its own; STD_DEPS=0 leaves them out (std's names as before)
#   bin/rust-front std-iface [FILE...]     the pass over std's module files (or FILEs, a module after the ones it names) and the
#                                         compare of the modules passed (STD_IFACE_ROUNDS, default 2); GOMEMLIMIT 2400MiB
#   bin/rust-front std-iface --list        std's module files
#   bin/rust-front std-iface --deps        queue 400: libc's and hashbrown's names and facts into .tmp/rust-front/std/deps/
#   bin/rust-front std-iface --units [--record]
#                                         the pure unit cases (test/rust/front/alloc_iface_test.ae, alloc's and std's), then each
#                                         line of test/rust/front/std-iface-units.txt passed alone (IFACE_CRATE=std, GOMEMLIMIT
#                                         800MiB, one process a line, its earlier files as context) and compared, the summary
#                                         held to test/rust/front/std-iface-units-known.txt (--record rewrites it, by hand)
std_modules() {
  local m=$work/std/modules.txt
  mkdir -p "$work/std"
  if [ ! -s "$m" ]; then
    (cd "$root" && GOMEMLIMIT=600MiB arbace_tool -m arbace.rust.front.alloc-check --crate std --list "$libsrc" > "$m.tmp" 2> "$m.err") || { cat "$m.err" >&2; return 1; }
    grep -E '^std(::| )' "$m.tmp" > "$m"; rm -f "$m.tmp"
  fi
  echo "$m"
}

std_iface() {
  local m fd filt='^Reflection warning|recur arg|^Auto-boxing'
  rf_libsrc_take || { echo "std-iface: no $libsrc (bin/repr-rust src-take)" >&2; return 1; }
  case ${1:-} in
    --list) m=$(std_modules) || return 1; cat "$m" ;;
    --deps)
      fd=$(records_front) || return 1
      cd "$root" && GOMEMLIMIT=${GOMEMLIMIT:-2400MiB} arbace_tool -m arbace.rust.front.alloc-check --crate std --deps "$libsrc" "$fd" "$work/std" 2>&1 |
        grep --line-buffered -v -E "$filt" ;;
    --units)
      local rec=0 u=$work/std-units st=0 f known=$root/test/rust/front/std-iface-units-known.txt
      [ "${2:-}" = --record ] && rec=1
      fd=$(records_front) || return 1
      rm -rf "$u"; mkdir -p "$u" "$work/std"
      # queue 400: the dependencies' names and facts made first when not cached (about 20 minutes, 2.4 GB), the lines read them
      if [ "${STD_DEPS:-1}" != 0 ]; then
        (cd "$root" && GOMEMLIMIT=${GOMEMLIMIT:-2400MiB} arbace_tool -m arbace.rust.front.alloc-check --crate std --deps "$libsrc" "$fd" "$work/std" 2>&1 |
           grep -v -E "$filt" | grep -E '^(libc|hashbrown)-iface: (libc|hashbrown):') || st=1
      fi
      (cd "$root" && GOMEMLIMIT=${STD_UNITS_GOMEMLIMIT:-500MiB} arbace_tool -p "$root/test" -m rust.front.alloc-iface-test "$libsrc" 2>&1 | grep -v -E "$filt") | tee "$u/pure.log"
      grep -q '^alloc-iface units: passed' "$u/pure.log" || st=1
      : > "$u/summary.txt"
      while read -r f; do
        case $f in ''|'#'*) continue ;; esac
        local fs=() x last
        for x in $f; do fs+=("$libsrc/std/src/$x"); last=$x; done
        (cd "$root" && IFACE_CRATE=std GOMEMLIMIT=${STD_UNITS_MODULE_GOMEMLIMIT:-800MiB} arbace_tool -p "$root/test" -m rust.front.alloc-iface-test "$libsrc" "$fd" "$work/std" "${fs[@]}" 2>&1 |
           grep -v -E "$filt") > "$u/module.log"
        cat "$u/module.log"
        grep -q '^std-iface units: passed' "$u/module.log" || st=1
        { echo "# $f"; grep -E '^std-iface: (round|fns|adts|traits|impls|consts|total)' "$u/module.log" | sed 's/ ([0-9]* s)$//'; } >> "$u/summary.txt"
      done < "$root/test/rust/front/std-iface-units.txt"
      if [ $rec = 1 ]; then
        [ $st = 0 ] || { echo "std-iface units: not recorded: a case failed"; return 1; }
        cp "$u/summary.txt" "$known"; echo "std-iface units: recorded $known"
      elif ! diff "$known" "$u/summary.txt" > "$u/known.diff"; then
        echo "std-iface units: FAIL: the modules' summary differs from $known:"; head -20 "$u/known.diff"; st=1
      else echo "std-iface units: the modules' summary is test/rust/front/std-iface-units-known.txt's"; fi
      return $st ;;
    *)
      m=$(std_modules) || return 1
      fd=$(records_front) || return 1
      cd "$root" && ALLOC_IFACE_ROUNDS=${STD_IFACE_ROUNDS:-2} GOMEMLIMIT=${GOMEMLIMIT:-2400MiB} arbace_tool -m arbace.rust.front.alloc-check --crate std --pass "$libsrc" "$fd" "$work/std" "$m" "$work/std/std-iface.edn" "$@" 2>&1 |
        grep --line-buffered -v -E "$filt" ;;
  esac
}

# queue 443 (RUST-90 S4, C2, doc/rust/FRONTEND-SURVEY.md, "As built: S4's alloc and std bodies"): bin/rust-front lib-export --rsi
# CRATE [NAME...]: the bodies of CRATE (alloc or std) that rsi's programs NAME... (default the eval cell's five samples) instantiate
# (each record's Item instance of the crate, its def's key `boxed-{impl#0}-new`), built by the front end on the crate's native
# interface (arbace.rust.front.alloc-check --export: the interface pass over every module file first, cached in
# .tmp/rust-front/CRATE/native-iface.edn) and written as core-export's entries (:judge :instance) into
# .tmp/rust-front/CRATE/native-CRATE-rsi.edn (and .tsv: a line a key, built or refused and why; the sample std.rs's own items,
# crate 0 named std, are not the library's), which `rsi-build --native-core`
# takes beside core's; no built-MIR oracle of alloc or std: each instance is judged against the record's body at the run
lib_rsi_keys() {
  local c=$1 rs n names
  shift; names=("$@")
  [ ${#names[@]} -gt 0 ] || names=(intrinsics panics std unwind vectors)
  rs=$(rfr_stage rsi) || return 1
  for n in "${names[@]}"; do
    [ -f "$rs/$n/$n.record.edn" ] || { echo "lib-export --rsi: no record of $n in the pack rust-front-rsi" >&2; return 1; }
    grep '^(mir/body' "$rs/$n/$n.record.edn" | grep -o ":def-id \"DefId([1-9][0-9]*:[0-9]* ~ $c\[[0-9a-f]*\]::[^)]*)\" :phase \"[a-z]*\" :instance \"Item(" |
      sed -E "s/^:def-id \"DefId\([0-9]+:[0-9]+ ~ $c\[[0-9a-f]+\]::([^)]*)\)\".*/\1/"
  done | sed 's/::/-/g' | LC_ALL=C sort -u
}

# queue 561 (C6 L3): the backtrace crates in their dependencies' order (core-check's backtrace-crates), up to and including $1,
# comma-separated: DEPS_BACKTRACE's value for a step on that crate
bt_upto() {
  local o="" x
  for x in adler2 memchr rustc_demangle miniz_oxide object gimli addr2line; do o=$o${o:+,}$x; [ "$x" = "$1" ] && break; done
  echo "$o"
}

# C6 (doc/rust/FRONTEND-SURVEY.md, "As built: C6's first slice"): `lib-export --keys KEYS CRATE OUT` exports the bodies of KEYS (a
# key a line, body-key's: bin/rust-front lib-unit keys) into OUT in place of the records' instances, the same build
lib_export() {
  local c m fd keys out kf="" filt='^Reflection warning|recur arg|^Auto-boxing'
  if [ "${1:-}" = --keys ]; then kf=$2; c=${3:-}; out=${4:-}; [ -s "$kf" ] && [ -n "$out" ] || { echo "usage: bin/rust-front lib-export --keys KEYS alloc|std OUT" >&2; return 2; }
    kf=$(cd "$(dirname "$kf")" && pwd)/$(basename "$kf"); mkdir -p "$(dirname "$out")"; out=$(cd "$(dirname "$out")" && pwd)/$(basename "$out"); shift 4
  else
  [ "${1:-}" = --rsi ] || { echo "usage: bin/rust-front lib-export --rsi alloc|std [NAME...] | --keys KEYS alloc|std OUT" >&2; return 2; }
  c=${2:-}; shift 2 || true
  fi
  case $c in
    alloc) m=$(alloc_modules) || return 1 ;;
    std) m=$(std_modules) || return 1 ;;
    # queue 561 (C6 L3): a backtrace crate, over std's deps' caches (its module list there; the deps read up to it)
    adler2|memchr|rustc_demangle|miniz_oxide|object|gimli|addr2line)
      m=$work/std/deps/$c-modules.edn; export DEPS_BACKTRACE=${DEPS_BACKTRACE:-$(bt_upto "$c")} ;;
    # queue 600 (slice 21): hashbrown, std's vendored map, over std's deps' caches as a backtrace crate (its pass is read
    # without DEPS_BACKTRACE): eval/std.rs' HashMap instances' 21 defines of hashbrown's unit
    hashbrown) m=$work/std/deps/$c-modules.edn ;;
    # queue 600 (slice 23): and libc, likewise (abort.rs' musl siginfo_t::si_addr; the wanted CLOCK_MONOTONIC and {impl#86}::default)
    libc) m=$work/std/deps/$c-modules.edn ;;
    # (and panic_abort, its pass read only when DEPS_BACKTRACE names it)
    panic_abort) m=$work/std/deps/$c-modules.edn; export DEPS_BACKTRACE=${DEPS_BACKTRACE:-panic_abort} ;;
    # (queue 600, Decision 600-11 (b): panic_unwind likewise, the panic runtime std links)
    panic_unwind) m=$work/std/deps/$c-modules.edn; export DEPS_BACKTRACE=${DEPS_BACKTRACE:-panic_unwind} ;;
    *) echo "lib-export: alloc, std, hashbrown, libc or a backtrace crate, not '$c'" >&2; return 2 ;;
  esac
  fd=$(records_front) || return 1
  if [ -n "$kf" ]; then keys=$kf
  else
  keys=$work/$c/rsi-keys.txt out=$work/$c/native-$c-rsi.edn
  lib_rsi_keys "$c" "$@" > "$keys.tmp" || { rm -f "$keys.tmp"; return 1; }
  mv "$keys.tmp" "$keys"
  fi
  # queue 600c (slice 30c): the earlier export's opaque types' hidden types (its bodies' :opaques), kept beside it, for build's
  # needs-drop? of another module's opaque type (LIB_EXPORT_OPAQUES): ElaborateDrops reveals them, as rustc's post-analysis env
  if [ -s "$out" ]; then grep ':opaques ' "$out" > "$out.opaques" || true; fi
  [ -s "$out.opaques" ] && export LIB_EXPORT_OPAQUES=${LIB_EXPORT_OPAQUES:+$LIB_EXPORT_OPAQUES:}$out.opaques
  # queue 600g (slice 42g): and the other crates' exports beside it (native-CRATE-items.edn), their opaque types an
  # [:ext-opaque] of this crate's bodies may name: std's Context::find_frames moves out of addr2line's
  # find_frames::{opaque#0}, whose hidden type (LoopingLookup over find_function_or_location's and dwarf_and_unit's) needs no
  # drop, so rustc's move data has no path for it and ElaborateDrops no flag; unrevealed, ours made one
  # queue 600g: and their non-generic functions' signatures (LIB_EXPORT_SIGS), for a callee no interface lists: core's x86
  # intrinsics, which the helper's std-iface leaves out with core::arch (memchr's movemask: `_mm_movemask_epi8(self) as u32`)
  local od of; od=$(dirname "$out"); unset LIB_EXPORT_SIGS
  for of in "$od"/native-*-items.edn; do
    [ -s "$of" ] && [ "$of" != "$out" ] || continue
    export LIB_EXPORT_SIGS=${LIB_EXPORT_SIGS:+$LIB_EXPORT_SIGS:}$of
    grep -a ':opaques ' "$of" > "$out.opaques-$(basename "$of" .edn)" 2>/dev/null || true
    if [ -s "$out.opaques-$(basename "$of" .edn)" ]; then export LIB_EXPORT_OPAQUES=${LIB_EXPORT_OPAQUES:+$LIB_EXPORT_OPAQUES:}$out.opaques-$(basename "$of" .edn)
    else rm -f "$out.opaques-$(basename "$of" .edn)"; fi
  done
  rm -f "$out"
  # queue 443: core's traits' associated constants the bodies name, from core's own sources (std's interface writes none)
  # (queue 600e, 600e-87: and iter/traits/marker.rs', InPlaceIterable's MERGE_BY and EXPAND_BY: alloc's in_place_collect from_iter's
  # `const { .. I::MERGE_BY, I::EXPAND_BY .. }`, through InPlaceCollect's supertrait, the interface listing them without a type)
  LIB_CORE_DIR=$(core_lib) || return 1; core_modules > /dev/null || return 1
  [ -f "$work/core/index.edn" ] || { echo "lib-export: no core index ($work/core/index.edn: bin/rust-front core-attrs or core-check makes it)" >&2; return 1; }
  export LIB_CORE_DIR LIB_CORE_CACHE=$work/core LIB_CORE_CONSTS=${LIB_CORE_CONSTS:-mem/mod.rs iter/traits/marker.rs}
  local cache=$work/$c; [ "$m" = "$work/std/deps/$c-modules.edn" ] && cache=$work/std
  cd "$root" && ALLOC_IFACE_ROUNDS=${LIB_IFACE_ROUNDS:-2} GOMEMLIMIT=$(rf_gomemlimit "${LIB_UNIT_GOMEMLIMIT:-}" "${GOMEMLIMIT:-2000MiB}") GOGC=$(rf_gogc "${LIB_UNIT_GOGC:-}") arbace_tool -m arbace.rust.front.alloc-check --crate "$c" --export "$libsrc" "$fd" "$cache" "$m" "$out" "$keys" 2>&1 |
    grep --line-buffered -v -E "$filt"
  [ -s "$out" ] && echo "lib-export: $(grep -c '^(core/body' "$out") bodies of $c in $out" &&
    rf_export_positions "$out" lib-export
}

# core_pass_cache MODULES-FILE [DIR]: core-check's pass cache (CORE_PASS_CACHE, queue 600g) by its key: DIR/pass-KEY.edn, KEY over
# the front's code, core's module files and their list, the helper's interface and names, core's index, the extras' lists and the
# settings, no export key among them. bin/rust-front's lib-unit export core and c2r_core's export
core_pass_cache() {
  local fd cd=${CORE_CACHE_DIR:-$work/core} k m=$1 dir=${2:-${CORE_CACHE_DIR:-$work/core}}
  fd=$(records_front) || return 1
  k=$( { (cd "$root" && find arbace/rust arbace/repr/rust arbace/repr/rust.ae -name '*.ae' | LC_ALL=C sort | xargs sha256sum)
         cut -d' ' -f2 "$m" | xargs cat | sha256sum; sha256sum < "$m"
         for f in "$fd/std-iface.edn" "$fd/std-names.edn" "$cd/index.edn" "$root/${CORE_IFACE_EXTRA:-}" "$root/test/rust/front/core-iface-extra.txt"; do
           [ -f "$f" ] && sha256sum < "$f"; done
         echo "pass cache 2: the interface over every module file but stdarch's AVX-512 and AMX ones"
         env | grep -E '^CORE_(IFACE|IFACE_FILES|IFACE_EXTRA|DEBUG_ASSERTIONS)=' | LC_ALL=C sort; } | sha256sum | cut -c1-24)
  echo "$dir/pass-$k.edn"
}

# K2 (doc/core/SPEC.md §15.5, K2-Q2 (a)): c2r's closed vocabulary of core (test/core/k2/c2r-core-keys.txt: the integer types'
# wrapping and unchecked methods, the raw pointers' methods, ptr's read and write, to_bits and from_bits, Range's iteration, the
# slice and array index by a range, CStr::as_ptr, the panic paths) exported once from core's sources by core-check's module run
# at the keys (CORE_EXPORT_KEYS, as `lib-unit export core`: without debug assertions, a body inside rust-core-built's modules
# :equal against rustc's built MIR there, one outside :judge :instance), into $work/c2r-core/c2r-core.edn; the pass cache
# (CORE_PASS_CACHE) kept in $work/c2r-core, keyed as lib-unit's. Packed as rust-c2r-core (test/rust/records/rust-c2r-core.*),
# read at check time with no record and no rustc (`c2r-core stage`: the file's path, its digest checked against the pin; the
# probes' RF_CORE_NATIVE).
#   c2r_core export | pack | stage
c2r_core() {
  local d=$work/c2r-core keys=$root/test/core/k2/c2r-core-keys.txt out m lib files pin=$root/test/rust/records/rust-c2r-core.sha256
  local filt='^Reflection warning|recur arg|^Auto-boxing' opin=$root/test/rust/records/rust-c2r-core-built.sha256
  local judge=$root/test/core/k2/c2r-core-judge.edn
  # C2R_CORE_DEBUG=1: the export with debug assertions on (rust-core-built's setting, rustc's default at -C opt-level=0), its own
  # directory and pass cache: the evidence run for the bodies that differ by the setting, never packed
  if [ "${C2R_CORE_DEBUG:-}" = 1 ]; then d=$work/c2r-core-debug; export CORE_DEBUG_ASSERTIONS=1; fi
  out=$d/c2r-core.edn; mkdir -p "$d"
  case ${1:-} in
    oracle)
      # the oracle tier, by hand with rustc 1.99.1 (the helper as rustc, as core-oracle): core's built MIR at the export's
      # setting, core_flags and -C debug-assertions=off (neither cfg(debug_assertions) nor cfg(ub_checks): the sysroot's core,
      # built in release), every body of the module files owning a key, packed as rust-c2r-core-built (index.tsv and bodies/,
      # rust-core-built's layout); the export then judges every body against it (CORE_ORACLE_DIR)
      local o=$d/oracle od=$d/oracle-pack mf
      lib=$(core_lib) || return 1
      [ -x "$helper" ] || { echo "c2r-core oracle: no helper (bin/repr-rust helper; rustc 1.99.1, the oracle tier)" >&2; return 1; }
      grep -v '^#' "$keys" | sed '/^$/d' > "$d/keys.txt"
      rm -rf "$o"; mkdir -p "$o/mir"
      # shellcheck disable=SC2086
      (cd "$o" && RUSTC_BOOTSTRAP=1 "$helper" rustc -- $core_flags -C debug-assertions=off -o core.rmeta "--remap-path-prefix=$lib=library" \
         -Zdump-mir-dir=mir "$lib/core/src/lib.rs" > rustc.log 2>&1) || { echo "c2r-core oracle: rustc failed ($o/rustc.log)" >&2; return 1; }
      (cd "$o/mir" && for f in *; do printf '%s\t' "$f"; head -1 "$f" | sed 's/^\/\/ MIR for `\(.*\)` after built$/\1/'; done) > "$o/index.tsv"
      rm -rf "$od"; mkdir -p "$od/rust-c2r-core-built/bodies"
      # each key's body file and the bodies nested in it (precondition_check, runtime): the file names' key prefixes
      sed 's/^/core./' "$d/keys.txt" > "$od/prefixes"
      awk -F'\t' 'NR==FNR {pre[NR]=$0; n=NR; next} {for (i=1; i<=n; i++) if (index($1, pre[i] ".") == 1 || index($1, pre[i] "-") == 1) {print; break}}' \
        "$od/prefixes" "$o/index.tsv" > "$od/rust-c2r-core-built/index.tsv"
      awk -F'\t' '{print $1}' "$od/rust-c2r-core-built/index.tsv" | while read -r mf; do printf '//// %s\n' "$mf"; cat "$o/mir/$mf"; done \
        > "$od/rust-c2r-core-built/bodies/c2r.mir"
      (cd "$od/rust-c2r-core-built" && find . -type f -printf '%P\n' | LC_ALL=C sort | awk -v k="$(c2r_oracle_key)" '{print $0 "\t" k}') > "$od/ids"
      . "$root/test/oracle-records/oracle.bash"
      oracle_make "$opin" "$od" "$od/ids" "bin/rust-front c2r-core oracle" rustc ;;
    check)
      # at check time, no rustc: every key of the pack classed in the judge record (test/core/k2/c2r-core-judge.edn), each
      # class agreeing with the pack's entry (:equal true only for :equal; every other a named non-pass), none unclassed
      local f ou; f=$(C2R_CORE_DEBUG='' c2r_core stage) || return 1
      . "$root/test/oracle-records/oracle.bash"
      # the judge's oracle: rust-c2r-core-built when pinned, else rust-core-built (core_records_stage)
      if [ -f "$opin" ]; then ou=$(oracle_unpack "$opin")/rust-c2r-core-built || return 1; else ou=$(core_records_stage) || return 1; fi
      cd "$root" && { arbace_tool -m arbace.rust.front.c2r-judge "$f" "$judge" "$ou/index.tsv" 2>&1; echo "exit $?" > "$d/check.status"; } | grep -v -E "$filt"
      [ "$(cat "$d/check.status")" = "exit 0" ] ;;
    export)
      m=$(core_modules) || return 1; lib=$(core_lib) || return 1
      export CORE_IFACE_EXTRA=${CORE_IFACE_EXTRA:-test/rust/front/lib-unit-iface-extra.txt}
      # the judge: rust-c2r-core-built (rustc's built MIR at the export's setting, every key) when pinned, else rust-core-built
      if [ -f "$opin" ] && [ "${C2R_CORE_DEBUG:-}" != 1 ]; then
        . "$root/test/oracle-records/oracle.bash"
        local ou; ou=$(oracle_unpack "$opin") || return 1; export CORE_ORACLE_DIR=$ou/rust-c2r-core-built
      fi
      grep -v '^#' "$keys" | sed '/^$/d' > "$d/keys.txt"
      files=$(cd "$root" && arbace_tool -e "(require '[arbace.rust.front.alloc-check :as a] '[arbace.string :as str])
        (let [ms (a/read-modules \"$m\") by (into {} (for [x ms] [(:path x) (:file x)]))
              ks (for [l (str/split-lines (slurp \"$d/keys.txt\")) :when (seq l)] (str \"core::\" (str/replace l \"-\" \"::\")))]
          (doseq [f (sort (distinct (keep #(get by (a/owner (map :path ms) %)) ks)))] (println f)))" 2>&1 | grep -v -E "$filt")
      [ -n "$files" ] || { echo "c2r-core export: no module file owns the keys" >&2; return 1; }
      echo "c2r-core export: $(wc -l < "$d/keys.txt") keys in $(printf '%s\n' "$files" | wc -l) module files"
      if [ "${CORE_PASS_CACHE:-}" != none ]; then CORE_PASS_CACHE=${CORE_PASS_CACHE:-$(core_pass_cache "$m" "$d")} || return 1; export CORE_PASS_CACHE
        echo "c2r-core export: the pass cache $([ -s "$CORE_PASS_CACHE" ] && echo kept || echo "made by this run (about 30 minutes, 80 on a loaded host)"), $CORE_PASS_CACHE"; else unset CORE_PASS_CACHE; fi
      rm -f "$out.new"
      # shellcheck disable=SC2086
      CORE_EXPORT_KEYS=$d/keys.txt CORE_EXPORT=$out.new core_check --records $files > "$d/export.log"
      grep -E '^core-check: (the |export|total)|refused' "$d/export.log" | tail -20
      [ -s "$out.new" ] || { echo "c2r-core export: no body exported ($d/export.log)" >&2; return 1; }
      rf_export_positions "$out.new" "c2r-core export" || return 1
      mv "$out.new" "$out"
      echo "c2r-core export: $(grep -c '^(core/body' "$out") bodies in $out ($(grep -c ':equal true' "$out") equal to rustc's built MIR)" ;;
    pack)
      [ -s "$out" ] || { echo "c2r-core pack: no $out (bin/rust-front c2r-core export)" >&2; return 1; }
      . "$root/test/oracle-records/oracle.bash"
      rm -rf "$d/pack"; mkdir -p "$d/pack/rust-c2r-core"
      cp "$out" "$d/pack/rust-c2r-core/c2r-core.edn"; cp "$d/keys.txt" "$d/pack/rust-c2r-core/keys.txt"
      printf 'c2r-core.edn\t%s\nkeys.txt\t%s\n' "$(c2r_core_key)" "$(c2r_core_key)" > "$d/pack/ids"
      oracle_make "$pin" "$d/pack" "$d/pack/ids" "bin/rust-front c2r-core export; bin/rust-front c2r-core pack" none ;;
    stage)
      . "$root/test/oracle-records/oracle.bash"
      local man got u
      [ -f "$pin" ] || { echo "c2r-core: no pin $pin (bin/rust-front c2r-core export, pack)" >&2; return 1; }
      man=$(oracle_manifest "$pin")
      got=$(awk -F'\t' '!/^#/ && $1 == "c2r-core.edn" {print $2; exit}' "$man")
      [ "$got" = "$(c2r_core_key)" ] || { echo "c2r-core: STALE: rust-c2r-core (the key list or core's copy changed since the pack)" >&2; return 1; }
      u=$(oracle_unpack "$pin") || return 1
      echo "$u/rust-c2r-core/c2r-core.edn" ;;
    *) echo "usage: bin/rust-front c2r-core export|pack|stage|check|oracle" >&2; return 2 ;;
  esac
}
# rust-c2r-core-built's key: the key list, core's copy, the helper, the flags with the setting
c2r_oracle_key() {
  local lib; lib=$(core_lib) || return 1
  { grep -v '^#' "$root/test/core/k2/c2r-core-keys.txt" | sed '/^$/d'; (cd "$lib/core" && find . -type f -name '*.rs' -print0 | LC_ALL=C sort -z | xargs -0 sha256sum)
    rfr_helper_hash; echo "$core_flags -C debug-assertions=off"; } | sha256sum | cut -c1-64
}
# the pack's key: the key list, core's copy (the pinned rust-src's sources, as core_records' key reads them) and rust-core-built's pin
c2r_core_key() {
  { grep -v '^#' "$root/test/core/k2/c2r-core-keys.txt" | sed '/^$/d'; cat "$root/tools/rsdump/apks.sha256" "$core_pin"; } | sha256sum | cut -c1-64
}
