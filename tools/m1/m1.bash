#!/bin/bash
# The core plan's M1 (doc/core/PLAN.md §3; queue 750, feeds CRS20): each crop's essential corpus lowered onto the core, per test
# the source's bytes, the crop's own lowered representation's, the core's as text and as .aeb, and the operations by dialect
# (test/core/m1.ae, namespace core.m1). A measurement: nothing here is a check or a gate step.
#
#   tools/m1/m1.bash list CROP      CROP's essential corpus as core.m1's list, .tmp/m1/CROP.list (making its inputs where the
#                                    crop's tools make them: Scheme's dumps, OCaml's Lambda, C's node programs, Java's units)
#   tools/m1/m1.bash measure CROP   the list measured, .tmp/m1/CROP.tsv (log .tmp/m1/CROP.log)
#   tools/m1/m1.bash table [CROP...] the tables (markdown) of the measured crops
#
# The crops and their essential corpora:
#   c        test/c/essential-check.txt, built and raised as bin/core-kernel flat does (arbace.kernel.flat units): the source,
#            the node program, the flat unit split as arbace.kernel.units splits it (core.m1's c-judge: split, linked, read
#            back, encoded and decoded the same; not lowered back per unit, judge-program's minutes a program with its libc)
#   scheme   test/scheme/essential-check.txt, si's dumps as bin/core-kernel scheme --corpus check --only makes them (needs
#            .tmp/si/si-light and psyntax.pp.ss, bin/si light): the program, its dump
#   wasm     test/wasm/essential-wast.txt: the script, repr/wasm's items of its modules (a test its script's modules)
#   ocaml    test/ocaml/essential-check.txt's plain run programs, typed as bin/core-kernel ocaml types them (M1_OI, bin/oi
#            stdlib's .tmp/oi): the .ml, its Lambda
#   python   test/python/essential-aot.txt, pyi's IR as bin/core-kernel python writes it (M1_PY_IR): the .py, its IR
#   haskell  test/haskell/hsi/essential.txt, the pack haskell-stg-progs (M1_HS_PROGS): each module's .hs, its STG
#   go       test/goi/essential.txt's programs with Go forms (M1_GO_FORMS, repr/go's linux-test :full forms; an errorcheck
#            test lowers nothing): the package's files, its forms
#   clojure  bin/core-kernel clojure-sample's namespaces (CR9's corpus; Clojure's essential suite is not lowered by any core
#            tool): the namespace's files, no own representation (the core lowers the namespace from its forms)
#   java     test/java/essential.txt at java-check's level core (bin/java-check --levels core --essential), each test's core
#            units as ARBACE_CORE_UNITS writes them: the test's .java, its committed Java forms (test/java/forms/ID)
#
# Light: stage 0, GOMAXPROCS 4 (M1_GOMAXPROCS), one crop at a time.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd); export root
main=$(cd "$(git -C "$root" rev-parse --path-format=absolute --git-common-dir)/.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
. "$root/bin/lib/host.bash"
export GOMAXPROCS=${M1_GOMAXPROCS:-4}
m=$root/.tmp/m1
mkdir -p "$m"

ids() { grep -v '^#' "$1" | sed 's/[[:space:]]*$//' | grep .; }   # whole lines: C's ids hold blanks

list_python() {
  local ir=${M1_PY_IR:-$root/.tmp/core-kernel/python/ir} t f
  for t in $(ids "$root/test/python/essential-aot.txt"); do
    f=$ir/$(echo "$t" | tr / _).ir
    [ -f "$f" ] || { echo "m1 python: no IR $f (bin/core-kernel python)" >&2; continue; }
    printf 'python\t%s\t%s\t%s\t%s\n' "$t" "$root/test/python/$t" "$f" "$f"
  done
}

list_wasm() {
  local t=${M1_WASM_TREE:-$(ls -d "$main"/.tmp/wasm/tree/testsuite-* | head -1)} s
  for s in $(ids "$root/test/wasm/essential-wast.txt"); do printf 'wasm\t%s\t%s\t=items\t%s\n' "$s" "$t/$s" "$t/$s"; done
}

list_haskell() {
  local p=${M1_HS_PROGS:-$(ls -d "$main"/.tmp/oracle-packs/unpacked/*/haskell-stg-progs | head -1)}
  local tt=${M1_HS_TESTS:-$main/.tmp/hsi/ghc-9.14.1/testsuite/tests} id dir mainf mm mod src
  for id in $(ids "$root/test/haskell/hsi/essential.txt"); do
    case $id in
      samples/*|synthetic/*) dir=$root/test/haskell/eval/$(dirname "$id"); mainf=$dir/$(basename "$id").hs ;;
      testsuite/*) dir=$tt/$(dirname "${id#testsuite/}"); mainf=$dir/$(basename "$id").hs ;;
      *) echo "m1 haskell: no source for $id" >&2; continue ;;
    esac
    for mm in "$p/$id"/stg/*.stg.ae; do
      mod=$(basename "$mm" .stg.ae)
      if [ "$mod" = Main ]; then src=$mainf; else src=$dir/$(echo "$mod" | tr . /).hs; [ -f "$src" ] || src=-; fi
      printf 'haskell\t%s\t%s\t%s\t%s\n' "$id" "$src" "$mm" "$mm"
    done
  done
}

list_go() {
  local f=${M1_GO_FORMS:-$root/.tmp/repr-go/forms/linux-test-full} gt=${M1_GO_TEST:-${ARBACE_GOROOT:-/root/tamago-go}/test}
  local t b o d x s
  for t in $(ids "$root/test/goi/essential.txt"); do
    b=${t%.go}; [ -f "$f/go/test/$b.ae" ] || continue
    o=$f/go/test/$b.ae; [ -d "$f/go/test/$b" ] && o=$o:$f/go/test/$b
    d=$(dirname "$gt/$t"); s=
    for x in $(grep -o ':files \[[^]]*\]' "$f/go/test/$b.ae" | grep -o '"[^"]*"' | tr -d '"'); do s=$s${s:+:}$d/$x; done
    printf 'go\t%s\t%s\t%s\t%s\t%s\n' "$b" "${s:--}" "$o" "$f" "$f/go/test/$b.ae"
  done
}

list_clojure() {
  local n f l
  for n in $(sed -n 's/^\[ \$# -gt 0 \] || set -- //p' "$root/bin/lib/core/clojure-sample"); do
    if [ "${n#cr9.}" != "$n" ]; then
      printf 'clojure\t%s\t%s\t-\t%s\n' "$n" "$root/test/core/clojure/cr9/$(echo "${n#cr9.}" | tr .- /_).ae" "$root/test/core/clojure"
    else
      f=$root/arbace/$(echo "${n#arbace.}" | tr .- /_).ae
      # the files the namespace loads (CR9-48) count with it
      for l in $(sed -n 's/^(load "\([^"]*\)")$/\1/p' "$f"); do f=$f:$(dirname "$f")/$l.ae; done
      printf 'clojure\t%s\t%s\t-\t\n' "$n" "$f"
    fi
  done
}

list_scheme() {
  local d=$root/.tmp/core-kernel/scheme/check id f p
  ids "$root/test/scheme/essential-check.txt" > "$m/scheme-ids.txt"
  if [ -z "${M1_KEEP:-}" ]; then "$root/bin/core-kernel" scheme --corpus check --only "$m/scheme-ids.txt" > "$m/scheme-dumps.log" 2>&1; fi
  while IFS=$'\t' read -r id f; do
    p=$(awk -F'\t' -v i="$id" '$1 == i { print $2 "/" $3 }' "$d/list.tsv")
    printf 'scheme\t%s\t%s\t%s\t%s\n' "$id" "$p" "$f" "$f"
  done < "$d/dumps.list"
  awk -F'\t' '{ print "m1 scheme: no dump " $1 ": " $3 }' "$d/no-dump.tsv" >&2
}

list_ocaml() {
  local oi=${M1_OI:-$root/.tmp/oi} tests=${M1_OCAML_TESTS:-$main/.tmp/repr-ocaml/ocaml-5.5.0/testsuite/tests}
  local w=$m/ocaml id l kind flags incs args env base u d exe
  exe=$(arbace_host_exe) || return 1
  rm -rf "${w:?}"; mkdir -p "$w/src"; : > "$w/nodump.tsv"
  for id in $(ids "$root/test/ocaml/essential-check.txt"); do
    l=$(awk -F'\t' -v t="$id" '$1 == t' "$oi/corpus.tsv" | head -1)
    IFS=$'\t' read -r _ kind flags incs args env <<< "$l"
    # as bin/core-kernel ocaml: the plain run programs only
    if [ "$kind" != run ] || [ -n "$flags$incs$args$env" ]; then printf '%s\tnot-plain\t%s\n' "$id" "$(cut -f2- <<< "$l" | tr '\t' ' ')" >> "$w/nodump.tsv"; continue; fi
    base=$(basename "$id"); u=$(echo "${base:0:1}" | tr a-z A-Z)${base:1}; d=$w/src/$id
    mkdir -p "$d"; cp "$tests/$id.ml" "$d/" || { printf '%s\tno-source\n' "$id" >> "$w/nodump.tsv"; continue; }
    if (cd "$d" && ARBACE_PATH=$root GOMEMLIMIT=1500MiB GOMAXPROCS=2 timeout "${OI_TYPER_TIMEOUT:-240}" \
          "$exe" -m arbace.repr.ocaml.typer lambda --simplify --stdlib "$oi/stdlib-native-build" --file "$base.ml" "$base.ml" > "$u.ae" 2> typer.err) \
       && [ -s "$d/$u.ae" ] && ! grep -q '^(ocaml/error' "$d/$u.ae"; then
      printf 'ocaml\t%s\t%s\t%s\t%s\n' "$id" "$tests/$id.ml" "$d/$u.ae" "$d/$u.ae"
    else
      printf '%s\tno-dump\t%s\n' "$id" "$(head -c 160 "$d/$u.ae" "$d/typer.err" 2> /dev/null | grep -v '^==>' | tr '\t\n' '  ')" >> "$w/nodump.tsv"
    fi
  done
  awk -F'\t' '{ print "m1 ocaml: no Lambda " $1 ": " $2 " " $3 }' "$w/nodump.tsv" >&2
}

list_c() {
  local cw=$m/c corpora id d modcache gccroot gowhim roots i l r ids
  corpora=$(ids "$root/test/c/essential-check.txt" | cut -d/ -f1 | sort -u | paste -sd,)
  ids "$root/test/c/essential-check.txt" > "$m/c-ids.txt"
  export REPR_ASM_TABLE=${REPR_ASM_TABLE:-$root/asm/amd64/table.edn}
  # as bin/core-kernel's c_list
  . "$root/bin/lib/repr-c/gcc-pin.bash"; gcc_pin_path
  . "$root/test/oracle-records/oracle.bash"
  . "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot || return 1
  . "$root/bin/lib/crops/musl-hold.bash"; ci_musl_hold || return 1
  . "$root/bin/lib/crops/gowhim.bash"; gowhim=$(gowhim_dir) || return 1
  modcache=$(GOFLAGS= "${ARBACE_GOROOT:-/root/tamago-go}/bin/go" env GOMODCACHE)
  gccroot=$("$root/bin/repr-c" gcc-tests) || return 1
  roots="{:gomodcache \"$modcache\" :go-whim \"$gowhim\" :gcc-15.2.0 \"$gccroot\" :checkout \"$root\"}"
  rm -rf "${cw:?}"; mkdir -p "$cw"; : > "$cw/list.tsv"
  IFS=, read -r -a ids <<< "$corpora"
  REPR_C_ONLY= arbace_tool -m arbace.repr.c.ppcheck lists "$cw" "$roots" "${ids[@]}" > "$cw/lists.log" 2>&1 || { cat "$cw/lists.log" >&2; return 1; }
  for id in "${ids[@]}"; do
    d=$cw/$id
    awk -F'\t' -v c="$id" -v b="$(cat "$d/base.txt")" -v only="$m/c-ids.txt" '
      BEGIN { while ((getline l < only) > 0) want[l] = 1 }
      { i = c "/" $1; if (!(i in want)) next; print i "\t" b "\t" $2 "\t" $3 "\t" $4 }' "$d/gcc.list" >> "$cw/list.tsv"
  done
  (GOMEMLIMIT=3GiB arbace_tool -p "$root/test" -m arbace.kernel.flat units "$root" "$cw" "$cw/list.tsv" 2) > "$cw/units.log" 2>&1
  grep -v 'Reflection warning\|Auto-boxing\|recur arg' "$cw/units.log" | tail -1 >&2
  awk -F'\t' '$2 != "ok" { print "m1 c: not raised " $1 ": " $2 }' "$cw/units.tsv" >&2
  awk -F'\t' '$2 == "ok" { print $1 }' "$cw/units.tsv" | while read -r i; do
    l=$(awk -F'\t' -v i="$i" '$1 == i' "$cw/list.tsv")
    r=$(cut -f5 <<< "$l"); case $r in /*) ;; *) r=$(cut -f2 <<< "$l")/$r ;; esac   # gcc's tests: an absolute path
    printf 'c\t%s\t%s\t%s\t%s\n' "$i" "$r" "$cw/nodes/$i.nodes" "$cw/nodes/$i.core"
  done
}

list_java() {
  local u=$m/java-units exe id src f first t
  exe=$(arbace_host_exe) || return 1
  if [ -z "${M1_KEEP:-}" ]; then
    rm -rf "${u:?}"; mkdir -p "$u"
    # the run executable: stage 0, each test's units into its own directory (the test's id from -Dtest.classes)
    cat > "$m/java-exe" <<EOF
#!/bin/bash
id=unknown
for a in "\$@"; do case \$a in -Dtest.classes=*) id=\$(basename "\${a#-Dtest.classes=}") ;; esac; done
mkdir -p "$u/\$id"; export ARBACE_CORE_UNITS=$u/\$id
exec "$exe" "\$@"
EOF
    chmod +x "$m/java-exe"
    JAVA_CHECK_EXE=$m/java-exe "$root/bin/java-check" --levels core --essential --jobs "${M1_JOBS:-3}" > "$m/java-check.log" 2>&1
    tail -3 "$m/java-check.log" >&2
  fi
  grep -v '^#' "$root/test/java/essential.txt" | while read -r id t; do
    [ -n "$id" ] || continue
    t=${t%%#*}   # a jtreg test's @test id
    case $t in test/*) src=$root/$t ;; *) src=$(ls -d "$main"/.tmp/jdk26u/*/test 2> /dev/null | head -1)/$t ;; esac
    first=1
    for f in "$u/$id"/*.core; do
      [ -f "$f" ] || { echo "m1 java: no core units for $id" >&2; break; }
      if [ $first = 1 ]; then printf 'java\t%s\t%s\t%s\t%s\n' "$id" "$src" "$root/test/java/forms/$id" "$f"
      else printf 'java\t%s\t-\t-\t%s\n' "$id" "$f"; fi
      first=0
    done
  done
}

case ${1:-} in
  list)
    c=${2:?crop}; declare -F "list_$c" > /dev/null || { echo "m1: no crop $c" >&2; exit 2; }
    "list_$c" > "$m/$c.list.new" && mv "$m/$c.list.new" "$m/$c.list"
    echo "m1 $c: $(wc -l < "$m/$c.list") inputs in .tmp/m1/$c.list" ;;
  measure)
    c=${2:?crop}; p=; [ "$c" = clojure ] && p=$root/test/core/clojure
    (cd "$root" && /usr/bin/time -f '%e s %M KB' bash -c '. bin/lib/tools.bash; arbace_tool "$@"' x -p "$root/test" ${p:+-p "$p"} \
       -m core.m1 measure "$m/$c.list" "$m/$c.tsv") > "$m/$c.log" 2>&1
    rc=$?; grep -v 'Reflection warning\|Auto-boxing\|recur arg\|^   ' "$m/$c.log"; exit $rc ;;
  table)
    shift; fs=(); for c in "${@:-c scheme wasm ocaml python haskell go clojure java}"; do for x in $c; do [ -f "$m/$x.tsv" ] && fs+=("$m/$x.tsv"); done; done
    (cd "$root" && arbace_tool -p "$root/test" -m core.m1 table "${fs[@]}") 2>&1 | grep -v 'Reflection warning\|Auto-boxing\|recur arg' ;;
  *) sed -n '2,10p' "$0"; exit 2 ;;
esac
