#!/bin/bash
# The core plan's M2 (doc/core/PLAN.md §3 and §8's second item; CRS17 (b)'s one-day experiment; queue 755): does goi, running
# cf2g's output of C's essential corpus, give ci's verdicts, and how fast? A measurement, no check of the gate.
#
# Usage: test/core/m2/run.bash [list|forms|run|check|table|all] (default all)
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
  export -f one row ci_budget arbace_host_exe; export w root tmo mem TMPDIR
  awk -F'\t' '$3 == "ok" {print $1 "\t" $2}' "$w/forms.tsv" > "$w/torun.tsv"
  tr '\t' '\n' < "$w/torun.tsv" | xargs -d '\n' -n 2 -P "$jobs" bash -c 'row "$1" "$2"' _ > "$w/rows.tsv"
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
  export -f chk1 arbace_host_exe; export w root tmo mem
  awk -F'\t' '$3 == "ok" {print $1 "\t" $2}' "$w/forms.tsv" | tr '\t' '\n' | xargs -d '\n' -n 2 -P "$jobs" bash -c 'chk1 "$1" "$2"' _ > "$w/check.tsv"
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

case ${1:-all} in
  list) do_list ;;
  forms) do_forms ;;
  run) do_run ;;
  check) do_check ;;
  table) do_table ;;
  all) do_list && do_forms && do_run && do_check && do_table ;;
  *) sed -n '2,20p' "$0" | sed 's/^# \{0,1\}//' >&2; exit 2 ;;
esac
