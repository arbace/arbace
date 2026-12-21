#!/bin/bash
# needs: exe
# bin/gate --clean --only needed (test/gate/clean.ae; doc/GATE-SURVEY.md, "As built: --only needed"): which steps of an earlier clean
# run have something left to prove, on a fabricated tree, record and logs: every rule with its control (a step that must run beside
# one that may stand), the accept table and its staleness, the reuse of a standing producer's output, the refusal kept for the other
# selections, and the merged record. Seconds, no build.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/host.bash"
. "$root/bin/lib/tools.bash"
t=$(mktemp -d "$TMPDIR/clean-only.XXXXXX") || exit 1
trap 'rm -rf "${t:?}"' EXIT
fails=0 n=0
ok() { n=$((n + 1)); if [ "$2" = "$3" ]; then echo "ok   $1"; else echo "FAIL $1: expected '$2', got '$3'"; fails=$((fails + 1)); fi; }
R=$t/root L=$t/logs LR=$t/runs C=aaaaaaaabbbbbbbbccccccccddddddddeeeeeeee
B=$LR/$C.logs/gate P=$LR/$C
mkdir -p "$R/test/gate" "$R/arbace" "$R/go" "$R/data" "$R/dir" "$L/plan" "$B/plan" "$B/out"
sum() { (cd "$R" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs sha256sum) > "$1/files.sha256"; }
# the checkout as the base run had it
for f in data/a data/b data/c data/pin arbace/x.ae arbace/y.ae go/g.ae dir/old dir/gone; do echo "$f one" > "$R/$f"; done
cat > "$R/test/gate/steps.edn" <<'E'
{:groups {} :steps [{:name audit-now-ok :inputs ["data/b"] :cmd "true"} {:name audit-still-bad :inputs ["data/a"] :cmd "true"}]}
E
echo '{}' > "$R/test/gate/loads.edn"; echo 1 > "$R/test/gate/epoch"
sum "$B"
# what changed since: a, the namespace x, the pin, go/g.ae; dir/new came, dir/gone went
for f in data/a data/c data/pin arbace/x.ae go/g.ae; do echo "$f two" > "$R/$f"; done
echo new > "$R/dir/new"; rm "$R/dir/gone"; sum "$L"
printf '{:go "g1" :stage0 "s1" :ghc "h2"}\n' > "$L/hosts.edn"
row() { printf '%s\trun\tk\tfull\tc\t%s\t-\tno\t1\t-\t-\t-\tw\t-\t-\t%s\t%s\ttrue\n' "$1" "${3:--}" "${4:--}" "${2:-check}"; }
steps= ; : > "$L/plan.tsv"
# s NAME STATUS AUDIT: a check, its entry in the base's record; its material alike at both runs but the file lines (a changed), then
# what the caller changes; its path log and loads empty
s() {
  row "$1" check "${needs:--}" "${uses:--}" >> "$L/plan.tsv"
  steps="$steps {:step \"$1\" :kind :check :status $2 :audit $3}"
  local d
  for d in "$B" "$L"; do
    printf 'step %s\ndecl {:cmd "true", :inputs ["data/"]}\nlogic e test/gate/epoch\nhost stage0 s1\nhost prog p1\n' "$1" > "$d/plan/$1.inputs"
    (cd "$d" && sed -n 's/^\([0-9a-f]*\)  \(data.*\)/file \1 \2/p' files.sha256) >> "$d/plan/$1.inputs"
  done
  printf 'R\t%s/data/b\nS\t%s/data/a\nW\t%s/data/a\nD\t%s/data\nR\t/usr/lib/x\n' "$P" "$P" "$P" "$P" > "$B/$1.paths"; echo arbace/y > "$B/$1.loaded"
}
row b-go build >> "$L/plan.tsv"; printf 'R\t%s/go/g.ae\nR\t%s/arbace/x.ae\n' "$P" "$P" > "$B/b-go.paths"
row b-idle build >> "$L/plan.tsv"
s same :pass :ok; cp "$B/plan/same.inputs" "$L/plan/same.inputs"
s unread :pass :ok                                                          # a declared, only stat'ed and written: stands
s reads :pass :ok; printf 'R\t%s/data/a\n' "$P" >> "$B/reads.paths"            # the control: it read a, it must run
s runs-it :pass :ok; printf 'X\t%s/data/a\n' "$P" >> "$B/runs-it.paths"
s hashes :pass :ok; printf 'H\t%s/data/a\n' "$P" >> "$B/hashes.paths"
s other-root :pass :ok; printf 'R\t/elsewhere/data/a\n' >> "$B/other-root.paths" # the same name elsewhere: not the checkout's
s loads-x :pass :ok; echo arbace/x >> "$B/loads-x.loaded"
s lists :pass :ok; printf 'D\t%s/dir\n' "$P" >> "$B/lists.paths"
s read-gone :pass :ok; printf 'R\t%s/dir/gone\n' "$P" >> "$B/read-gone.paths"
s failed-before :fail :step-failed
s not-run-before :not-run :none
s absent-here :fail :none; steps=${steps/"absent-here\" :kind :check :status :fail"/"absent-here\" :kind :check :status :fail :exit absent"}
s new-cmd :pass :ok; sed -i 's/:cmd "true"/:cmd "true 2"/' "$L/plan/new-cmd.inputs"
s new-inputs :pass :ok; sed -i 's|:inputs \["data/"\]|:inputs ["data/" "dir/"]|' "$L/plan/new-inputs.inputs"
s new-env :pass :ok; echo 'env V unset' >> "$B/plan/new-env.inputs"; echo 'env V=1' >> "$L/plan/new-env.inputs"
s new-epoch :pass :ok; sed -i 's/^logic e/logic f/' "$L/plan/new-epoch.inputs"
s new-list :pass :ok; echo 'list l1 3' >> "$B/plan/new-list.inputs"; echo 'list l2 3' >> "$L/plan/new-list.inputs"
s new-pin :pass :ok; for d in "$B" "$L"; do sed -n 's/^\([0-9a-f]*\)  data.pin$/pin \1 data\/pin/p' "$d/files.sha256" >> "$d/plan/new-pin.inputs"; done
s new-go :pass :ok; echo 'host go g0' >> "$B/plan/new-go.inputs"; echo 'host go g1' >> "$L/plan/new-go.inputs"
s declares-go :pass :ok; echo 'host go g1' >> "$L/plan/declares-go.inputs"     # declared since, the base run's the same: stands
s declares-ghc :pass :ok; echo 'host ghc h2' >> "$L/plan/declares-ghc.inputs"  # declared since, the base run's another
s new-prog :pass :ok; sed -i 's/^host prog p1/host prog p2/' "$L/plan/new-prog.inputs" # a program host alone: stands
needs=b-go s new-prog-go :pass :ok; sed -i 's/^host prog p1/host prog p2/' "$L/plan/new-prog-go.inputs" # its build read go/g.ae
needs=b-go s same-prog-go :pass :ok                                          # the program the same: what its build read is in it
s no-log :pass :ok; rm "$B/no-log.paths"
s no-log-same :pass :ok; rm "$B/no-log-same.paths"; cp "$B/plan/no-log-same.inputs" "$L/plan/no-log-same.inputs"
s audit-now-ok :pass '"1 undeclared"'; sed -i '/^W/d' "$B/audit-now-ok.paths"
s audit-still-bad :pass '"1 undeclared"'
s audit-reads :pass '"1 undeclared"'; printf 'R\t%s/data/a\n' "$P" >> "$B/audit-reads.paths"
s acc.one :pass :ok; printf 'R\t%s/data/a\n' "$P" >> "$B/acc.one.paths"
s acc.two :pass :ok; printf 'R\t%s/data/a\nR\t%s/data/c\n' "$P" "$P" >> "$B/acc.two.paths" # accepted for a alone: it must run
s prod :pass :ok; printf 'R\t%s/data/a\n' "$P" >> "$B/prod.paths"; mkdir -p "$B/out/prod"; echo result > "$B/out/prod/r"
s prod2 :pass :ok; mkdir -p "$B/out/prod2"; echo result > "$B/out/prod2/r"
uses=prod/r,prod2/r s cons :fail :step-failed; echo "uses prod/r $(sha256sum < "$B/out/prod/r" | cut -c1-64)" >> "$B/plan/cons.inputs"
echo "uses prod2/r 0123456789abcdef" >> "$B/plan/cons.inputs"                   # its output is not the one cons passed with: rerun
uses=reads/r s cons-of-reads :pass :ok
printf '{:tag "t" :commit "%s" :date "d" :mode :full :status :failed :hosts {:go "g1" :stage0 "s1" :ghc "h1"}\n :steps [%s]}\n' "$C" "$steps" > "$t/base.edn"
accept() { printf '{:accept [%s]}\n' "$1" > "$R/test/gate/clean-accept.edn"; }
sel() { (ulimit -v 16777216; arbace_tool -p "$root/test" -m gate.clean select "$R" "$L" "$t/base.edn" "$LR" "$1" "$2") > "$t/$2.tsv" 2> "$t/$2.err"; }
of() { awk -F'\t' -v n="$1" '$2 == n {print $1}' "$t/checks.tsv"; }
why() { awk -F'\t' -v n="$1" '$2 == n {print $3}' "$t/checks.tsv"; }

