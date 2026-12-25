#!/usr/bin/env bash
# rv64i's check (RV7; doc/asm/RISCV64-SURVEY.md, "As built: RV7, the core"): bin/rv64i check [--record] [--only NAME,...].
# test/asm/rv64i/'s programs (each self-checking: its header's `# exit:` and `# stdout:` its verdict, `# with:` its other
# sources) assembled and linked by Arbace's riscv64 assembler and linker for AOT (arbace.asm.link build: WORK/NAME) and laid
# out for eval (arbace.asm.riscv64.eval: WORK/NAME.eval, WORK/NAME.forms), both RV64GC; each run on rv64i both ways
# (WORK/NAME.aot.*, WORK/NAME.eval.*), its forms against its decoded words (WORK/NAME.fc); the controls of
# test/asm/rv64i/controls.txt, each of which must fail; judged by test/asm/rv64i/judge.ae against test/asm/rv64i/known.edn
# (--record writes it; --only: those programs, judged on what ran, the controls of the others not run).
# --relax (RVS48 (b), RVS80): both routes assembled with +relax and linked with RV6's relaxation (AOT: arbace.asm.riscv64.link;
# eval: its placeholders where the relaxation put them, as it left them), judged against known-relax.edn, with the controls of
# controls-relax.txt beside (the eval's forms laid out blind to the relaxation, against the relaxed AOT build); --no-relax: those
# objects linked with --no-relax (the alignments still shrunk), against known-no-relax.edn. Each mode its own work directory.
set -euo pipefail
root=$1; shift
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
export REPR_ASM_RISCV64_TABLE=$root/asm/riscv64/table.edn
record= only= mode=
while [ $# -gt 0 ]; do case $1 in
  --record) record=1; shift ;;
  --only) only=$2; shift 2 ;;
  --relax) mode=relax; shift ;;
  --no-relax) mode=no-relax; shift ;;
  *) echo "bin/rv64i check [--relax|--no-relax] [--record] [--only NAME,...]" >&2; exit 2 ;; esac; done
[ -z "$only" ] || [ -z "$record" ] || { echo "rv64i check: --record records the whole set: no --only" >&2; exit 2; }
d=$root/test/asm/rv64i
work=$root/.tmp/rv64i/check${mode:+-$mode}; rm -rf "$work"; mkdir -p "$work"
known=known${mode:+-$mode}.edn ctls=controls.txt
[ "$mode" = relax ] && ctls="controls.txt controls-relax.txt"
t0=$SECONDS
for f in "$d"/*.s; do n=${f##*/}; n=${n%.s}
  if [ -n "$only" ]; then case ",$only," in *",$n,"*) ;; *) continue ;; esac; fi
  printf '%s\t%s\n' "$n" "$f"; done > "$work/list"
[ -s "$work/list" ] || { echo "rv64i check: no program" >&2; exit 2; }
arbace_tool -m arbace.asm.link build "$work/list" "$work" - riscv64 $mode > "$work/build-aot.log" 2>&1 & p1=$!
arbace_tool -m arbace.asm.riscv64.eval build "$work/list" "$work" $mode > "$work/build-eval.log" 2>&1 & p2=$!
s1=0; wait $p1 || s1=$?; s2=0; wait $p2 || s2=$?
grep -h -v 'recur arg\|Auto-boxing' "$work/build-aot.log" "$work/build-eval.log" || true
[ $s1 = 0 ] && [ $s2 = 0 ] || { echo "FAIL: rv64i check: the builds failed (AOT $s1, eval $s2)"; exit 1; }
"$root/bin/rv64i" claimed > "$work/claimed.txt"
exe=${RV64I_EXE:-$root/.tmp/rv64i/rv64i}
# every run's /tmp is a directory of its own, WORK/tmp/NAME.TAG (RV64I_TMPDIR, emu.MapTmp: RV7's torture triage), unless the run's
# environment names another
# each run's standard input an empty file (emu-protect-1223: control c1's injected alu-imm reads its descriptor 0, and the runs of the
# controls after it, read from the controls' list on the loop's standard input, were lost: left)
: > "$work/empty.stdin"
run() { # run NAME TAG [ENV...] -- ARGS...: WORK/NAME.TAG.{out,err,status}
  local n=$1 tag=$2 st=0; shift 2
  mkdir -p "$work/tmp/$n.$tag"
  (cd "$work" && env RV64I_TMPDIR="$work/tmp/$n.$tag" "$@" < "$work/empty.stdin" > "$n.$tag.out" 2> "$n.$tag.err") || st=$?
  echo "$st" > "$work/$n.$tag.status"
}
# linux-tmp's confinement (RV7's torture triage): its file in the run's own directory and none in the host's /tmp, else status 99
tmp_confined() { # NAME TAG
  local n=$1 tag=$2
  [ -f "$work/$n.$tag.status" ] || return 0
  if [ -e /tmp/rv64i-tmp-probe ] || [ "$(cat "$work/tmp/$n.$tag/rv64i-tmp-probe" 2>/dev/null)" != ok ]; then
    echo "rv64i check: $n ($tag): /tmp not confined (the host's /tmp/rv64i-tmp-probe, or no file in $work/tmp/$n.$tag)" >&2
    echo 99 > "$work/$n.$tag.status"
  fi
}
while IFS=$'\t' read -r n c _; do
  [ "$c" = built ] || continue
  # executable, as a link leaves them on Linux (crt-dirfd-1225: the linux-exec programs execve themselves, EACCES else)
  chmod +x "$work/$n"; if [ -f "$work/$n.eval" ]; then chmod +x "$work/$n.eval"; fi
  run "$n" aot GOMAXPROCS=1 timeout 60 "$exe" run --coverage "$n.cov" "./$n"
  if [ -f "$work/$n.forms" ]; then
    run "$n" eval GOMAXPROCS=1 timeout 60 "$exe" run --forms "$n.forms" "./$n.eval"
    "$exe" forms-check "$work/$n" "$work/$n.forms" > "$work/$n.fc" || true
  fi
  if [ "$n" = linux-tmp ]; then tmp_confined "$n" aot; tmp_confined "$n" eval; fi
