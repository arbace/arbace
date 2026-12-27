#!/bin/bash
# The core plan's M2 (doc/core/PLAN.md §3 and §8's second item; CRS17 (b)'s one-day experiment; queue 755): does goi, running
# cf2g's output of C's essential corpus, give ci's verdicts, and how fast? A measurement, no check of the gate.
#
# Usage: test/core/m2/run.bash [list|forms|run|check|table|forms-lib|cache-run|cache-table|cache-control|cache-probes|all]
#   (default all: list to table)
#   list   C's essential corpus (test/c/essential-check.txt with essential-aot.txt, the ids sorted and unique), enumerated as
#          bin/ci check does (arbace.repr.c.ppcheck lists; bin/core-kernel's c_list), into $w/list.tsv
#   forms  each program read, checked, linked with musl and built into its node program, translated by cf2g whole
#          (CI_AOT_LIB_OFF=1: musl's code in the package, no prebuilt unit; arbace.c.cf2g compile-list, CI_AOT_NODES=1 for
#          prog.nodes), then its node program translated again into Go forms (test/core/m2/forms.ae): the forms root
#          $w/forms (go/m2/pN.ae); $w/nodes.tsv the builder's status per program, $w/forms.tsv cf2g's
#   run    each translated program run by ci (tools/cirun on its node program, ci_budget's seconds) and by goi (stage 0's
#          arbace.go.run on its forms, M2_TIMEOUT seconds, default 120; ulimit -v of ARBACE_MEM_GIB, default 8), both as bin/ci
#          check runs a program (a fresh directory, no argument, empty standard input), M2_JOBS at once (default 3); rows in
#          $w/rows.tsv: ID PKG CI-STATUS CI-SHA CI-BYTES CI-FAULT CI-S GOI-STATUS GOI-SHA GOI-BYTES GOI-FAULT GOI-S GOI-LINE
#   check  goi's check alone of each translated package (arbace.go.run --errorcheck: the package loaded and checked, not built
#          or run), its seconds, the fixed part of goi's time: $w/check.tsv ID PKG STATUS SECONDS
#   table  the verdicts by class (equal, different, refused by class, goi's limit) and the times (median, p90, the slowest ten,
#          the ratio to ci), $w/table.txt
#   forms-lib, cache-run, cache-table (queue 766): the programs translated with musl's prebuilt units as packages of their own
#          (test/core/m2/forms_lib.ae: $w/flroot), then each run by ci, by goi as built (old: the whole program) and twice by goi
#          of the checkout's sources with the check cache (GOI_CHECK_CACHE, arbace.go.run: new1, new2), one at a time; the
#          verdicts and times by side ($w/cache-rows.tsv, $w/cache-table.txt). CIRUN: ci's runner (default .tmp/ci/cirun)
# $w is M2_WORK, default .tmp/m2. Environment as bin/core-kernel: ARBACE_HOST_EXE (the tools' host and goi), GOMAXPROCS.
set -uo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
. "$root/bin/lib/ci/budget.bash"
cd "$root" || exit 1
w=${M2_WORK:-$root/.tmp/m2}
jobs=${M2_JOBS:-3}
tmo=${M2_TIMEOUT:-120}
mem=$(( ${ARBACE_MEM_GIB:-8} << 20 ))
mkdir -p "$w"

do_list() {
  local corpora gowhim modcache gccroot roots id d
  (grep -v '^#' test/c/essential-check.txt; grep -v '^#' test/c/essential-aot.txt) | grep . | sort -u > "$w/ids.txt"
  corpora=$(cut -d/ -f1 "$w/ids.txt" | sort -u | paste -sd,)
  export REPR_ASM_TABLE=${REPR_ASM_TABLE:-$root/asm/amd64/table.edn}
  . "$root/bin/lib/repr-c/gcc-pin.bash"; gcc_pin_path
  . "$root/test/oracle-records/oracle.bash"
  . "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot || return 1
  . "$root/bin/lib/crops/musl-hold.bash"; ci_musl_hold || return 1
  . "$root/bin/lib/crops/gowhim.bash"; gowhim=$(gowhim_dir) || return 1
  modcache=$(GOFLAGS= "${ARBACE_GOROOT:-/root/tamago-go}/bin/go" env GOMODCACHE)
  gccroot=; case ,$corpora, in *,gcc-*) gccroot=$("$root/bin/repr-c" gcc-tests) || return 1 ;; esac
  roots="{:gomodcache \"$modcache\" :go-whim \"$gowhim\" :gcc-15.2.0 \"$gccroot\" :checkout \"$root\"}"
  rm -rf "$w/lists"; mkdir -p "$w/lists"
  IFS=, read -r -a cs <<< "$corpora"
  REPR_C_ONLY= arbace_tool -m arbace.repr.c.ppcheck lists "$w/lists" "$roots" "${cs[@]}" > "$w/lists.log" 2>&1 \
    || { cat "$w/lists.log" >&2; return 1; }
  : > "$w/list.tsv"
  for id in "${cs[@]}"; do
    d=$w/lists/$id
    awk -F'\t' -v c="$id" -v b="$(cat "$d/base.txt")" -v only="$w/ids.txt" '
      BEGIN { while ((getline l < only) > 0) want[l] = 1 }
      { i = c "/" $1; if (i in want) print i "\t" b "\t" $2 "\t" $3 "\t" $4 }' "$d/gcc.list" >> "$w/list.tsv"
  done
  awk -F'\t' '{ print $0 "\tp" NR }' "$w/list.tsv" > "$w/list.pkg.tsv"
  echo "m2 list: $(wc -l < "$w/list.tsv") of $(wc -l < "$w/ids.txt") ids"
}

