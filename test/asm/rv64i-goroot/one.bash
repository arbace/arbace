#!/usr/bin/env bash
# One program of rv64i's $GOROOT/test check (RV8, doc/asm/RISCV64-SURVEY.md "As built: RV8, the preparation"; a64i's one.bash,
# AR24, the model):
#   one.bash PROGRAM
# with RV64I (rv64i's driver: `RV64I run --stats EXE [ARG...]`, the last line of its stderr `rv64i: N instructions in ...`), GOROOT
# (TamaGo's go1.27.1, its test/ the corpus), W (the work directory, RV64I_GOROOT_W of check.bash: W/importcfg and W/importcfg.amd64, std's export data for
# linux/riscv64 and linux/amd64 as Go's test driver lists it), GOCACHE and RV64I_GOROOT_TMO (rv64i's budget in seconds of CPU
# time, default 120) in the environment. PROGRAM (a run, rundir, buildrundir or runindir test) is built for linux/riscv64 as
# cmd/internal/testdir builds it (go tool compile and link with the driver's flags; go build for a run with flags or arguments; go
# build . in a module for runindir) and run on rv64i in $GOROOT/test (runindir: in its copy) with the driver's environment, stdin
# empty. There is no riscv64 CPU: the reference is the test's own standard, as Go's driver judges a run (status 0, standard output
# and error the golden .out, or none), and, where rv64i's run does not meet it, gc's own run of the same program built for
# linux/amd64 and run natively on this host (built then, not before). Writes W/res/ID.tsv, one row PROGRAM<TAB>RAW<TAB>DETAIL<TAB>STATS:
#   pass        rv64i's run meets the test's standard
#   ref         rv64i's run equal to the amd64 run (status, stdout byte for byte, stderr up to the goroutines' traces, a [signal]
#               line's addresses masked), neither meeting the standard (DETAIL why: gc's own run on amd64)
#   differs     rv64i's run meets no standard and is not equal to the amd64 run (DETAIL what; the arch-dependent ones are
#               classed by reason in test/asm/rv64i-goroot/known.edn, rv64i's faults likewise as pending); on a host that is not
#               amd64 (queue 610: the arm64 VM) there is no amd64 run: rv64i's run meets no standard, DETAIL "no amd64 reference"
#   timeout     rv64i over its budget, CPU time (the amd64 run, when it was made, within its own)
#   speed       not run on rv64i: known over its budget (RV64I_GOROOT_SPEED, known.edn's :speed rows)
#   build       the build failed; constraint: the program's //go:build excludes linux/riscv64 (the driver's shouldTest)
#   skip        the action sets -goexperiment or -godebug (as goi's check), or gc's amd64 run timed out
# STATS: rv64i's seconds and instructions (and the amd64 run's, when made).
set -uo pipefail
p=$1
g=$GOROOT/test/$p
id=${p//\//__}
t=$W/b/$id
rm -rf "$t"; mkdir -p "$t" "$W/res"
row() { printf '%s\t%s\t%s\t%s\n' "$p" "$1" "$2" "${3:-}" > "$W/res/$id.tsv"; rm -rf "$t"; exit 0; }
GOCACHE=${GOCACHE:?GOCACHE}
genv() { echo GOROOT="$GOROOT" GOTOOLCHAIN=local GOFLAGS= GOENV=off GOPROXY=off GOEXPERIMENT= CGO_ENABLED=0 GOOS=linux GOARCH="$1" GOCACHE="$GOCACHE" ${2:+GOAMD64=v1}; }
renv=(STDLIB_IMPORTCFG="$W/importcfg" GOENV=off GOFLAGS= GOROOT="$GOROOT" PATH="$GOROOT/bin:$PATH")
# rv64i's run (RV9+): the go command a program runs is the guest's own (RV64I_GUEST_GOROOT, bin/lib/rv64i/guest-goroot.bash: go and
# its tools built for linux/riscv64; a host executable is ENOEXEC in the guest), its cache the check's, its configuration directory the
# check's own (W/guest-config: Go's telemetry off, so no counter file reaches the host's ~/.config and no telemetry child starts), its
# PATH the guest's bin/ alone: no host executable can run in the guest, so none is named (the go command's -buildvcs=auto then omits the
# VCS stamp when git is not found, as on a machine without git, rather than fail on the host's git: the guest's /tmp is in the checkout)
xenv=(STDLIB_IMPORTCFG="$W/importcfg" GOENV=off GOFLAGS= GOROOT="${RV64I_GUEST_GOROOT:-$GOROOT}" PATH="${RV64I_GUEST_GOROOT:-$GOROOT}/bin"
      XDG_CONFIG_HOME="$W/guest-config")
timeout_cmd=$(command -v timeout)

# the action line (cmd/internal/testdir: the first non-empty line not a build constraint, its // dropped), split as splitQuoted
act=$(awk 'NF==0{next} /^\/\/go:build/{next} /^\/\/ \+build/{next} {sub(/^\/\/ ?/, ""); print; exit}' "$g")
w=(); while IFS= read -r x; do w+=("$x"); done < <(printf '%s\n' "$act" | xargs printf '%s\n' 2>/dev/null)
kind=${w[0]:-}; set -- "${w[@]:1}"
tmo=10 flags=() single= modv=1.14
while [ $# -gt 0 ] && [ "${1#-}" != "$1" ]; do
  case $1 in
    -t) tmo=$2; shift 2 ;;
    -s) single=1; shift ;;
    -gomodversion) modv=$2; shift 2 ;;
    -goexperiment|-godebug) row skip "the action sets ${1#-}: $act" ;;
    *) flags+=("$1"); shift ;;
  esac
