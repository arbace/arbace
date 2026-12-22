#!/bin/bash
# CR11-O24 (b)'s measurement (doc/core/SPEC.md §23.13): OCaml's effects on oi alone, on the evaluator over oi's fibers (CR11-O24
# (a)) and over the core's (CORE_OCAML_FIBERS=core, CR11-O29 (a)), test/core/kernel/ocaml_o24.ml's cases at their sizes.
#
#   tools/oneshot/o24.sh build NAME    .tmp/core-ocaml/mod (bin/lib/core/ocaml-build's, run it first at the commit to measure)
#                                      with a hook in oi's driver (O24_STATS=FILE: Go's MemStats at exit) built into
#                                      .tmp/o24/oicore-NAME: `a` at a commit before the switch, `b` at one with it
#   tools/oneshot/o24.sh units         the stdlib's units lowered (ocaml-run's ocaml_lib) and test/core/kernel/ocaml_o24.ae's, the
#                                      list in .tmp/o24/w/units.list
#   tools/oneshot/o24.sh measure OUT [REPS]
#                                      every case (CASES, default below) in every configuration (CONFIGS, default "oi a b": oi
#                                      alone on oicore-a, the evaluator on oicore-a, the evaluator on oicore-b with the core's
#                                      fibers), REPS (default 5) runs interleaved, a row each in OUT (TSV: config case n rep
#                                      status wall user sys maxrss_kb total_alloc mallocs num_gc stack_sys)
#   tools/oneshot/o24.sh summary OUT   per case and configuration: the least wall time, its CPU, the median, the least RSS, Go's
#                                      allocation, the time and allocation an operation over `gen 0`'s (the start)
# Each run under an 8 GiB address-space limit, GOMEMLIMIT 6GiB; run it under bin/heavy-lock (HEAVY_MEM_GIB=8).
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
out=$root/.tmp/o24
mkdir -p "$out"
case ${1:-} in
  build)
    name=${2:?NAME}; m=$out/mod-$name; goroot=${ARBACE_GOROOT:-/root/tamago-go}
    [ -d "$root/.tmp/core-ocaml/mod" ] || { echo "o24: .tmp/core-ocaml/mod missing (bin/lib/core/ocaml-build)" >&2; exit 1; }
    rm -rf "$m"; cp -R "$root/.tmp/core-ocaml/mod" "$m"
    cat > "$m/oi/cmd/oi/zz_o24stats.go" <<'GO'
package main

import (
	"fmt"
	"os"
	"runtime"
)