do_forms() {
  local l id pkg st r
  export REPR_ASM_TABLE=${REPR_ASM_TABLE:-$root/asm/amd64/table.edn}
  . "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot || return 1
  . "$root/bin/lib/crops/musl-hold.bash"; ci_musl_hold || return 1
  "$root/bin/ci" musl ensure > "$w/musl.log" 2>&1 || { cat "$w/musl.log" >&2; return 1; }
  rm -rf "$w/cl" "$w/forms"; mkdir -p "$w/cl" "$w/forms"
  (export CI_AOT_LIB_OFF=1 CI_AOT_NODES=1 GOMEMLIMIT=${GOMEMLIMIT:-3GiB}
   arbace_tool -m arbace.c.cf2g compile-list test/c/host "$w/cl" "$w/list.pkg.tsv" "$jobs") > "$w/compile.log" 2>&1
  cp "$w/cl/nodes.tsv" "$w/nodes.tsv" 2>/dev/null || { tail -5 "$w/compile.log" >&2; return 1; }
  : > "$w/forms.tsv"
  while IFS=$'\x1f' read -r id pkg; do
    st=$(awk -F'\t' -v i="$id" '$1 == i {print $2}' "$w/nodes.tsv")
    if [ "$st" != ok ]; then
      printf '%s\t%s\tbuild\t%s\n' "$id" "$pkg" "$(awk -F'\t' -v i="$id" '$1 == i {print $2 " " $3 ": " substr($4, 1, 160)}' "$w/nodes.tsv")" >> "$w/forms.tsv"
      continue
    fi
    r=$(arbace_tool "$root/test/core/m2/forms.ae" "$w/cl/progs/$pkg/prog.nodes" "$w/forms" "$pkg" 2>&1 | tail -1 | tr '\t' ' ')
    case $r in
      m2-forms:*) printf '%s\t%s\tok\t%s\n' "$id" "$pkg" "${r#m2-forms: }" >> "$w/forms.tsv" ;;
      *) printf '%s\t%s\tcf2g\t%s\n' "$id" "$pkg" "${r:0:200}" >> "$w/forms.tsv" ;;
    esac
    rm -f "$w/cl/progs/$pkg/prog.go"
  done < <(awk -F'\t' '{ print $1 "\x1f" $NF }' "$w/list.pkg.tsv")
  echo "m2 forms: $(awk -F'\t' '$3 == "ok"' "$w/forms.tsv" | wc -l) of $(wc -l < "$w/forms.tsv") translated"
}

# one SIDE ID PKG: one run, "STATUS SHA BYTES FAULT SECONDS LINE" (tabs); LINE goi's own last line (goi: unsupported/error)
one() {
  local side=$1 id=$2 pkg=$3 rd st t0 t1 lim
  rd=$(mktemp -d "$TMPDIR/m2-run.XXXXXX")
  if [ "$side" = ci ]; then lim=$(ci_budget "$id"); else lim=$tmo; fi
  t0=$(date +%s.%N)
  if [ "$side" = ci ]; then
    (cd "$rd" && timeout "$lim" "$root/.tmp/ci/cirun" "$w/cl/progs/$pkg/prog.nodes" < /dev/null > out 2> err); st=$?
  else
    (cd "$rd" && ulimit -v "$mem" && GOMAXPROCS=${GOMAXPROCS:-4} timeout "$lim" "$(arbace_host_exe)" -m arbace.go.run "$w/forms" "go.m2.$pkg" < /dev/null > out 2> err); st=$?
  fi
  t1=$(date +%s.%N)
  [ $st = 124 ] && st=timeout
  grep -q 'out of memory\|cannot allocate memory' "$rd/err" && st=oom
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$st" "$(sha256sum < "$rd/out" | cut -d' ' -f1)" "$(wc -c < "$rd/out")" \
    "$(grep -m1 '^\(ci\(aot\|run\): \(fault\|internal\)\|fatal error: \|runtime: \|panic: \)' "$rd/err" | cut -c1-200 | tr '\t' ' ')" \
    "$(echo "$t1 - $t0" | bc)" "$(grep -m1 '^goi: \|^panic: \|^fatal error: ' "$rd/err" | cut -c1-200 | tr '\t' ' ')"
  rm -rf "$rd"
}

row() { # ID PKG
  local c g
  c=$(one ci "$1" "$2"); g=$(one goi "$1" "$2")
  printf '%s\t%s\t%s\t%s\n' "$1" "$2" "$(cut -f1-5 <<< "$c")" "$g"
}

