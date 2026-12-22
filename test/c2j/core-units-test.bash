#!/bin/bash
# needs: exe
# c2j's units from the core (doc/core/SPEC.md §33.9; ARBACE_C2J_CORE) and the units' store (doc/go/BUILD.md): c2j over the fixtures of
# test/c2j/units/ and test/c2j/core/ and arbace.walk alone, all of them compiled from the core but one unit it refuses. On
# ARBACE_HOST_EXE (stage 0), about two minutes, one process at a time.
#   (1) the store   cold and warm, the tree the storeless one's; cold, the nodes holding the fields the key lists alone
#                   (ARBACE_C2J_KEYED_FIELDS: a field the lowering reads and the key does not list shows); warm, every unit kept but
#                   the one refused, which never is
#   (2) whose       the same store without the switch: nothing kept, c2j's own tree
#   (3) the key     the emitter changed: nothing kept, the tree the changed emitter's; with the emitter's sources left out of the key
#                   (the mutant) every unit kept stale, and ARBACE_C2J_UNITS_CHECK refuses the run
#   (4) known       the refused unit in no list: the run fails and names it
#   (5) two classes an interface defined a second time: its user, whose class constant is then of neither, is taken from no entry;
#                   the tree the edited sources' storeless one, and ARBACE_C2J_UNITS_CHECK passes the store
#   (6) the code    the emitter edited once it is loaded: the store is not used and says so, nothing is written, the tree the
#       that runs   storeless one (the review of DH3b, H1, for the emitter's sources)
# Not a gate step (by hand: test/c2j/core-units-test.bash); KEEP=1 keeps its directory.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$root/bin/lib/host.bash"
. "$root/bin/lib/code-stamp.bash"
exe=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
W=$(mktemp -d "$TMPDIR/core-units-test.XXXXXX") || exit 1
echo "core-units-test: $W"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
nss="arbace.walk arbace.units-fx-body arbace.units-fx-iface arbace.units-fx-macro arbace.units-fx-shift arbace.units-fx-twice arbace.core-fx"
srcs=$(for n in $nss; do n=${n//./\/}; printf '%s.ae ' "${n//-/_}"; done)
core=ARBACE_C2J_CORE=${srcs// /,}
src=$W/src; mkdir -p "$src/arbace"
cp "$root"/test/c2j/units/arbace/*.ae "$root"/test/c2j/core/arbace/*.ae "$src/arbace/"
echo '{:refused {["arbace/core_fx.ae" "arbace.core-fx/no-odd"] "lower fi-adapt"}}' > "$W/known.edn"

run() { # NAME PATH [env...]: c2j over nss, found on PATH first, into $W/NAME/aot; what became of each unit in $W/NAME/units
  local n=$1 p=$2 stamp; shift 2
  mkdir -p "$W/$n"
  stamp=$(TMPDIR=$W/$n arbace_code_stamp "$p:$root" "$root/go/arbace/jrt") || return 1
  printf '(doseq [n (quote [%s])] (require n))\n(require (quote arbace.c2j.main))
(when-let [f (System/getenv "UNITS_TEST_EDIT")] (require (quote arbace.kernel.cljemit)) (spit f (str (slurp f) "\\n;; edited\\n")))\n(let [r (arbace.c2j.main/run "%s" (quote [%s]))]
  (println "core-units-test:" (count (:compiled r)) "compiled," (pr-str (:failed r))) (shutdown-agents) (System/exit (if (seq (:failed r)) 1 0)))\n' \
    "$nss" "$W/$n/aot" "$(printf '"%s" ' $srcs)" > "$W/$n/run.ae"
  (cd "$root" && env GOGC=200 ARBACE_COMPILE=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 ARBACE_PATH="$p:$root" ARBACE_AOT_ROOT="$root" \
     ARBACE_PREPARE="$W/$n/image" ARBACE_C2J_CORE_KNOWN="$W/known.edn" ARBACE_CODE_STAMP="$stamp" ARBACE_C2J_UNITS= ARBACE_C2J_UNITS_REPORT="$W/$n/units" "$@" "$exe" "$W/$n/run.ae") > "$W/$n/log" 2>&1
}
must() { "$@" || { bad "$2: the run failed ($W/$2/log)"; tail -5 "$W/$2/log" | cut -c1-300; exit 1; }; }
same() { diff -r "$W/$1/aot" "$W/$2/aot" > "$W/$1-$2.diff"; } # the trees byte for byte
count() { awk -F'\t' -v w="$2" '$4 ~ "^" w {n++} END {print n + 0}' "$W/$1/units"; } # the units of NAME kept, emitted, never kept

st=$W/store
# (1)
must run plain "$src" "$core"
must run cold "$src" "$core" ARBACE_C2J_UNITS="$st" ARBACE_C2J_KEYED_FIELDS=1
must run warm "$src" "$core" ARBACE_C2J_UNITS="$st"
n=$(wc -l < "$W/cold/units")
same plain cold && same plain warm && [ "$n" -gt 60 ] && [ "$(count cold emitted)" = $((n - 1)) ] && [ "$(count warm kept)" = $((n - 1)) ] \
  && [ "$(awk -F'\t' '$4 ~ /^never/ {print $3}' "$W/warm/units")" = arbace.core-fx/no-odd ] \
  && ok "(1) $((n - 1)) units of the core's kept, the refused one never; cold and warm the storeless tree" \
  || bad "(1) of $n units $(count cold emitted) written, $(count warm kept) kept, never kept: $(awk -F'\t' '$4 ~ /^never/ {print $3, $4}' "$W/warm/units" | sort | uniq -c | head -5) ($W/plain-cold.diff, $W/plain-warm.diff)"
# (2)
must run c2j "$src"
must run off "$src" ARBACE_C2J_UNITS="$st"
same c2j off && ! same plain off && [ "$(count off kept)" = 0 ] \
  && ok "(2) without the switch none of them is taken: c2j's own tree" || bad "(2) $(count off kept) kept ($W/c2j-off.diff)"
# (3)
mkdir -p "$W/changed/arbace/kernel" "$W/mutant/arbace/c2j"
sed 's/^(defn- vsym \[v\] (symbol (str "v" /(defn- vsym [v] (symbol (str "w" /' "$root/arbace/kernel/cljemit.ae" > "$W/changed/arbace/kernel/cljemit.ae"
sed 's/(out " core ") (out (:core-key st))/(out " core ")/' "$root/arbace/c2j/units.ae" > "$W/mutant/arbace/c2j/units.ae"
cmp -s "$root/arbace/kernel/cljemit.ae" "$W/changed/arbace/kernel/cljemit.ae" && bad "(3) the emitter was not changed"
cmp -s "$root/arbace/c2j/units.ae" "$W/mutant/arbace/c2j/units.ae" && bad "(3) the mutant was not made"
must run changed "$W/changed:$src" "$core"
must run keyed "$W/changed:$src" "$core" ARBACE_C2J_UNITS="$st"
same changed keyed && ! same plain keyed && [ "$(count keyed kept)" = 0 ] \
  && ok "(3) the emitter changed: no unit kept, the tree the changed emitter's" || bad "(3) the emitter changed: $(count keyed kept) kept ($W/changed-keyed.diff)"
must run mcold "$W/mutant:$src" "$core" ARBACE_C2J_UNITS="$W/mstore"
must run mwarm "$W/mutant:$W/changed:$src" "$core" ARBACE_C2J_UNITS="$W/mstore"
! same changed mwarm && [ "$(count mwarm kept)" = $((n - 1)) ] \
  && ok "(3) the emitter's sources left out of the key: $(count mwarm kept) units kept stale" || bad "(3) the mutant's stale units were not seen ($(count mwarm kept) kept)"
run mcheck "$W/mutant:$W/changed:$src" "$core" ARBACE_C2J_UNITS="$W/mstore" ARBACE_C2J_UNITS_CHECK=1 && bad "(3) ARBACE_C2J_UNITS_CHECK passed the stale units"
grep -q "is not its emission's" "$W/mcheck/log" && ok "(3) ARBACE_C2J_UNITS_CHECK refuses them" || bad "(3) ARBACE_C2J_UNITS_CHECK said nothing ($W/mcheck/log)"
# (4)
run unknown "$src" "$core" ARBACE_C2J_CORE_KNOWN=/dev/null && bad "(4) a unit left to c2j and in no list passed"
grep -q 'the core refuses 1 units not known.*arbace/core_fx.ae arbace.core-fx/no-odd' "$W/unknown/log" \
  && ok "(4) a unit left to c2j and in no list fails the run: $(grep -o "c2j's: arbace/core_fx.ae.*" "$W/unknown/log" | head -1 | cut -c8-120)" || bad "(4) not named ($W/unknown/log)"

# (5)
mkdir -p "$W/twice/arbace"; { cat "$src/arbace/units_fx_twice.ae"; grep '^(definterface' "$src/arbace/units_fx_twice.ae"; } > "$W/twice/arbace/units_fx_twice.ae"
must run tplain "$W/twice:$src" "$core"
must run twarm "$W/twice:$src" "$core" ARBACE_C2J_UNITS="$st"
must run tcheck "$W/twice:$src" "$core" ARBACE_C2J_UNITS="$st" ARBACE_C2J_UNITS_CHECK=1
same tplain twarm && [ "$(count twarm kept)" -gt 60 ] && ! awk -F'\t' '$4 == "kept" {print $3}' "$W/twarm/units" | grep -qx arbace.units-fx-twice/overloaded \
  && ok "(5) an interface defined twice: its user not kept, $(count twarm kept) others are, the storeless tree" \
  || bad "(5) $(count twarm kept) kept, of units-fx-twice: $(awk -F'\t' '$1 ~ /twice/ {print $3, $4}' "$W/twarm/units" | tr '\n' ';') ($W/tplain-twarm.diff)"

# (6)
mkdir -p "$W/late/arbace/kernel"; cp "$root/arbace/kernel/cljemit.ae" "$W/late/arbace/kernel/"
must run late "$W/late:$src" "$core" ARBACE_C2J_UNITS="$W/latestore" UNITS_TEST_EDIT="$W/late/arbace/kernel/cljemit.ae"
same plain late && [ ! -e "$W/latestore" ] && grep -q "the store is not used: the core's emitter: arbace/kernel/cljemit.ae changed since it started" "$W/late/log" \
  && ok "(6) the emitter edited once loaded: the store is not used, nothing written, the storeless tree" || bad "(6) $(grep 'aot: units:' "$W/late/log" | head -2 | cut -c1-200)"

[ "$fail" = 0 ] && [ -z "${KEEP:-}" ] && rm -rf "$W"
exit $fail
