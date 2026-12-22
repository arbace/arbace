#!/bin/bash
# needs: exe
# DH2 (doc/go/BUILD.md, "c2j's units kept by their keys"; arbace.c2j.units): c2j over small namespaces alone (the fixtures
# test/c2j/units/ and test/c2j/line-shift/, arbace.walk, arbace.zip) without the store and with one of its own. On ARBACE_HOST_EXE
# (stage 0), three to four minutes, at most two processes at once (cap them as the caller's: GOMEMLIMIT, ulimit -v).
#   (1) cold    two runs at once into one empty store: each tree the storeless run's byte for byte, one of them with the nodes
#               holding the fields the key lists alone (ARBACE_C2J_KEYED_FIELDS: a field the emission reads and the key does not
#               list shows); no unfinished file left; no unit that cannot be kept
#   (2) warm    after a byte of one entry is changed: that entry refused by its digest, its unit alone emitted, the entry as it
#               was again; the tree the same
#   (3) edited  a definition's body, link interfaces, a macro, a definition inserted before others, lines inserted before others
#               (in arbace/walk.ae and the line-shift fixture's two files): the units emitted are exactly those
#               test/c2j/units/oracle.ae reads from the text (of the lines alone none, but the fixture's units whose code holds a
#               line of another file, from which they moved apart: fnf, a macro's fn, and the three top-level forms that are no
#               lists, "line 1", the driver's; and the five definitions given a line of 0 or less, whose lines are absolute); a fn held in a constant
#               collection, of a namespace not compiled and of an evaluation; the user of an interface defined a second time (its
#               class constant is then of neither); the tree the edited sources' storeless one
#   (4) mutants of the key, both edges cut (sed over a copy of units.ae): a unit's text its definition's own (the macros' edge) and
#               the calls' interfaces left out: the units (3) emits for those edits are kept, their namespaces' files
#               and no other's not the storeless ones. Beside them the two faults the review of 2026-12-22 found: a held fn's tree
#               out of the text, an entry naming a class two have the name of kept. ARBACE_C2J_UNITS_CHECK, which compares what
#               the entries restore, refuses every one of these units and no other
#   (5) the store's bound (bin/lib/c2j-units.bash): the least recently used out first; its number test/gate/caches.edn's
# Not a gate step (by hand: test/c2j/units-test.bash); KEEP=1 keeps its directory.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$root/bin/lib/host.bash"
. "$root/bin/lib/c2j-units.bash"
exe=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
fx=$root/test/c2j/units
W=$(mktemp -d "$TMPDIR/units-test.XXXXXX") || exit 1
echo "units-test: $W"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
nss="arbace.walk arbace.zip arbace.units-fx-body arbace.units-fx-iface arbace.units-fx-macro arbace.units-fx-shift
     arbace.units-fx-held arbace.units-fx-twice
     arbace.line-shift-fixture-m arbace.line-shift-fixture-big arbace.line-shift-fixture"