do_run() {
  . "$root/bin/lib/host.bash"
  "$root/bin/ci" cirun-build --ensure > "$w/cirun-build.log" 2>&1 || { cat "$w/cirun-build.log" >&2; return 1; }
  export -f one row ci_budget arbace_host_exe arbace_host_arch; export w root tmo mem TMPDIR
  awk -F'\t' '$3 == "ok" {print $1 "\t" $2}' "$w/forms.tsv" > "$w/torun.tsv"
  tr '\t' '\n' < "$w/torun.tsv" | xargs -d '\n' -n 2 -P "$jobs" bash -c 'row "$1" "$2"' _ > "$w/rows.tsv" >> "$w/rows.tsv"
  echo "m2 run: $(wc -l < "$w/rows.tsv") programs run"
}

do_check() {
  . "$root/bin/lib/host.bash"
  chk1() {
    local t0 st
    t0=$(date +%s.%N)
    (ulimit -v "$mem" && GOMAXPROCS=${GOMAXPROCS:-4} timeout "$tmo" "$(arbace_host_exe)" -m arbace.go.run --errorcheck "$w/forms" "go.m2.$2" < /dev/null > /dev/null 2>&1); st=$?
    printf '%s\t%s\t%s\t%s\n' "$1" "$2" "$st" "$(echo "$(date +%s.%N) - $t0" | bc)"
  }
  export -f chk1 arbace_host_exe arbace_host_arch; export w root tmo mem
  awk -F'\t' '$3 == "ok" {print $1 "\t" $2}' "$w/forms.tsv" | tr '\t' '\n' | xargs -d '\n' -n 2 -P "$jobs" bash -c 'chk1 "$1" "$2"' _ > "$w/check.tsv" >> "$w/check.tsv"
  echo "m2 check: $(wc -l < "$w/check.tsv") packages checked"
}

# stats NAME: the median, p90 and sum of the numbers on the standard input, one a line
stats() {
  sort -g | awk -v who="$1" '{ v[NR] = $1 } END { n = NR; if (!n) exit
    m = (n % 2) ? v[(n + 1) / 2] : (v[n / 2] + v[n / 2 + 1]) / 2
    p = int(0.9 * n + 0.999999); if (p < 1) p = 1
    s = 0; for (i = 1; i <= n; i++) s += v[i]
    printf "%-26s n=%d min=%.2f median=%.2f p90=%.2f max=%.2f sum=%.1f\n", who, n, v[1], m, v[p], v[n], s }'
}

do_table() {
  # cf2g's same status, output and fault line (the runner's prefix aside, and the frame after " in ")
  awk -F'\t' '$3 != "ok" { split($4, a, ":"); print "refused-" $3 "\t" a[1] "\t" $1 }' "$w/forms.tsv" > "$w/verdicts.tsv"
  awk -F'\t' -v OFS='\t' '
    function norm(s) { sub(/^ci(aot|run): /, "", s); sub(/ in .*/, "", s); return s }
    { cs = $3; gs = $8
      if (gs == "timeout" || gs == "oom") { k = "goi-limit-" gs }
      else if (gs == 125 || gs == 126) { k = "refused-goi-" (gs == 125 ? "unsupported" : "error") }
      else if (cs == gs && $4 == $9 && norm($6) == norm($11)) k = "equal"
      else k = "different"
      print k, (k ~ /^refused-goi/ ? substr($13, 1, 140) : "ci " cs " " $5 "B; goi " gs " " $10 "B " substr($11 $13, 1, 100)), $1 }' "$w/rows.tsv" >> "$w/verdicts.tsv"
  # ID CI-S GOI-S CHECK-S of the programs both ran to an end (no timeout, no oom, not refused)
  awk -F'\t' 'BEGIN { while ((getline l < ARGV[2]) > 0) { split(l, a, "\t"); ck[a[1]] = a[4] }; ARGV[2] = "" }
    $8 != "timeout" && $8 != "oom" && $8 != 125 && $8 != 126 && $3 != "timeout" { print $1 "\t" $7 "\t" $12 "\t" ($1 in ck ? ck[$1] : "") }' \
    "$w/rows.tsv" "$w/check.tsv" > "$w/times.tsv"
  {
    echo "== the corpus: $(wc -l < "$w/ids.txt") ids, $(wc -l < "$w/list.tsv") enumerated, $(wc -l < "$w/rows.tsv") run"
    echo; echo "== the verdicts by class"
    cut -f1 "$w/verdicts.tsv" | sort | uniq -c | sort -rn
    echo; echo "== the non-equal"
    awk -F'\t' '$1 != "equal" { print $1 "\t" $3 "\t" $2 }' "$w/verdicts.tsv" | sort
    echo; echo "== the times (s) of the $(wc -l < "$w/times.tsv") programs both ran to an end"
    cut -f2 "$w/times.tsv" | stats "ci (cirun)"
    cut -f3 "$w/times.tsv" | stats "goi (whole run)"
    awk -F'\t' '$4 != "" { print $4 }' "$w/times.tsv" | stats "goi check alone"
    awk -F'\t' '$4 != "" { d = $3 - $4; print (d < 0 ? 0 : d) }' "$w/times.tsv" | stats "goi run less check"
    echo; echo "== the ratio goi/ci per program"
    awk -F'\t' '$2 > 0.001 { print $3 / $2 }' "$w/times.tsv" | stats "goi/ci"
    awk -F'\t' '$2 > 0.001 && $4 != "" { d = $3 - $4; print (d < 0 ? 0 : d) / $2 }' "$w/times.tsv" | stats "(goi less check)/ci"
    echo; echo "== the slowest ten under goi (every program run): goi s, check s, ci s, goi/ci, goi's status, id"
    awk -F'\t' 'BEGIN { while ((getline l < ARGV[2]) > 0) { split(l, a, "\t"); ck[a[1]] = a[4] }; ARGV[2] = "" }
      { r = ($7 > 0.001) ? $12 / $7 : 0; printf "%.2f\t%.2f\t%.2f\t%.1f\t%s\t%s\n", $12, ck[$1], $7, r, $8, $1 }' "$w/rows.tsv" "$w/check.tsv" | sort -gr | head -10
  } > "$w/table.txt"
  cat "$w/table.txt"
}