func init() {
	p := os.Getenv("O24_STATS")
	if p == "" {
		return
	}
	prev := exitHook
	exitHook = func() {
		var m runtime.MemStats
		runtime.ReadMemStats(&m)
		if f, err := os.Create(p); err == nil {
			fmt.Fprintf(f, "total_alloc %d\nmallocs %d\nnum_gc %d\nheap_sys %d\nstack_sys %d\nsys %d\n", m.TotalAlloc, m.Mallocs, m.NumGC, m.HeapSys, m.StackSys, m.Sys)
			f.Close()
		}
		prev()
	}
}
GO
    (cd "$m" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOENV=off \
       GOCACHE="$root/.tmp/oi/gocache" && "$goroot/bin/go" build -p 2 -trimpath -o "$out/oicore-$name" ./oi/cmd/oi) || exit 1
    rm -rf "$m"; echo "built .tmp/o24/oicore-$name" ;;
  units)
    . "$root/bin/lib/tools.bash"; work=$out/work; mkdir -p "$work"; . "$root/bin/lib/core/ocaml-run"
    w=$out/w; rm -rf "$w"; mkdir -p "$w/run"
    ocaml_lib "$w" || exit 1
    cp "$root/test/core/kernel/ocaml_o24.ae" "$w/run/Ocaml_o24.ae"
    printf 'Ocaml_o24\t%s\t%s\n' "$w/run/Ocaml_o24.ae" "$w/run/Ocaml_o24.core" > "$w/lower.in"
    (cd "$root" && arbace_tool -m arbace.kernel.ocaml lower-list "$w/lower.in" "$w/units.raw") 2> >(grep -v 'Reflection warning\|recur arg\|Auto-boxing' >&2) || exit 1
    { grep -v "^Ocaml_o24	" "$w/lib.list"; cut -f1-5 "$w/units.raw" | awk -F'\t' '$2 != "-" { print $1 "\t" $2; next } { print }'; } > "$w/units.list" ;;
  measure)
    o=${2:?OUT}; reps=${3:-5}; configs=${CONFIGS:-oi a b}
    cases=${CASES:-"gen:0 gen:1000000 deep:100000 shallow:100000 tight:1000000 disc:100000 twice:100000 unhandled:100000 live:100000"}
    lib=${OI_DIR:-$root/.tmp/oi}/lib; w=$out/w; d=$w/run
    [ -s "$w/units.list" ] || { echo "o24: $w/units.list missing (tools/oneshot/o24.sh units)" >&2; exit 1; }
    : > "$o"
    for rep in $(seq 1 "$reps"); do
      for cn in $cases; do c=${cn%%:*}; n=${cn#*:}
        for cfg in $configs; do
          exe=$out/oicore-a; env=(env -u CORE_OCAML_UNITS -u CORE_OCAML_LOG -u CORE_OCAML_FIBERS -u CORE_OCAML_FX_CONTROL)
          case $cfg in
            a) env+=(CORE_OCAML_UNITS=$w/units.list CORE_OCAML_LOG=$d/log-$cfg) ;;
            b) exe=$out/oicore-b; env+=(CORE_OCAML_UNITS=$w/units.list CORE_OCAML_LOG=$d/log-$cfg CORE_OCAML_FIBERS=core) ;;
          esac
          rm -f "$d/log-$cfg" "$d/stats"; st=0
          (cd "$d" && ulimit -v 8388608 && "${env[@]}" O24_STATS=$d/stats GOMEMLIMIT=6GiB timeout 600 /usr/bin/time -f '%e %U %S %M' -o "$d/time" \
             "$exe" run "$lib" Ocaml_o24.ae -- "$c" "$n" > "$d/out-$cfg-$c-$n" 2>&1) || st=$?
          if [ "$cfg" != oi ] && grep -q '^oi ' "$d/log-$cfg"; then st="fallback:$(grep -c '^oi ' "$d/log-$cfg")"; fi
          read -r wall user sys rss < <(tail -1 "$d/time")
          ta=$(awk '$1 == "total_alloc" { print $2 }' "$d/stats" 2>/dev/null); ma=$(awk '$1 == "mallocs" { print $2 }' "$d/stats" 2>/dev/null)
          gc=$(awk '$1 == "num_gc" { print $2 }' "$d/stats" 2>/dev/null); ss=$(awk '$1 == "stack_sys" { print $2 }' "$d/stats" 2>/dev/null)
          printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$cfg" "$c" "$n" "$rep" "$st" "$wall" "$user" "$sys" "$rss" "${ta:--}" "${ma:--}" "${gc:--}" "${ss:--}" >> "$o"
        done
      done
    done ;;
  summary)
    awk 'BEGIN { FS = "\t" }
      { k = $2 SUBSEP $3 SUBSEP $1; n[k]++; w[k, n[k]] = $6; if (!(k in best) || $6 < best[k]) { best[k] = $6; cpu[k] = $7 + $8; ta[k] = $10; ma[k] = $11 }
        if (!(k in rss) || $9 < rss[k]) rss[k] = $9; if ($5 != 0) bad[k] = bad[k] " " $5
        if (!($2 SUBSEP $3 in seen)) { seen[$2 SUBSEP $3] = 1; order[++no] = $2 SUBSEP $3 } }
      END { nc = split("oi a b", cs, " ")
        for (i = 1; i <= no; i++) { split(order[i], p, SUBSEP)
          for (j = 1; j <= nc; j++) { k = order[i] SUBSEP cs[j]; if (!(k in best)) continue
            m = n[k]; for (x = 1; x <= m; x++) v[x] = w[k, x]
            for (x = 1; x <= m; x++) for (y = x + 1; y <= m; y++) if (v[y] < v[x]) { t = v[x]; v[x] = v[y]; v[y] = t }
            s0 = best["gen" SUBSEP "0" SUBSEP cs[j]]
            per = (p[2] > 0) ? sprintf("%.2f", (best[k] - s0) * 1e6 / p[2]) : "-"
            alloc = (p[2] > 0) ? sprintf("%.0f", (ta[k] - ta["gen" SUBSEP "0" SUBSEP cs[j]]) / p[2]) : "-"
            printf "%s\t%s\t%s\tbest %.2f s\tmedian %.2f s\tcpu %.2f s\tper-op %s us\trss %d MB\talloc %.0f MB\talloc/op %s B\tmallocs %d%s\n", p[1], p[2], cs[j], best[k], v[int((m + 1) / 2)], cpu[k], per, rss[k] / 1024, ta[k] / 1048576, alloc, ma[k], (k in bad) ? "\tBAD" bad[k] : "" } } }' "${2:?OUT}" ;;
  *) echo "usage: tools/oneshot/o24.sh build NAME | units | measure OUT [REPS] | summary OUT" >&2; exit 2 ;;
esac
