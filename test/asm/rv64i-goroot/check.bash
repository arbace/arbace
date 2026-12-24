#!/usr/bin/env bash
# rv64i's $GOROOT/test check (RV8; doc/asm/RISCV64-SURVEY.md "As built: RV8, the preparation"; a64i's AR24 the model), run by
# bin/rv64i goroot-check:
#   check.bash ROOT RV64I [--record] [--only LIST|PROGRAM,...] [--from N --count M] [--jobs N] [--keep] [--resume] [--build-only [--record|--verify]]
# The corpus: the run, rundir, buildrundir and runindir programs of goi's linux record (test/goi/check-linux-amd64.edn), in its
# order; --only a list (a program a line) or names; --from/--count a slice of it (1-based), for runs in pieces. Each program built
# for linux/riscv64 by TamaGo's go and run on rv64i (one.bash), --jobs at once (default 3); the rows in .tmp/rv64i/goroot/results.tsv,
# then judged (judge.ae) against test/asm/rv64i-goroot-results-riscv64.edn with the classes of test/asm/divergences-rv64i-goroot.edn
# and the known programs of test/asm/rv64i-goroot/known.edn; --record (a whole run) rewrites the record. --build-only builds the
# programs and stops (no rv64i needed): the built programs are kept in .tmp/rv64i/goroot/built/KEY, out of git, and a manifest of
# their digests, built.sha256 there; with --record (whole corpus) the manifest is written to test/asm/rv64i-goroot/built.sha256, with
# --verify the builds' digests are held to it (Go's toolchain is deterministic: the builds must be byte for byte the pinned ones, from a
# cold build cache and from any checkout; GOROOT is /root/tamago-go's path in them). No riscv64 CPU is needed or used: the reference is the test's own standard (the golden .out,
# status 0), else gc's amd64 run on this host (one.bash): on a host that is not amd64 (queue 610: the arm64 VM) none, such a run's row
# `differs` ("no amd64 reference"), and a whole run's --record is refused there (--build-only --record is any host's).
# The harness's own test (no rv64i): RV64I_GOROOT_TARGET=amd64 builds the programs for amd64 and RV64I=a plain runner (test/asm/rv64i-goroot/
# plain.bash: `plain.bash run --stats EXE ARG...` runs EXE), in a checkout copy (RV64I_GOROOT_W a scratch work directory): every row
# then passes or is gc's own (class :gc-amd64), the plumbing run end to end; never recorded into the checkout.
set -uo pipefail
root=$1 rv64i=$2; shift 2
rec= only= from=1 count= jobs=3 keep= resume= bonly= verify=
while [ $# -gt 0 ]; do
  case $1 in
    --record) rec=1; shift ;;
    --only) only=$2; shift 2 ;;
    --from) from=$2; shift 2 ;;
    --count) count=$2; shift 2 ;;
    --jobs) jobs=$2; shift 2 ;;
    --keep) keep=1; shift ;;
    --resume) resume=1; shift ;;
    --build-only) bonly=1; shift ;;
    --verify) verify=1; shift ;;
    *) echo "rv64i goroot-check: unknown argument $1" >&2; exit 2 ;;
  esac
done
if [ -n "$rec" ] && [ -z "$bonly" ]; then
  case $(uname -m) in x86_64|amd64) ;; *) echo "rv64i goroot-check: --record needs an amd64 host (gc's amd64 run is the reference; this is $(uname -m))" >&2; exit 2 ;; esac
fi
export GOROOT=${ARBACE_GOROOT:?TamaGo go1.27.1 (ARBACE_GOROOT)} RV64I=$rv64i
export W=${RV64I_GOROOT_W:-$root/.tmp/rv64i/goroot} GOCACHE=${RV64I_GOCACHE:-$root/.tmp/rv64i/gocache}
mkdir -p "$W" "$GOCACHE"
genv=(GOROOT="$GOROOT" GOTOOLCHAIN=local GOFLAGS= GOENV=off GOPROXY=off GOEXPERIMENT= CGO_ENABLED=0 GOOS=linux GOCACHE="$GOCACHE")
# std's export data as Go's test driver lists it (stdlibImportcfg), for linux/riscv64 (the programs) and linux/amd64 (the reference)
for a in riscv64 amd64; do
  f=$W/importcfg; [ $a = riscv64 ] || f=$W/importcfg.$a
  ae=(GOARCH=$a); [ $a = amd64 ] && ae+=(GOAMD64=v1)
  (cd "$W" && env "${genv[@]}" "${ae[@]}" "$GOROOT/bin/go" list -export -f '{{if .Export}}packagefile {{.ImportPath}}={{.Export}}{{end}}' std) > "$f.tmp" \
    && mv "$f.tmp" "$f" || { echo "FAIL: rv64i goroot-check: go list -export std ($a)" >&2; exit 1; }