accept '{:steps ["acc.*"] :files ["data/a"] :why "a is a comment here"} {:steps [prod] :files ["data/a"] :why "judged apart"}'
sel needed checks; ok "needed: the selection's status" 0 $?
for x in same unread other-root new-inputs declares-go new-prog same-prog-go no-log-same audit-now-ok acc.one; do ok "stands: $x" skip "$(of $x)"; done
for x in reads runs-it hashes loads-x lists read-gone failed-before not-run-before absent-here new-cmd new-env new-epoch new-list new-pin new-go declares-ghc \
  new-prog-go no-log audit-still-bad audit-reads acc.two cons cons-of-reads prod2; do ok "runs: $x" run "$(of $x)"; done
ok "a standing producer's output reused, by its digest" reuse "$(of prod)"
ok "the reason of one that read nothing changed" "passed clean at aaaaaaaa, stands: of the 7 files changed since aaaaaaaa it opened and loaded none (all run of d)" "$(why unread)"
ok "the reason of an accepted one names the table's" 1 "$(why acc.one | grep -c 'accepted (test/gate/clean-accept.edn): a is a comment here \[data/a\]')"
ok "an unchanged key keeps its words" 1 "$(why same | grep -c 'its key unchanged')"
sel needed builds; ok "the build a step to run needs" "run b-go;none b-idle;" "$(cut -f1,2 "$t/builds.tsv" | tr '\t\n' ' ;')"
# the other selections refuse as before: a step with another key not selected stops the run
sel failed checks; ok "failed alone: refused, keys moved" 1 $?
ok "and it names one needed lets stand" 1 "$(grep '^error' "$t/checks.tsv" | grep -c ' unread ')"
# the table cannot outlive its reason
accept '{:steps ["acc.*"] :files ["data/a"] :why "w"} {:steps [prod] :files ["data/a"] :why "w"} {:steps [unread] :files ["data/a"] :why "w"}'
sel needed checks; ok "an entry that holds no step up: an error" 2 $?
accept '{:steps ["acc.*" prod] :files ["data/a" "data/b"] :why "w"}'
sel needed checks; ok "a file no step it holds up read: an error" "2 file data/b" "$? $(grep -o 'file data/b' "$t/checks.tsv")"
accept '{:steps ["acc.*" prod] :files ["data/a"]}'
sel needed checks; ok "no reason given: an error" 2 $?
accept ''; sel needed checks; ok "no table: the steps run" "0 run run" "$? $(of acc.one) $(of prod)"
# the merge
accept '{:steps ["acc.*" prod] :files ["data/a"] :why "w"}'; sel needed checks
newrec() { local s= x; for x in $(awk -F'\t' '$1 == "run" {print $2}' "$t/checks.tsv"); do
    case $x in absent-here) s="$s {:step \"$x\" :status :fail :exit absent :audit :none}" ;; reads) s="$s {:step \"$x\" :status $1 :audit :ok}" ;; *) s="$s {:step \"$x\" :status :pass :audit :ok}" ;; esac; done
  printf '{:tag "t" :commit "ffff" :date "e" :mode :full :status :passed :hosts {} :steps [%s {:step "unread" :status :skip}]}\n' "$s" > "$L/clean-record.run.edn"; }