done
args=("$@")

# the driver's shouldTest: each //go:build line before the package clause, its tags those the driver's context matches for
# linux/riscv64 without cgo (Go's release tags, the toolchain's goexperiment tags, linux, riscv64, gc, test_run)
while IFS= read -r line; do
  e=${line#//go:build }
  ex=$(printf '%s' "$e" | sed -E 's/[A-Za-z0-9_.]+/ & /g' | awk -v tags=" $TAGS " '{ for (i = 1; i <= NF; i++) if ($i ~ /^[A-Za-z0-9_.]+$/) $i = (index(tags, " " $i " ") ? 1 : 0); print }')
  [ $(( ex )) = 1 ] || row constraint "$line"
done < <(awk '/^package /{exit} /^\/\/go:build /{print}' "$g")

# build ARCH: the program built for linux/ARCH as the driver builds it, into $t/ARCH/a.exe (build.log beside); sets bexe and brdir
# (the run's working directory); returns 1 on a failed build
build() {
  local arch=$1 bt=$t/$1 icfg dir=$GOROOT/test
  mkdir -p "$bt"; bexe=$bt/a.exe brdir=$GOROOT/test
  # RV64I_GOROOT_TARGET: the harness's own test (check.bash's header): the "riscv64" build targets another architecture (amd64) and
  # RV64I is a plain runner of it, so the plumbing (classes, records, controls, rules) runs without rv64i
  [ "$arch" = riscv64 ] && arch=${RV64I_GOROOT_TARGET:-riscv64}
  icfg=$W/importcfg; [ "$arch" = riscv64 ] || icfg=$W/importcfg.$arch
  local ge; ge=$(genv "$arch" "$([ "$arch" = amd64 ] && echo 1)")
  case $kind in
    run)
      if [ ${#flags[@]} = 0 ] && [ ${#args[@]} = 0 ]; then
        (cd "$dir" && env $ge "$GOROOT/bin/go" tool compile -p=main -importcfg="$icfg" -o "$bt/pkg.a" "$p" &&
          env $ge "$GOROOT/bin/go" tool link -s -w -buildid=test -o "$bexe" -importcfg="$icfg" "$bt/pkg.a") > "$bt/build.log" 2>&1
      else
        # the driver's go run with the action's flags (GOPATH mode in $GOROOT/test, which has no go.mod); go run's files: the
        # program, then the arguments up to the first that is not a .go file (cmplxdivide.go's cmplxdivide1.go)
        local gofiles=("$p") ra=("${args[@]}")
        while [ ${#ra[@]} -gt 0 ] && [[ ${ra[0]} == *.go ]]; do gofiles+=("$(dirname "$p")/${ra[0]}"); ra=("${ra[@]:1}"); done
        (cd "$dir" && env $ge GO111MODULE=off "$GOROOT/bin/go" build ${flags[@]+"${flags[@]}"} -o "$bexe" "${gofiles[@]}") > "$bt/build.log" 2>&1
      fi ;;
    rundir)
      # each package of the .dir compiled in the files' order (one per file with -s), the last linked (its first file's object)
      local d=$GOROOT/test/${p%.go}.dir gf=() lf=() seen= i j f n k pk=() pf=() po fs ok=1
      for i in "${!flags[@]}"; do [ "${flags[$i]}" = -ldflags ] && { lf=("${flags[@]:$((i + 1))}"); gf=("${flags[@]:0:$i}"); seen=1; break; }; done
      [ -n "$seen" ] || gf=(${flags[@]+"${flags[@]}"})
      for f in $(cd "$d" && ls -1 | LC_ALL=C sort | grep '\.go$'); do
        n=$(sed -nE 's/^package ([[:alnum:]_]+).*/\1/p' "$d/$f" | head -1)
        k=-1; if [ -z "$single" ]; then for j in "${!pk[@]}"; do [ "${pk[$j]}" = "$n" ] && k=$j; done; fi
        if [ $k = -1 ]; then pk+=("$n"); pf+=("$f"); else pf[$k]="${pf[$k]} $f"; fi
      done
      cp "$icfg" "$bt/importcfg"
      for j in "${!pk[@]}"; do set -- ${pf[$j]}; printf '\npackagefile test/%s=%s' "${1%.go}" "$bt/test/${1%.go}.a" >> "$bt/importcfg"; done
      mkdir -p "$bt/test"; : > "$bt/build.log"
      for j in "${!pk[@]}"; do
        set -- ${pf[$j]}; fs=(); for f in "$@"; do fs+=("$d/$f"); done
        if [ "${pk[$j]}" = main ]; then po=(-p=main); else po=(-o "test/${1%.go}.a" -p "test/${1%.go}"); fi
        (cd "$bt" && env $ge "$GOROOT/bin/go" tool compile -e -D test -importcfg="$bt/importcfg" "${po[@]}" ${gf[@]+"${gf[@]}"} "${fs[@]}") >> "$bt/build.log" 2>&1 || { ok=; break; }
        if [ $j = $((${#pk[@]} - 1)) ]; then
          (cd "$bt" && env $ge "$GOROOT/bin/go" tool link -s -w -buildid=test -o "$bexe" -importcfg="$bt/importcfg" ${lf[@]+"${lf[@]}"} "${1%.go}.o") >> "$bt/build.log" 2>&1 || ok=
        fi
      done
      [ -n "$ok" ] ;;
    buildrundir)
      local d=$GOROOT/test/${p%.go}.dir gos=() asms=() f
      for f in $(cd "$d" && ls -1 | LC_ALL=C sort); do case $f in *.go) gos+=("$d/$f") ;; *.s) asms+=("$d/$f") ;; esac; done
      (cd "$bt" && set -e
       ah=()
       if [ ${#asms[@]} -gt 0 ]; then : > go_asm.h; env $ge "$GOROOT/bin/go" tool asm -p=main -gensymabis -o symabis "${asms[@]}"; ah=(-asmhdr go_asm.h -symabis symabis); fi
       env $ge "$GOROOT/bin/go" tool compile -p=main -e -D . -importcfg="$icfg" -o go.o ${ah[@]+"${ah[@]}"} "${gos[@]}"
       objs=(go.o)
       if [ ${#asms[@]} -gt 0 ]; then env $ge "$GOROOT/bin/go" tool asm -p=main -e -I . -o asm.o "${asms[@]}"; objs+=(asm.o); fi
       env $ge "$GOROOT/bin/go" tool pack c all.a "${objs[@]}"
       env $ge "$GOROOT/bin/go" tool link -s -w -buildid=test -o "$bexe" -importcfg="$icfg" all.a) > "$bt/build.log" 2>&1 ;;
    runindir)
      # -trimpath: the copy of the directory is in the work directory, whose path (the checkout's) must not reach the binary: the
      # driver's own is a temporary directory no test can name; -buildvcs=false (RV9): the work directory is inside the checkout's git
      # tree, so go build would stamp its commit and state (vcs.revision, vcs.modified) into the binary, the pin then the commit's
      local d=$GOROOT/test/${p%.go}.dir m
      m=$(basename "$d"); brdir=$bt/src/$m
      mkdir -p "$brdir"; cp -R "$d/." "$brdir/"; printf 'module %s\ngo %s\n' "$m" "$modv" > "$brdir/go.mod"
      (cd "$brdir" && env $ge GOPATH="$bt" "$GOROOT/bin/go" build -trimpath -buildvcs=false ${flags[@]+"${flags[@]}"} -o "$bexe" .) > "$bt/build.log" 2>&1 ;;
    *) row skip "not a run test: $kind" ;;
  esac
}

# the built programs kept by check.bash's key (the Go tree's and the corpus's pins, this script, RV64I_GOROOT_BUILT): a program
# built once is copied back, not built again (a runindir's copy of its directory is made again, the run's working directory)
bexe= brdir=
if [ -n "${RV64I_GOROOT_BUILT:-}" ] && [ -f "$RV64I_GOROOT_BUILT/$id.exe" ]; then
  mkdir -p "$t/riscv64"; bexe=$t/riscv64/a.exe; cp "$RV64I_GOROOT_BUILT/$id.exe" "$bexe"; brdir=$GOROOT/test
  if [ "$kind" = runindir ]; then
    d=$GOROOT/test/${p%.go}.dir m=$(basename "$d") brdir=$t/riscv64/src/$m
    mkdir -p "$brdir"; cp -R "$d/." "$brdir/"; printf 'module %s\ngo %s\n' "$m" "$modv" > "$brdir/go.mod"
  fi
else
  build riscv64 || row build "$(grep -v '^#' "$t/riscv64/build.log" | head -2 | tr '\n' ' ' | cut -c1-240)"
  if [ -n "${RV64I_GOROOT_BUILT:-}" ]; then mkdir -p "$RV64I_GOROOT_BUILT"; cp "$bexe" "$RV64I_GOROOT_BUILT/$id.exe.$$" && mv "$RV64I_GOROOT_BUILT/$id.exe.$$" "$RV64I_GOROOT_BUILT/$id.exe"; fi
fi
exe=$bexe rdir=$brdir
# check.bash --build-only: the builds alone
[ -z "${RV64I_GOROOT_BUILDONLY:-}" ] || row built ""

head_err() { awk '/^goroutine /{exit} {print}' "$1" | sed -E 's/^\[signal ([A-Z]+): (.*) code=0x[0-9a-f]+ addr=0x[0-9a-f]+ pc=0x[0-9a-f]+\]$/[signal \1: \2 code=X addr=X pc=X]/'; }
dg() { sha256sum | cut -c1-16; }

# speed: a program known over rv64i's budget (known.edn's :speed rows, RV64I_GOROOT_SPEED) is not run on rv64i
if grep -qxF "$p" "${RV64I_GOROOT_SPEED:-/dev/null}"; then row speed "known over rv64i's budget"; fi
# rv64i's budget (RV64I_GOROOT_TMO, 120 s) is its CPU time (ulimit -t: SIGXCPU, status 152), the wall clock only a cap of three times
# it; rv64i runs with GOMAXPROCS=1 (its guest sees one CPU whatever the host's). RV9+ (RVS110 (a), C's CS216): a program of
# test/asm/rv64i-goroot/budget.edn ("PROGRAM" SECONDS a line, RV64I_GOROOT_BUDGETS) has its measured budget there, unless
# RV64I_GOROOT_TMO is set (the rule's runs and the controls)
btmo=${RV64I_GOROOT_TMO:-$(sed -n "s|^[{ ]*\"$p\" \([0-9]*\).*|\1|p" "${RV64I_GOROOT_BUDGETS:-$(dirname "${BASH_SOURCE[0]}")/budget.edn}" 2>/dev/null | head -1)}
btmo=${btmo:-120}
s0=$(date +%s%N); ast=0
{ TIMEFORMAT='%3U %3S'; time (cd "$rdir" && ulimit -t "$btmo" && env "${xenv[@]}" PWD="$rdir" GOMAXPROCS=1 "$timeout_cmd" -k 5 $(( btmo * 3 )) "$RV64I" run --stats "$exe" ${args[@]+"${args[@]}"} > "$t/a.out" 2> "$t/a.raw" < /dev/null) ; } 2> "$t/a.time" || ast=$?
as=$(( ($(date +%s%N) - s0) / 1000000 ))
acs=$(awk 'END{printf "%d", ($1 + $2) * 1000 + 0.5}' "$t/a.time")
# rv64i's own line last on stderr (--stats): N instructions in ...
ins=$(tail -1 "$t/a.raw" | sed -nE 's/^rv64i: ([0-9]+) instructions in .*/\1/p')
if [ -n "$ins" ]; then sed '$d' "$t/a.raw" > "$t/a.err"; else cp "$t/a.raw" "$t/a.err"; fi
st="rv64i ${as}ms (cpu ${acs}ms, the budget's measure) ${ins:-?} instructions"
gold=$GOROOT/test/${p%.go}.out
# the digests for the negative controls (judge.ae): rv64i's status, stdout, stderr's head, all output; the golden's
printf '%s\t%s\t%s\t%s\t%s\n' "$ast" "$(dg < "$t/a.out")" "$(head_err "$t/a.err" | dg)" "$(cat "$t/a.out" "$t/a.err" | dg)" \
  "$(if [ -f "$gold" ]; then dg < "$gold"; else printf '' | dg; fi)" > "$W/res/$id.dig"
case $ast in 124|137|152) row timeout "rv64i over its budget of $btmo s of CPU time (rv64i's ${acs} ms)" "$st" ;; esac

# the standard (gc_ref_fails's rule: status 0; the golden .out, stdout then stderr, or no output; a golden that differs with both
# streams written taken as passing, their interleaving not known): why a run (status, out, err) does not meet it, or nothing
unmet() {
  local s=$1 o=$2 e=$3
  if [ "$s" != 0 ]; then echo "status $s"
  elif [ -f "$gold" ]; then
    if ! cat "$o" "$e" | cmp -s - "$gold" && { [ ! -s "$o" ] || [ ! -s "$e" ]; }; then echo "its output differs from the golden .out"; fi
  elif [ -s "$o" ] || [ -s "$e" ]; then echo "it writes output and the test has no golden .out"
  fi
}
why=$(unmet "$ast" "$t/a.out" "$t/a.err")
[ -n "$why" ] || row pass "" "$st"

# rv64i's run does not meet the standard: gc's own run of the program built for linux/amd64, natively (the reference of goi's
# check where the record has no .out), rv64i's held to it; on another host none (an amd64 executable does not run there)
case $(uname -m) in x86_64|amd64) ;; *) row differs "no amd64 reference on this host ($(uname -m)): $why" "$st" ;; esac
build amd64 || row build "the amd64 reference does not build: $(grep -v '^#' "$t/amd64/build.log" | head -2 | tr '\n' ' ' | cut -c1-200)"
cst=0
{ TIMEFORMAT='%3U %3S'; time (cd "$brdir" && env "${renv[@]}" PWD="$brdir" timeout -k 5 $((tmo * 3)) "$t/amd64/a.exe" ${args[@]+"${args[@]}"} > "$t/c.out" 2> "$t/c.err" < /dev/null) ; } 2> "$t/c.time" || cst=$?
cs=$(awk 'END{printf "%d", ($1 + $2) * 1000 + 0.5}' "$t/c.time")
case $cst in 124|137) row skip "gc's amd64 run timed out ($((tmo * 3)) s)" ;; esac
st="$st; amd64 ${cs}ms"
d=
if [ "$ast" != "$cst" ]; then d="status $ast, the amd64 run's $cst: $(head_err "$t/a.err" | grep . | tail -1 | cut -c1-160)"
elif ! cmp -s "$t/a.out" "$t/c.out"; then d="stdout differs from the amd64 run's: $(diff "$t/c.out" "$t/a.out" | grep '^[<>]' | head -2 | tr '\n' ' ' | cut -c1-200)"
elif [ "$(head_err "$t/a.err")" != "$(head_err "$t/c.err")" ]; then d="stderr differs from the amd64 run's: $(diff <(head_err "$t/c.err") <(head_err "$t/a.err") | grep '^[<>]' | head -2 | tr '\n' ' ' | cut -c1-200)"
fi
if [ -n "$d" ]; then
  [ -n "$ins" ] || d="$d; rv64i: $(grep '^rv64i: ' "$t/a.raw" | tail -1 | cut -c1-160)"
  # the amd64 run meeting the standard is the sharper fact: said first
  cw=$(unmet "$cst" "$t/c.out" "$t/c.err")
  row differs "${cw:+(amd64 does not meet it either: $cw) }$d" "$st"
fi
row ref "gc's own run on amd64: $why" "$st"