done
TAGS="$(cd "$W" && env "${genv[@]}" GOARCH=riscv64 "$GOROOT/bin/go" list -f '{{join context.ReleaseTags " "}} {{join context.ToolTags " "}}' runtime) linux riscv64 gc test_run"
export TAGS
# the guest's GOROOT (RV9+): the go command and its tools for linux/riscv64, which the programs that run go run on rv64i
export RV64I_GUEST_GOROOT=${RV64I_GUEST_GOROOT:-$(GUEST_GOROOT_GOCACHE=$GOCACHE bash "$root/bin/lib/rv64i/guest-goroot.bash" "$root" riscv64)}
mkdir -p "$W/guest-config/go/telemetry"; echo off > "$W/guest-config/go/telemetry/mode"
# the built programs kept (W/built/KEY): KEY the hash of the Go tree's pin (seed/goroot.sha256, VERSION), the corpus's ($GOROOT/test's
# pin, goi's linux record) and one.bash, which builds them; other keys' directories removed; RV64I_GOROOT_NOCACHE=1 builds them all
if [ -z "${RV64I_GOROOT_NOCACHE:-}" ]; then
  key=$({ cat "$root/seed/goroot.sha256" "$root/seed/goroot-test.sha256" "$GOROOT/VERSION" "$root/test/goi/check-linux-amd64.edn" "$root/test/asm/rv64i-goroot/one.bash"; echo "${RV64I_GOROOT_TARGET:-}"; } | sha256sum | cut -c1-20)
  for o in "$W"/built/*; do [ -e "$o" ] && [ "$o" != "$W/built/$key" ] && rm -rf "$o"; done
  export RV64I_GOROOT_BUILT=$W/built/$key
fi
# the programs known over rv64i's budget (known.edn's :speed rows), not run on rv64i
sed -n 's/^ *\["\([^"]*\)" :speed .*/\1/p' "$root/test/asm/rv64i-goroot/known.edn" > "$W/speed.txt"
export RV64I_GOROOT_SPEED=$W/speed.txt
# the corpus
sed -n 's/^ \["\([^"]*\)" :.*/\1/p' "$root/test/goi/check-linux-amd64.edn" | while read -r p; do
  k=$(awk 'NF==0{next} /^\/\/go:build/{next} /^\/\/ \+build/{next} {sub(/^\/\/ ?/, ""); print $1; exit}' "$GOROOT/test/$p" 2>/dev/null)
  case $k in run|rundir|buildrundir|runindir) echo "$p" ;; esac
done > "$W/corpus.txt"
[ -s "$W/corpus.txt" ] || { echo "FAIL: rv64i goroot-check: no program of test/goi/check-linux-amd64.edn found under $GOROOT/test" >&2; exit 1; }
if [ -n "$only" ]; then
  if [ -f "$only" ]; then grep -v '^#' "$only" | grep . > "$W/list.txt"; else tr ',' '\n' <<< "$only" > "$W/list.txt"; fi
else
  tail -n +"$from" "$W/corpus.txt" | head -n "${count:-1000000}" > "$W/list.txt"
fi
n=$(wc -l < "$W/list.txt")
echo "rv64i goroot-check: $n of $(wc -l < "$W/corpus.txt") programs, $jobs at once"
if [ -n "$bonly" ]; then
  # the builds alone: one.bash with RV64I=/bin/false, which fails every run (its rows are discarded)
  [ -n "${RV64I_GOROOT_BUILT:-}" ] || { echo "rv64i goroot-check: --build-only needs the cache (no RV64I_GOROOT_NOCACHE)" >&2; exit 2; }
  rm -rf "$W/b"; mkdir -p "$W/res"
  t0=$SECONDS
  RV64I=/bin/false RV64I_GOROOT_TMO=1 RV64I_GOROOT_BUILDONLY=1 xargs -P "$jobs" -n 1 bash "$root/test/asm/rv64i-goroot/one.bash" < "$W/list.txt"
  nb=0 nbad=0
  while read -r p; do
    if [ -f "$RV64I_GOROOT_BUILT/${p//\//__}.exe" ]; then nb=$((nb + 1)); else nbad=$((nbad + 1)); fi
  done < "$W/list.txt"
  (cd "$RV64I_GOROOT_BUILT" && sha256sum -- *.exe | LC_ALL=C sort -k2) > "$W/built.sha256" \
    || { echo "FAIL: rv64i goroot-check: no digests of the built programs" >&2; exit 1; }   # never an empty manifest recorded
  pin=$root/test/asm/rv64i-goroot/built.sha256
  if [ -n "$rec" ]; then
    [ -z "$only" ] && [ "$from" = 1 ] && [ -z "$count" ] || { echo "rv64i goroot-check: --record needs the whole corpus" >&2; exit 2; }
    { echo "# rv64i's \$GOROOT/test programs built for linux/riscv64 (bin/rv64i goroot-check --build-only --record): the SHA-256 of each built program, by TamaGo's"
      echo "# go1.27.1 at /root/tamago-go with the driver's flags (test/asm/rv64i-goroot/one.bash), the Go cache cold or warm, the checkout any."
      cat "$W/built.sha256"; } > "$pin"
    echo "rv64i goroot-check: recorded $nb digests into test/asm/rv64i-goroot/built.sha256"
  fi
  if [ -n "$verify" ]; then
    if grep -v '^#' "$pin" | diff -q - "$W/built.sha256" > /dev/null; then echo "rv64i goroot-check: the builds are the pinned ones ($nb digests)"
    else echo "FAIL: rv64i goroot-check: the builds differ from test/asm/rv64i-goroot/built.sha256: $(grep -v '^#' "$pin" | diff - "$W/built.sha256" | grep -c '^[<>]') lines"; exit 1; fi
    # the control goroot-5: the same manifest with one digest changed must differ from the builds
    if grep -v '^#' "$pin" | sed '1s/^./0/;1s/^00/01/' | diff -q - "$W/built.sha256" > /dev/null; then echo "FAIL: control goroot-5: a changed digest passes"; exit 1
    else echo "control goroot-5: fails as it must (the manifest with its first digest changed differs from the builds)"; fi
  fi
  echo "rv64i goroot-check: built $nb programs ($nbad not built: build failures and constraint-excluded programs), $(du -sh "$RV64I_GOROOT_BUILT" | cut -f1), digests in $W/built.sha256, $((SECONDS - t0)) s"
  exit 0