# queue 766: the programs with musl's prebuilt units as packages of their own, goi's check cache
do_forms_lib() {
  export REPR_ASM_TABLE=${REPR_ASM_TABLE:-$root/asm/amd64/table.edn}
  . "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot || return 1
  . "$root/bin/lib/crops/musl-hold.bash"; ci_musl_hold || return 1
  "$root/bin/ci" musl ensure > "$w/musl.log" 2>&1 || { cat "$w/musl.log" >&2; return 1; }
  rm -rf "$w/flroot"; mkdir -p "$w/flroot"
  (export CI_AOT_LIB=$w/cilib GOMEMLIMIT=${GOMEMLIMIT:-3GiB}
   arbace_tool "$root/test/core/m2/forms_lib.ae" test/c/host "$w/list.pkg.tsv" "$w/flroot" "$jobs") > "$w/forms-lib.out" 2> "$w/forms-lib.log"
  grep -P '\t' "$w/forms-lib.out" > "$w/forms-lib.tsv"
  echo "m2 forms-lib: $(awk -F'\t' '$2 == "ok"' "$w/forms-lib.tsv" | wc -l) of $(wc -l < "$w/list.tsv") translated," \
    "$(find "$w/flroot/go/arbace/cilib" -mindepth 2 -maxdepth 2 -name '*.ae' | wc -l) units"
}

# side SIDE ID PKG: one run, "STATUS SHA BYTES FAULT WALL CPU HITS MISSES LINE" (tabs). SIDE ci (cirun on the node program),
# old (goi as the executable has it, the whole program's forms), new (goi of the checkout's sources, ARBACE_PATH, the program
# with its units from $w/flroot, GOI_CHECK_CACHE $w/check-cache)
side() {
  local s=$1 id=$2 pkg=$3 rd st lim
  rd=$(mktemp -d "$TMPDIR/m2-run.XXXXXX")
  if [ "$s" = ci ]; then lim=$(ci_budget "$id"); else lim=$tmo; fi
  case $s in
    ci) (cd "$rd" && /usr/bin/time -o "$rd/time" -f '%e %U %S' timeout "$lim" "$cirun" "$w/cl/progs/$pkg/prog.nodes" < /dev/null > out 2> err); st=$? ;;
    old) (cd "$rd" && ulimit -v "$mem" && GOMAXPROCS=${GOMAXPROCS:-4} /usr/bin/time -o "$rd/time" -f '%e %U %S' timeout "$lim" \
            "$(arbace_host_exe)" -m arbace.go.run "$w/forms" "go.m2.$pkg" < /dev/null > out 2> err); st=$? ;;
    new) (cd "$rd" && ulimit -v "$mem" && ARBACE_PATH=$root GOI_CHECK_CACHE=$w/check-cache GOI_CHECK_CACHE_TRACE=1 GOMAXPROCS=${GOMAXPROCS:-4} \
            /usr/bin/time -o "$rd/time" -f '%e %U %S' timeout "$lim" "$(arbace_host_exe)" -m arbace.go.run "$w/flroot" "go.m2.$pkg" \
            < /dev/null > out 2> err); st=$? ;;
  esac
  [ $st = 124 ] && st=timeout
  grep -q 'out of memory\|cannot allocate memory' "$rd/err" && st=oom
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$st" "$(sha256sum < "$rd/out" | cut -d' ' -f1)" "$(wc -c < "$rd/out")" \
    "$(grep -m1 '^\(ci\(aot\|run\): \(fault\|internal\)\|fatal error: \|runtime: \|panic: \)' "$rd/err" | cut -c1-200 | tr '\t' ' ')" \
    "$(awk '/^[0-9.]+ [0-9.]+ [0-9.]+$/ {print $1; exit}' "$rd/time")" "$(awk '/^[0-9.]+ [0-9.]+ [0-9.]+$/ {print $2 + $3; exit}' "$rd/time")" \
    "$(grep -c '^goi: check cache: hit' "$rd/err")" "$(grep -c '^goi: check cache: miss' "$rd/err")" \
    "$(grep -m1 '^goi: \(unsupported\|error\)\|^panic: \|^fatal error: ' "$rd/err" | cut -c1-200 | tr '\t' ' ')"
  rm -rf "$rd"
}