merge() { (ulimit -v 16777216; arbace_tool -p "$root/test" -m gate.clean merge "$t/base.edn" "$L/clean-record.run.edn" needed new.logs "$t/out.edn") > "$t/merge.log" 2>&1; }
entry() { grep -oE "\{[^{}]*:step \"$1\"[^{}]*\}" "$t/out.edn"; }
newrec :pass; merge; ok "merge: every step passed or stands, one absent here" "0 :status :passed" "$? $(grep -oE '^ :status :[a-z]+' "$t/out.edn" | tr -s ' ' | sed 's/^ //')"
ok "a step that stands keeps its run, with the reason" 1 "$(entry unread | grep ':run 0' | grep -c ':stands "stands: of the 7')"
ok "a step that ran is the new run's" 1 "$(entry reads | grep -v ':stands' | grep -c ':run 1')"
ok "an audit judged again: ok, what it was, whose declarations" 1 "$(entry audit-now-ok | grep ':audit :ok' | grep ':audit-was "1 undeclared"' | grep -c ':audit-rejudged "ffff"')"
ok "an unchanged step: no reason added" 0 "$(entry same | grep -c ':stands')"
newrec :fail; merge; ok "merge: a step that failed fails the record" "1 :status :failed" "$? $(grep -oE '^ :status :[a-z]+' "$t/out.edn" | tr -s ' ' | sed 's/^ //')"
if [ "$fails" = 0 ]; then echo "clean-only-test: $n checks ok"; else echo "clean-only-test: $fails of $n FAILED"; [ -n "${KEEP:-}" ] && trap - EXIT && echo "$t"; exit 1; fi