fi
# --resume: the rows of an earlier run of the same tree kept (a whole corpus run in pieces, then judged as one), the rest run
[ -n "$resume" ] || rm -rf "$W/res"
rm -rf "$W/b"; mkdir -p "$W/res"
t0=$SECONDS
while read -r p; do [ -f "$W/res/${p//\//__}.tsv" ] || echo "$p"; done < "$W/list.txt" > "$W/todo.txt"
echo "rv64i goroot-check: $(wc -l < "$W/todo.txt") to run"
xargs -r -P "$jobs" -n 1 bash "$root/test/asm/rv64i-goroot/one.bash" < "$W/todo.txt"
while read -r p; do f=$W/res/${p//\//__}.tsv; if [ -f "$f" ]; then cat "$f"; else printf '%s\tmissing\tno row\t\n' "$p"; fi; done < "$W/list.txt" > "$W/results.tsv"
[ -n "$keep" ] || rm -rf "$W/b"
echo "rv64i goroot-check: $n programs in $((SECONDS - t0)) s"
partial=; { [ -n "$only" ] || [ "$from" != 1 ] || [ -n "$count" ]; } && partial=1
[ -z "$rec" ] || [ -z "$partial" ] || { echo "rv64i goroot-check: --record needs the whole corpus" >&2; exit 2; }
# the rule and its control goroot-4: rv64i's budget is CPU time, not the wall clock. helloworld.go with RV64I a shim that sleeps 3 s and
# then runs rv64i, under RV64I_GOROOT_TMO=2: 3 s of wall time, almost no CPU time, so it passes (a wall budget would time it out); with a
# shim that spins on the CPU, it is over its 2 s of CPU time: timeout, as it must
rules=0 rw=$W/rule
printf '#!/bin/sh\n%s 3\nexec "%s" "$@"\n' "$(command -v sleep)" "$RV64I" > "$W/rv64i-sleep"; printf '#!/bin/sh\nwhile :; do :; done\n' > "$W/rv64i-spin"; chmod +x "$W/rv64i-sleep" "$W/rv64i-spin"
tmo_run() { rm -rf "$rw"; mkdir -p "$rw"; cp "$W/importcfg" "$W/importcfg.amd64" "$rw/"; W=$rw RV64I=$1 RV64I_GOROOT_TMO=2 RV64I_GOROOT_SPEED=/dev/null bash "$root/test/asm/rv64i-goroot/one.bash" helloworld.go; cut -f2 "$rw/res/helloworld.go.tsv" 2>/dev/null; }
r3=$(tmo_run "$W/rv64i-sleep") r4=$(tmo_run "$W/rv64i-spin"); rm -rf "$rw" "$W/rv64i-sleep" "$W/rv64i-spin"
if [ "$r3" = pass ]; then echo "rv64i goroot-check: rule: rv64i's budget is CPU time (helloworld.go after 3 s of sleep under RV64I_GOROOT_TMO=2: pass)"
else echo "FAIL: rv64i goroot-check: rule: helloworld.go after 3 s of sleep under RV64I_GOROOT_TMO=2: ${r3:-no row}, not pass (a wall-clock budget?)"; rules=1; fi
if [ "$r4" = timeout ]; then echo "control goroot-4: fails as it must (rv64i spinning on the CPU under RV64I_GOROOT_TMO=2: timeout)"
else echo "FAIL: control goroot-4: rv64i spinning on the CPU under RV64I_GOROOT_TMO=2: ${r4:-no row}, not timeout"; rules=1; fi
. "$root/bin/lib/tools.bash"
arbace_tool -e "(do (load-file \"$root/test/asm/rv64i-goroot/judge.ae\") nil)" \
  -e "(asm.rv64i-goroot/main \"$root\" \"$W\" \"$W/results.tsv\" \"${rec:-}\" \"${partial:-}\")" || exit 1
[ $rules = 0 ]