# cache-run: each program, one after another (no two runs at once: the times), by ci, by goi as built (old) and by goi with the
# check cache twice (new1: the cache as the programs before left it, musl's units checked once by the first program that links
# them; new2: every package a hit). Rows in $w/cache-rows.tsv: ID PKG then side's 9 fields for ci, old, new1, new2 (38 columns).
do_cache_run() {
  . "$root/bin/lib/host.bash"
  cirun=${CIRUN:-$root/.tmp/ci/cirun}
  [ -x "$cirun" ] || { echo "m2 cache-run: no cirun ($cirun): CIRUN, or bin/ci cirun-build --ensure" >&2; return 1; }
  rm -rf "$w/check-cache"; mkdir -p "$w/check-cache"
  : > "$w/cache-rows.tsv"
  awk -F'\t' '$2 == "ok" {print $1}' "$w/forms-lib.tsv" | while IFS= read -r id; do
    pkg=$(awk -F'\t' -v i="$id" '$1 == i {print $NF}' "$w/list.pkg.tsv")
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$id" "$pkg" "$(side ci "$id" "$pkg")" "$(side old "$id" "$pkg")" "$(side new "$id" "$pkg")" \
      "$(side new "$id" "$pkg")" >> "$w/cache-rows.tsv"
  done
  echo "m2 cache-run: $(wc -l < "$w/cache-rows.tsv") programs; the cache $(du -sh "$w/check-cache" | cut -f1), $(find "$w/check-cache" -name '*.edn' | wc -l) entries"
}

# cache-table: each goi side's verdict against ci's (as table's), the times by side, new against old
do_cache_table() {
  {
    echo "== $(wc -l < "$w/cache-rows.tsv") programs run (forms-lib: $(awk -F'\t' '$2 != "ok"' "$w/forms-lib.tsv" | wc -l) not translated)"
    for k in 1 2 3; do
      nm=$(echo old new1 new2 | cut -d' ' -f$k)
      echo; echo "== the verdicts of $nm against ci's"
      awk -F'\t' -v b=$((3 + 9 * k)) '
        function norm(s) { sub(/^ci(aot|run): /, "", s); sub(/ in .*/, "", s); return s }
        { gs = $b
          if (gs == "timeout" || gs == "oom") k = "goi-limit-" gs
          else if (gs == 125 || gs == 126) k = "refused-goi-" (gs == 125 ? "unsupported" : "error") ": " substr($(b + 8), 1, 110)
          else if ($3 == gs && $4 == $(b + 1) && norm($6) == norm($(b + 3))) k = "equal"
          else k = "different: " $1 " (ci " $3 ", goi " gs ")"
          print k }' "$w/cache-rows.tsv" | sort | uniq -c | sort -rn
    done
    echo; echo "== old and new2 the same run (status, output, fault line): $(awk -F'\t' '$12 == $30 && $13 == $31 && $15 == $33' "$w/cache-rows.tsv" | wc -l) of $(wc -l < "$w/cache-rows.tsv")"
    echo; echo "== the cache: new1's hits/misses $(awk -F'\t' '{h += $27; m += $28} END {print h "/" m}' "$w/cache-rows.tsv"), new2's $(awk -F'\t' '{h += $36; m += $37} END {print h "/" m}' "$w/cache-rows.tsv")"
    ok='$12 != "timeout" && $12 != 125 && $12 != 126 && $21 != 125 && $21 != 126 && $30 != 125 && $30 != 126'
    echo; echo "== the times (s) of the $(awk -F'\t' "$ok" "$w/cache-rows.tsv" | wc -l) programs every side ran to an end: wall, then CPU (user+sys)"
    for c in "7 ci" "16 old" "25 new1" "34 new2"; do set -- $c; awk -F'\t' "$ok { print \$$1 }" "$w/cache-rows.tsv" | stats "$2 wall"; done
    for c in "17 old" "26 new1" "35 new2"; do set -- $c; awk -F'\t' "$ok { print \$$1 }" "$w/cache-rows.tsv" | stats "$2 cpu"; done
    echo; echo "== new against old per program (wall)"
    awk -F'\t' "$ok && \$16 > 0 { print \$25 / \$16 }" "$w/cache-rows.tsv" | stats "new1/old"
    awk -F'\t' "$ok && \$16 > 0 { print \$34 / \$16 }" "$w/cache-rows.tsv" | stats "new2/old"
    awk -F'\t' "$ok && \$7 > 0 { print \$16 / \$7 }" "$w/cache-rows.tsv" | stats "old/ci"
    awk -F'\t' "$ok && \$7 > 0 { print \$34 / \$7 }" "$w/cache-rows.tsv" | stats "new2/ci"
    echo; echo "== every program: old, new1, new2 wall s; new2/old; id"
    awk -F'\t' '{ printf "%.2f\t%.2f\t%.2f\t%.2f\t%s\n", $16, $25, $34, ($16 > 0 ? $34 / $16 : 0), $1 }' "$w/cache-rows.tsv" | sort -gr
  } > "$w/cache-table.txt"
  cat "$w/cache-table.txt"
}