done < "$work/build.tsv"
# the controls (ID KIND SUBJECT REF): inject (SUBJECT's AOT run under RV64I_INJECT=REF), eval-inject (its eval run under it,
# held to its AOT run), forms (SUBJECT's forms against REF's executable), verdict (SUBJECT's run, REF's verdict),
# eval-verdict (SUBJECT's eval run, REF's verdict), tmp-missing (SUBJECT's AOT run with its /tmp the missing directory WORK/tmp/REF);
# --relax's relax-blind-forms (SUBJECT's forms laid out blind to the relaxation, WORK/blind/, against its relaxed AOT executable) and
# relax-blind-run (their eval run held to its AOT run)
if [ "$mode" = relax ]; then
  grep -v '^#' "$d/controls-relax.txt" | awk 'NF == 4 { print $3 }' | sort -u | while read -r subj; do
    grep -P "^$subj\t" "$work/list" || true; done > "$work/blind.list"
  mkdir -p "$work/blind"
  [ -s "$work/blind.list" ] && arbace_tool -m arbace.asm.riscv64.eval build "$work/blind.list" "$work/blind" relax-blind 2>&1 |
    grep -v 'recur arg\|Auto-boxing' || true
fi
cat $(for c in $ctls; do echo "$d/$c"; done) | while read -r id kind subj ref; do
  case $id in ''|'#'*) continue ;; esac
  [ -f "$work/$subj" ] || continue
  case $kind in
    inject) run "$subj" "inject-$id" RV64I_INJECT=$ref GOMAXPROCS=1 timeout 60 "$exe" run "./$subj" ;;
    eval-inject) run "$subj" "inject-$id" RV64I_INJECT=$ref GOMAXPROCS=1 timeout 60 "$exe" run --forms "$subj.forms" "./$subj.eval" ;;
    forms) [ -f "$work/$ref" ] && { "$exe" forms-check "$work/$ref" "$work/$subj.forms" > "$work/$subj.forms-$id" || true; } ;;
    verdict|eval-verdict) ;;
    tmp-missing) run "$subj" "inject-$id" RV64I_TMPDIR="$work/tmp/$ref" GOMAXPROCS=1 timeout 60 "$exe" run "./$subj" ;;
    relax-blind-forms) [ -f "$work/blind/$subj.forms" ] && { "$exe" forms-check "$work/$subj" "$work/blind/$subj.forms" > "$work/$subj.forms-$id" || true; } ;;
    relax-blind-run) [ -f "$work/blind/$subj.forms" ] && run "$subj" "blind-$id" GOMAXPROCS=1 timeout 10 "$exe" run --forms "blind/$subj.forms" "./blind/$subj.eval" ;;
    *) echo "FAIL: rv64i check: control $id: no kind $kind"; exit 1 ;;
  esac
done
cat "$work"/*.cov 2>/dev/null > "$work/executed.txt" || true
echo "rv64i check: $(wc -l < "$work/list" | tr -d ' ') programs built and run in $((SECONDS - t0)) s"
arbace_tool -e "(do (load-file \"$d/judge.ae\") nil)" \
  -e "(asm.rv64i-judge/main \"$work\" \"$d\" \"${record:-}\" \"${only:+partial}\" \"$known\" \"$ctls\")"