srcs=$(for n in $nss; do n=${n//./\/}; printf '"%s.ae" ' "${n//-/_}"; done)

run() { # NAME PATH [env...]: c2j over nss's sources, found on PATH first, into $W/NAME/aot; what became of each unit in $W/NAME/units
  local n=$1 p=$2; shift 2
  mkdir -p "$W/$n"
  printf '(doseq [n (quote [%s])] (require n))\n(require (quote arbace.c2j.main))\n(let [r (arbace.c2j.main/run "%s" [%s])]
  (println "units-test:" (count (:compiled r)) "compiled," (pr-str (:failed r))) (shutdown-agents) (System/exit (if (seq (:failed r)) 1 0)))\n' \
    "$nss" "$W/$n/aot" "$srcs" > "$W/$n/run.ae"
  (cd "$root" && env GOGC=200 ARBACE_COMPILE=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 ARBACE_PATH="$p:$root" ARBACE_AOT_ROOT="$root" \
     ARBACE_PREPARE="$W/$n/image" ARBACE_C2J_UNITS= ARBACE_C2J_UNITS_REPORT="$W/$n/units" "$@" "$exe" "$W/$n/run.ae") > "$W/$n/log" 2>&1
}
must() { "$@" || { bad "$2: the run failed ($W/$2/log)"; tail -5 "$W/$2/log" | cut -c1-300; exit 1; }; }
same() { diff -r "$W/$1/aot" "$W/$2/aot" > "$W/$2.diff"; } # the trees byte for byte
of() { awk -F'\t' -v w="$2" '$4 == w {print $3}' "$W/$1/units" | sort; } # the names of the units of NAME that were kept, emitted ...
count() { of "$1" "$2" | wc -l; }

# the sources and their edits
base=$W/base-src/arbace; edit=$W/edit-src/arbace; mkdir -p "$base" "$edit"
cp "$fx"/arbace/*.ae "$root"/test/c2j/line-shift/arbace/*.ae "$base/"
cp "$base"/*.ae "$edit/"
sed -i 's/^(defn edited .*/(defn edited [xs] (let [t (str (count xs) "new")] (map (fn [y] (reduce (fn [a b] [a b :new t]) y xs)) xs)))/' "$edit/units_fx_body.ae"
sed -i 's/^(defn primitive .*/(defn primitive [x] (* 3 (long x)))/; s/^(defn speculated .*/(defn speculated [n acc] (if (nil? n) acc (list n acc)))/
        s/\[x :old\]/[x :new (str x)]/' "$edit/units_fx_iface.ae"
sed -i 's/`(inc ~x)/`(+ ~x 2 (count (str ~x)))/' "$edit/units_fx_macro.ae"
sed -i 's/\[x "one"\]/[x x "two"]/' "$edit/units_fx_lib.ae" "$edit/units_fx_held.ae" # (the first is loaded, not compiled)
grep '^(definterface' "$base/units_fx_twice.ae" >> "$edit/units_fx_twice.ae"
awk '{print} /^;; units-test: lines inserted here$/ {print "\n(defn inserted [m]\n  (mapv (fn [e] (str e :inserted \"i\" (fn [] m))) m))"}' "$base/units_fx_shift.ae" > "$edit/units_fx_shift.ae"
awk '/^\(defn prewalk$/ && !d {print "\n\n"; d=1} {print}' "$root/arbace/walk.ae" > "$edit/walk.ae"
awk '{print} /^;; line-shift-test: lines inserted here$/ {print "\n\n"}' "$base/line_shift_fixture.ae" > "$edit/line_shift_fixture.ae"
awk '{print} /^;; line-shift-test: lines inserted here$/ {print "\n"}' "$base/line_shift_fixture_m.ae" > "$edit/line_shift_fixture_m.ae"
# (a definition at the head of the fixture of more than 100 units: the units after it move over the loader's parts)
awk '{print} /^\(ns / {n=1} n && /\)$/ {print "\n(defn inserted-big [] {:big (fn [] \"b\")})"; n=0}' "$base/line_shift_fixture_big.ae" > "$edit/line_shift_fixture_big.ae"
for f in units_fx_{body,iface,macro,shift,lib,held,twice} line_shift_fixture line_shift_fixture_m line_shift_fixture_big; do
  cmp -s "$base/$f.ae" "$edit/$f.ae" && { bad "$f.ae: not edited"; exit 1; }
done
cmp -s "$root/arbace/walk.ae" "$edit/walk.ae" && { bad "walk.ae: not edited"; exit 1; }
oracle() { "$exe" "$fx/oracle.ae" "$edit/$1.ae" "${@:2}" 2>> "$W/oracle.err"; }
{ oracle units_fx_body body edited
  oracle units_fx_iface interface primitive interface speculated body inner
  oracle units_fx_macro macro step
  oracle units_fx_shift body inserted
  oracle units_fx_held body held body table body table2
  oracle units_fx_twice body overloaded
  oracle line_shift_fixture_big body inserted-big
  sed -n 's|^^{:line [-0-9]* .*(defn \([a-z0-9]*\) .*|arbace.line-shift-fixture-big/\1|p' "$base/line_shift_fixture_big.ae"
  printf '%s\n' arbace.line-shift-fixture/fnf 'line 1' 'line 1' 'line 1'; } | sort > "$W/oracle"
want=25
[ "$(wc -l < "$W/oracle")" = $want ] || bad "the oracle names $(wc -l < "$W/oracle") units, $want expected: $(tr '\n' ' ' < "$W/oracle") $(head -3 "$W/oracle.err")"

must run base "$W/base-src"
# (1)
st=$W/store
run cold2 "$W/base-src" ARBACE_C2J_UNITS="$st" ARBACE_C2J_KEYED_FIELDS=1 & p=$!
run cold "$W/base-src" ARBACE_C2J_UNITS="$st"; s1=$?
wait $p; s2=$?
[ $s1 = 0 ] && [ $s2 = 0 ] || { bad "a cold run failed ($W/cold/log, $W/cold2/log)"; tail -3 "$W/cold/log" "$W/cold2/log" | cut -c1-300; exit 1; }
n=$(wc -l < "$W/cold/units")
nk=$(find "$st" -type f | wc -l); nn=$(awk -F'\t' '$4 ~ /^never/' "$W/cold/units" | wc -l)
same base cold && same base cold2 && [ "$n" -gt 200 ] && [ "$(find "$st" -type f -name '*.tmp' | wc -l)" = 0 ] && [ "$nn" = 0 ] \
  && ok "(1) $n units emitted by two runs at once into one store ($nk entries): each tree the storeless one's ($(find "$W/base/aot" -type f | wc -l) files)" \
  || bad "(1) a cold tree differs ($W/cold.diff, $W/cold2.diff), or of $n units $nn were never kept, or a file was left unfinished"
# (2)
row=$(awk -F'\t' '$3 == "arbace.units-fx-body/after"' "$W/cold/units"); key=${row##*$'\t'}
e=$st/${key:0:2}/$key
if [ -n "$key" ] && [ -f "$e" ]; then
  cp "$e" "$W/entry"; sed -i 's/(method/(methoe/' "$e"
  cmp -s "$e" "$W/entry" && bad "(2) the entry was not changed ($e)"
else bad "(2) no entry of arbace.units-fx-body/after ($e)"; exit 1; fi
must run warm "$W/base-src" ARBACE_C2J_UNITS="$st"
same base warm && [ "$(of warm emitted)" = arbace.units-fx-body/after ] && [ "$(count warm kept)" = $((n - 1)) ] && cmp -s "$e" "$W/entry" \
  && grep -q '^aot: units: a damaged entry refused' "$W/warm/log" \
  && ok "(2) a damaged entry refused by its digest, its unit alone emitted and kept again; the $((n - 1)) others kept, the tree the same" \
  || bad "(2) emitted: $(of warm emitted | tr '\n' ' ') of $n ($W/warm/log, $W/warm.diff)"
# (3)
must run edit "$W/edit-src"
must run edited "$W/edit-src" ARBACE_C2J_UNITS="$st"
same edit edited && ok "(3) the edited sources' tree, of $(count edited kept) units kept and $(count edited emitted) emitted, is the storeless one's" \
  || bad "(3) the edited tree differs from the storeless one's ($W/edited.diff)"
{ of edited emitted; awk -F'\t' '$4 ~ /^never/ {print $3}' "$W/edited/units"; } | sort > "$W/emitted"
cmp -s "$W/oracle" "$W/emitted" && [ "$(count edited kept)" = $(( $(wc -l < "$W/edited/units") - want )) ] \
  && ok "(3) emitted are exactly the oracle's $want: $(sed 's|arbace\.||' "$W/emitted" | tr '\n' ' ')" \
  || { bad "(3) the units emitted (>) are not the oracle's (<)"; diff "$W/oracle" "$W/emitted"; }
# (4)
mkdir -p "$W/mut/arbace/c2j"
cat > "$W/mutant.ae" <<'M'
(defn- own-text [st ctx u]
  (let [t (unit-text st ctx u) base (:base ctx)
        f (io/file (System/getenv "UNITS_TEST_SRC") (str (.replace (.replace (str *ns*) "." "/") "-" "_") ".ae"))]
    (if (and base (.isFile f) (re-find #"units-fx-(iface|macro)" (str *ns*)) (.contains ^String (:text t) "\n(def<"))
      (assoc t :text (str (vec (take-while #(not= "" %) (drop (dec (long base)) (str/split-lines (slurp f)))))))
      t)))

M
awk -v m="$W/mutant.ae" '/^\(defn prepare$/ { while ((getline l < m) > 0) print l } {print}' "$root/arbace/c2j/units.ae" \
  | sed 's/(try (unit-text st ctx u)/(try (own-text st ctx u)/; s/ "\\nlinks" (:links t)//
         s/(let \[before @held-fn\]/(let [at (.length sb) before @held-fn]/; s/(when (coll? v) (value! v true))/(when (coll? v) (.setLength sb at) (value! v true))/
         s/(when (every? one-class? (:consts h)) \(.*\)))$/\1)/' > "$W/mut/arbace/c2j/units.ae"
[ "$(diff "$root/arbace/c2j/units.ae" "$W/mut/arbace/c2j/units.ae" | grep -c '^<')" = 5 ] || bad "(4) the mutant was not made"
must run mutcold "$W/mut:$W/base-src" ARBACE_C2J_UNITS="$W/mutstore" UNITS_TEST_SRC="$W/base-src"
must run mutedit "$W/mut:$W/edit-src" ARBACE_C2J_UNITS="$W/mutstore" UNITS_TEST_SRC="$W/edit-src"
same base mutcold || bad "(4) the mutant's cold tree differs"
stale=$(comm -13 <(of mutedit emitted) "$W/oracle" | tr '\n' ' ')
same edit mutedit && bad "(4) the mutant's stale units were not seen: its tree is the storeless one's"
# (aot.edn, the run's report, counts the call sites: fewer in the stale units)
differ=$(sed -n 's|^diff .*/||p' "$W/mutedit.diff" | sort | tr '\n' ' ')
[ "$differ" = "aot.edn aot_arbace_units_fx_held.ae aot_arbace_units_fx_iface.ae aot_arbace_units_fx_iface__init.ae aot_arbace_units_fx_lib.ae aot_arbace_units_fx_macro.ae aot_arbace_units_fx_macro__init.ae aot_arbace_units_fx_twice.ae " ] \
  && ok "(4) both edges cut, the review's two faults put back: kept stale $stale; the files of units-fx-iface, -macro, -held (with its -lib) and -twice, and no other's (but the report's count of call sites), differ from the storeless ones" \
  || bad "(4) the mutant's tree differs in: $differ; kept stale: $stale"
run mutcheck "$W/mut:$W/edit-src" ARBACE_C2J_UNITS="$W/mutstore" UNITS_TEST_SRC="$W/edit-src" ARBACE_C2J_UNITS_CHECK=1 && bad "(4) ARBACE_C2J_UNITS_CHECK passed the stale units"
awk -F'\t' '$4 ~ /^refused/ {print $3}' "$W/mutcheck/units" | sort > "$W/refused"
[ -n "$stale" ] && [ "$(tr '\n' ' ' < "$W/refused")" = "$stale" ] && [ "$(grep -c "is not its emission's" "$W/mutcheck/log")" = "$(wc -l < "$W/refused")" ] \
  && ok "(4) ARBACE_C2J_UNITS_CHECK refuses those units and no other: $(awk -F'\t' '$4 ~ /^refused/ {print $4}' "$W/mutcheck/units" | sort | uniq -c | tr -s ' \n' ' ')" \
  || bad "(4) ARBACE_C2J_UNITS_CHECK refused: $(tr '\n' ' ' < "$W/refused"); stale: $stale ($W/mutcheck/log)"
must run check "$W/edit-src" ARBACE_C2J_UNITS="$st" ARBACE_C2J_UNITS_CHECK=1
[ "$(count check kept)" = $(($(wc -l < "$W/check/units") - 1)) ] && [ "$(awk -F'\t' '$4 ~ /^never/ {print $3}' "$W/check/units")" = arbace.units-fx-twice/overloaded ] \
  && ok "(4) and passes the key's own store: $(count check kept) units emitted too, each as its entry restores it; the one never kept is overloaded" \
  || bad "(4) ARBACE_C2J_UNITS_CHECK over the key's own store: $(count check kept) kept of $(wc -l < "$W/check/units")"
# (5)
b=$W/bound; mkdir -p "$b/aa" "$b/bb"
for i in 1 2 3 4; do head -c 102400 /dev/zero > "$b/aa/k$i"; touch -d "@$((1700000000 + i * 10000))" "$b/aa/k$i"; done
touch -d "@1700000000" "$b/bb/new-1.tmp"; : > "$b/bb/new-2.tmp"; touch -d "@1700090000" "$b/aa/k1"
ARBACE_C2J_UNITS_MAX_KIB=250 c2j_units_trim "$b" > "$W/trim"
[ "$(cd "$b" && find . -type f | sort | tr '\n' ' ')" = "./aa/k1 ./aa/k4 ./bb/new-2.tmp " ] \
  && [ "$(grep -o '"\.tmp/c2j-units".*:rule \[:size [0-9]* :lru\]' "$root/test/gate/caches.edn" | grep -o '[0-9]* :lru')" = "$(grep -o 'MAX_GIB:-[0-9]*' "$root/bin/lib/c2j-units.bash" | cut -d- -f2) :lru" ] \
  && ok "(5) the bound removes the least recently used and a stopped build's old file; its number is caches.edn's" \
  || bad "(5) left: $(cd "$b" && find . -type f | sort | tr '\n' ' ')"

[ "$fail" = 0 ] && [ -z "${KEEP:-}" ] && rm -rf "$W"
exit $fail