# cache-control (queue 766): the check cache's controls on one program (M2_CONTROL, default union-bitfield) in a copy of the forms
# root, a cache of its own: (1) a cold run misses every package, (2) a second run hits every one, the same run; (3) a function
# added to one musl unit (harmless): that unit and the program, which imports it, re-checked (misses), the others hit; (4) a
# body with a type error added to the same unit: re-checked, refused by the check (126), as without the cache; (5) the negative
# control of the key: the same error with the unit's entry copied to the new key (a key blind to the unit's content) runs to an
# end, the error unseen, as a deferred body nobody calls is never checked. Exit 1 when one does not hold.
do_cache_control() {
  . "$root/bin/lib/host.bash"
  local id=${M2_CONTROL:-mir/lacc/union-bitfield.c} pkg c=$w/control u uf bad=0 r
  pkg=$(awk -F'\t' -v i="$id" '$1 == i {print $NF}' "$w/list.pkg.tsv")
  rm -rf "$c"; mkdir -p "$c/cache"; cp -r "$w/flroot" "$c/root"
  u=$(grep -o 'arbace/cilib/[^"]*' "$c/root/go/m2/$pkg/prog.ae" | head -1); uf=$c/root/go/$u/unit.ae
  ctl1() { # the run's status, then its hits, misses and the misses' packages
    local rd st; rd=$(mktemp -d "$TMPDIR/m2-ctl.XXXXXX")
    (cd "$rd" && ulimit -v "$mem" && ARBACE_PATH=$root GOI_CHECK_CACHE=$c/cache GOI_CHECK_CACHE_TRACE=1 GOMAXPROCS=${GOMAXPROCS:-4} \
       timeout "$tmo" "$(arbace_host_exe)" -m arbace.go.run "$c/root" "go.m2.$pkg" < /dev/null > out 2> err); st=$?
    echo "$st $(grep -c '^goi: check cache: hit' "$rd/err") $(grep -c '^goi: check cache: miss' "$rd/err")" \
      "$(grep '^goi: check cache: miss' "$rd/err" | awk '{print $5}' | sed 's|.*/||' | paste -sd,)" "$(grep -m1 '^goi: error' "$rd/err" | cut -c1-150)"
    rm -rf "$rd"
  }
  key_of() { grep "^goi: check cache: [a-z]* $1 " "$2" | awk '{print $6}'; }
  n=$(( $(grep -o 'arbace/cilib/[^"]*' "$c/root/go/m2/$pkg/prog.ae" | sort -u | wc -l) + 1 ))
  echo "m2 cache-control: $id ($pkg), $n packages, the unit changed $u"
  r=$(ctl1); echo "  (1) cold: $r"; set -- $r; [ "$1" = 0 ] && [ "$2" = 0 ] && [ "$3" = "$n" ] || { echo "  FAIL (1)"; bad=1; }
  r=$(ctl1); echo "  (2) warm: $r"; set -- $r; [ "$1" = 0 ] && [ "$2" = "$n" ] && [ "$3" = 0 ] || { echo "  FAIL (2)"; bad=1; }
  printf '(go/func m2control ^int [] (return 1))\n\n' >> "$uf"
  r=$(ctl1); echo "  (3) a function added to the unit: $r"; set -- $r
  [ "$1" = 0 ] && [ "$3" = 2 ] && [ "$2" = $((n - 2)) ] && [[ $4 == *"${u##*/}"* ]] && [[ $4 == *"$pkg"* ]] || { echo "  FAIL (3)"; bad=1; }
  cp "$uf" "$c/unit.good"
  printf '(go/func m2bad ^int [] (return "not an int"))\n\n' >> "$uf"
  r=$(ctl1); echo "  (4) a body with a type error added: $r"; set -- $r
  [ "$1" = 126 ] && [[ $r == *m2bad* || $r == *"check:"* ]] || { echo "  FAIL (4)"; bad=1; }
  # (5): the good unit's entry copied to the bad unit's key (the trace prints the whole key)
  local log=$c/trace gk bk
  cp "$uf" "$c/unit.bad"; cp "$c/unit.good" "$uf"
  (cd "$c" && ARBACE_PATH=$root GOI_CHECK_CACHE=$c/cache GOI_CHECK_CACHE_TRACE=1 timeout "$tmo" "$(arbace_host_exe)" \
     -m arbace.go.run "$c/root" "go.m2.$pkg" < /dev/null > /dev/null 2> "$log.good")
  cp "$c/unit.bad" "$uf"
  (cd "$c" && ARBACE_PATH=$root GOI_CHECK_CACHE=$c/none GOI_CHECK_CACHE_TRACE=1 timeout "$tmo" "$(arbace_host_exe)" \
     -m arbace.go.run "$c/root" "go.m2.$pkg" < /dev/null > /dev/null 2> "$log.bad")
  gk=$(key_of "$u" "$log.good"); bk=$(key_of "$u" "$log.bad")
  if [ -n "$gk" ] && [ -n "$bk" ] && [ -f "$c/cache/${gk:0:2}/$gk.edn" ]; then
    mkdir -p "$c/cache/${bk:0:2}"; cp "$c/cache/${gk:0:2}/$gk.edn" "$c/cache/${bk:0:2}/$bk.edn"
  else echo "  (5) no keys to forge (good ${gk:-none}, bad ${bk:-none})"; fi
  rm -rf "$c/none"
  r=$(ctl1); echo "  (5) the error, the unit's entry forged to its key: $r"; set -- $r
  [ "$1" = 0 ] || { echo "  FAIL (5): a forged entry must hide the deferred body's error (else the cache checks bodies anyway)"; bad=1; }
  [ "$bad" = 0 ] && echo "m2 cache-control: ok" || echo "m2 cache-control: FAIL"
  return $bad
}

# cache-probes (queue 766b, review 772a's M7): the check cache's controls beyond cache-control, each a cache hit against a cold
# run of the same program (programs and libraries in test/core/m2/probes/), in $w/probes; M2_GOI_SRC: a directory put first
# on ARBACE_PATH (another arbace/go/ to judge, as 36f794579's for the controls' before). Each prints ok or FAIL:
#   P1  local types (let-type) in two plain functions, instances' names (·1, ·2): the warm run's output the cold run's (H2)
#   P2  an import from ARBACE_PATH (q/lib) whose F changes signature after a warm run: the run's verdict a fresh cache's (126) (H1)
#   P3  P2 with recover around the call: likewise (126, not a recovered panic) (H1, M4)
#   P7  a never-called body with a type error added to q/lib after a warm run: likewise (126) (H1, M1)
#   M1  four interpretable std packages' init orders, whole and under a hit's binding of *defer-bodies*: the same (probes/ord.ae)
#   M2  an entry rewritten to hold #=(java.lang.System/exit 77): not 77, the cold run's verdict
#   M3  GOI_CHECK_CACHE under a regular file: the run's verdict an uncached run's
#   M4  an entry forged to the key of a program whose called function does not check: 126 and the check's error, named
do_cache_probes() {
  . "$root/bin/lib/host.bash"
  local c=$w/probes pr=$root/test/core/m2/probes bad=0 a b cold warm fresh k f
  rm -rf "$c"; mkdir -p "$c/root/go/t" "$c/ap/go/q"
  cp "$pr"/p1.ae "$pr"/p2.ae "$pr"/p3.ae "$c/root/go/t/"
  # g1 NS CACHE: one run, "STATUS SHA(stdout) FIRST-GOI-LINE"; its trace in $c/last.err
  g1() {
    local rd st; rd=$(mktemp -d "$c/rd.XXXXXX")
    (cd "$rd" && ulimit -v "$mem" && ARBACE_PATH=${M2_GOI_SRC:+$M2_GOI_SRC:}$root:$c/ap GOI_CHECK_CACHE=$2 GOI_CHECK_CACHE_TRACE=1 \
       GOMEMLIMIT=${GOMEMLIMIT:-6GiB} GOMAXPROCS=${GOMAXPROCS:-4} timeout "$tmo" "$(arbace_host_exe)" -m arbace.go.run "$c/root" "$1" \
       < /dev/null > out 2> err); st=$?
    cp "$rd/err" "$c/last.err"
    echo "$st $(sha256sum < "$rd/out" | cut -c1-12) $(head -1 "$rd/out" | tr ' ' '_' | cut -c1-60)"
    rm -rf "$rd"
  }
  judge() { # NAME COLD WARM: ok when the same
    if [ "$2" = "$3" ]; then echo "   ok   $1: $3"; else echo "   FAIL $1: cold $2, warm $3"; bad=1; fi
  }
  echo "m2 cache-probes (ARBACE_PATH ${M2_GOI_SRC:+$M2_GOI_SRC:}$root:$c/ap) $(date -u +%H:%M:%S)"
  cp "$pr/lib-good.ae" "$c/ap/go/q/lib.ae"
  # P1
  cold=$(g1 go.t.p1 "$c/c1"); warm=$(g1 go.t.p1 "$c/c1"); judge "P1 local types" "$cold" "$warm"
  grep -q '^goi: check cache: hit main ' "$c/last.err" || { echo "   FAIL P1: the warm run was no hit"; bad=1; }
  # M2: P1's main entry rewritten to carry code
  k=$(grep -m1 '^goi: check cache: [a-z]* main ' "$c/last.err" | awk '{print $6}')
  f=$(find "$c/c1" -name "$k.edn" 2>/dev/null | head -1)
  if [ -n "$f" ]; then
    printf '{:version "goi-check-cache-1" :path "main" :order #=(java.lang.System/exit 77)}\n' > "$f"
    warm=$(g1 go.t.p1 "$c/c1"); judge "M2 an entry with #=" "$cold" "$warm"
    grep -q '^goi: check cache: miss main ' "$c/last.err" || { echo "   FAIL M2: the entry was not refused (a miss)"; bad=1; }
  else echo "   FAIL M2: no entry of P1's main"; bad=1; fi
  # M3: a cache under a regular file
  : > "$c/afile"; fresh=$(g1 go.t.p1 ""); warm=$(g1 go.t.p1 "$c/afile/cache"); judge "M3 an unwritable cache" "$fresh" "$warm"
  # P2, P3: q/lib's F made string after a warm run
  for t in p2 p3; do
    cp "$pr/lib-good.ae" "$c/ap/go/q/lib.ae"; rm -rf "$c/c$t" "$c/f$t"
    g1 go.t.$t "$c/c$t" > /dev/null; g1 go.t.$t "$c/c$t" > /dev/null
    cp "$pr/lib-str.ae" "$c/ap/go/q/lib.ae"
    warm=$(g1 go.t.$t "$c/c$t"); fresh=$(g1 go.t.$t "$c/f$t"); judge "${t^^} an import outside load! changed" "$fresh" "$warm"
  done
  # P7: a never-called bad body added to q/lib
  cp "$pr/lib-good.ae" "$c/ap/go/q/lib.ae"; rm -rf "$c/c7" "$c/f7"
  g1 go.t.p2 "$c/c7" > /dev/null; g1 go.t.p2 "$c/c7" > /dev/null
  cp "$pr/lib-bad.ae" "$c/ap/go/q/lib.ae"
  warm=$(g1 go.t.p2 "$c/c7"); fresh=$(g1 go.t.p2 "$c/f7"); judge "P7 a bad body added to the import" "$fresh" "$warm"
  # M4: p4's entry forged to the key of p4 whose called h does not check: a named check error, 126
  cp "$pr/p4.ae" "$c/root/go/t/p4.ae"; rm -rf "$c/c4" "$c/f4"
  g1 go.t.p4 "$c/c4" > /dev/null; k=$(grep -m1 '^goi: check cache: [a-z]* main ' "$c/last.err" | awk '{print $6}')
  sed -i 's|(return 1)|(return "not an int")|' "$c/root/go/t/p4.ae"
  g1 go.t.p4 "$c/f4" > /dev/null; f=$(grep -m1 '^goi: check cache: [a-z]* main ' "$c/last.err" | awk '{print $6}')
  if [ -n "$k" ] && [ -n "$f" ] && [ -f "$c/c4/${k:0:2}/$k.edn" ]; then
    mkdir -p "$c/c4/${f:0:2}"; cp "$c/c4/${k:0:2}/$k.edn" "$c/c4/${f:0:2}/$f.edn"
    warm=$(g1 go.t.p4 "$c/c4")
    if [[ $warm == 126\ * ]] && grep -q '^goi: error: check: main: .*a body the check cache deferred' "$c/last.err"; then
      echo "   ok   M4 a stale entry's called body: $warm, $(grep -m1 '^goi: error' "$c/last.err" | cut -c1-110)"
    else echo "   FAIL M4 a stale entry's called body: $warm, $(grep -m1 -v '^goi: check cache' "$c/last.err" | cut -c1-110)"; bad=1; fi
  else echo "   FAIL M4: no keys to forge"; bad=1; fi
  # M1
  a=$( (ulimit -v "$mem"; cd "$c" && ARBACE_PATH=${M2_GOI_SRC:+$M2_GOI_SRC:}$root GOMEMLIMIT=${GOMEMLIMIT:-6GiB} GOMAXPROCS=${GOMAXPROCS:-4} \
         timeout "$tmo" "$(arbace_host_exe)" "$pr/ord.ae") 2>&1 | grep -c '^same ')
  if [ "$a" = 4 ]; then echo "   ok   M1 the four std packages' init orders: 4 of 4 the same"
  else echo "   FAIL M1 the four std packages' init orders: $a of 4 the same"; bad=1; fi
  rm -rf "$c"/rd.*
  [ "$bad" = 0 ] && echo "m2 cache-probes: ok $(date -u +%H:%M:%S)" || echo "m2 cache-probes: FAIL $(date -u +%H:%M:%S)"
  return $bad
}

case ${1:-all} in
  list) do_list ;;
  forms) do_forms ;;
  run) do_run ;;
  check) do_check ;;
  forms-lib) do_forms_lib ;;
  cache-run) do_cache_run ;;
  cache-table) do_cache_table ;;
  cache-control) do_cache_control ;;
  cache-probes) do_cache_probes ;;
  table) do_table ;;
  all) do_list && do_forms && do_run && do_check && do_table ;;
  *) sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//' >&2; exit 2 ;;
esac
