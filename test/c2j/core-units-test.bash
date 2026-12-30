#!/bin/bash
# needs: exe
# c2j's units from the core (doc/core/SPEC.md §33.9; ARBACE_C2J_CORE) and the units' store (doc/go/BUILD.md): c2j over the fixtures of
# test/c2j/units/ and test/c2j/core/ and arbace.walk alone, all of them compiled from the core but one unit it refuses, by a rule
# (arbace.core-fx/counted, a constant no text reads back as: doc/core/SPEC.md, CR9-67). On ARBACE_HOST_EXE (stage 0), four minutes,
# ten on a loaded host, one process at a time.
#   (0) refused     the core refuses that unit and no other: without one (1), (3) and (4) show nothing, so the test ends here, saying so
#   (1) the store   cold and warm, the tree the storeless one's; cold, the nodes holding the fields the key lists alone
#                   (ARBACE_C2J_KEYED_FIELDS: a field the lowering reads and the key does not list shows); warm, every unit kept but
#                   the one refused, which never is; each of the three runs counts it and names it
#   (2) whose       the same store without the switch: nothing kept, c2j's own tree
#   (3) the key     the emitter changed: nothing kept, the tree the changed emitter's; with the emitter's sources left out of the key
#                   (the mutant) every unit kept stale, and ARBACE_C2J_UNITS_CHECK refuses the run
#   (4) known       the refused unit in no list: the run fails and names it
#   (5) two classes an interface defined a second time: its user, whose class constant is then of neither, is taken from no entry;
#                   the tree the edited sources' storeless one, and ARBACE_C2J_UNITS_CHECK passes the store
#   (6) the code    the emitter edited once it is loaded: the store is not used and says so, nothing is written, the tree the
#       that runs   storeless one (the review of DH3b, H1, for the emitter's sources)
#   (7) the          a var called before its protocol is defined (the review of clj-build-1222, F1): no protocol's call, as in c2j's tree;
#       analysis    after an edit that defines it again, or renames the protocol, the storeless tree
#   (8) the closure an emitter source the plain reader refuses (F2): the store is not used and names it
#   (9) the switch  a value that is no switch fails the run (F3), and so does a path that takes no source, by name; the list of the
#                   units known to be c2j's is in the builds' key (F4)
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
ref=arbace.core-fx/counted # the unit the core refuses, and why
echo "{:refused {[\"arbace/core_fx.ae\" \"$ref\"] \"lower constant\"}}" > "$W/known.edn"

run() { # NAME PATH [env...]: c2j over nss, found on PATH first, into $W/NAME/aot; what became of each unit in $W/NAME/units
  local n=$1 p=$2 stamp; shift 2
  mkdir -p "$W/$n"
  stamp=$(TMPDIR=$W/$n arbace_code_stamp "$p:$root" "$root/go/arbace/jrt") || return 1
  printf '(doseq [n (quote [%s])] (require n))\n(require (quote arbace.c2j.main))
(when-let [f (System/getenv "UNITS_TEST_EDIT")] (require (quote arbace.kernel.cljemit)) (spit f (str (slurp f) "\\n;; edited\\n")))\n(let [r (arbace.c2j.main/run "%s" (when-not (System/getenv "UNITS_TEST_WHOLE") (quote [%s])))]
  (println "core-units-test:" (count (:compiled r)) "compiled," (pr-str (:failed r))) (shutdown-agents) (System/exit (if (seq (:failed r)) 1 0)))\n' \
    "$nss" "$W/$n/aot" "$(printf '"%s" ' $srcs)" > "$W/$n/run.ae"
  (cd "$root" && env GOGC=200 ARBACE_COMPILE=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 ARBACE_PATH="$p:$root" ARBACE_AOT_ROOT="$root" \
     ARBACE_PREPARE="$W/$n/image" ARBACE_C2J_CORE_KNOWN="$W/known.edn" ARBACE_CODE_STAMP="$stamp" ARBACE_C2J_UNITS= ARBACE_C2J_UNITS_REPORT="$W/$n/units" "$@" "$exe" "$W/$n/run.ae") > "$W/$n/log" 2>&1
}
must() { "$@" || { bad "$2: the run failed ($W/$2/log)"; tail -5 "$W/$2/log" | cut -c1-300; exit 1; }; }
same() { diff -r "$W/$1/aot" "$W/$2/aot" > "$W/$1-$2.diff"; } # the trees byte for byte
count() { awk -F'\t' -v w="$2" '$4 ~ "^" w {n++} END {print n + 0}' "$W/$1/units"; } # the units of NAME kept, emitted, never kept
told() { # NAME: the run counts one unit as c2j's, known to be, and names it with the refusal's class
  grep -qE '^aot: the core: [0-9]+ units of [0-9]+ sources from it, 1 c2j.s: 0 not known to be$' "$W/$1/log" \
    && grep -qE "^aot: the core: c2j's: arbace/core_fx\.ae $ref \(line [0-9]+\): lower constant: " "$W/$1/log"
}

st=$W/store
# (0)
run plain "$src" "$core"; rc=$?
got=$(sed -n "s/^aot: the core: c2j's: [^ ]* \([^ ]*\) (line [0-9]*): \([^:]*\):.*/\1 \2/p" "$W/plain/log")
[ "$got" = "$ref lower constant" ] && ok "(0) the core refuses $ref and no other" \
  || { bad "(0) the run is to name $ref (lower constant) as refused, and it alone; it names: $([ -z "$got" ] && echo none || tr '\n' ';' <<< "$got"). (1), (3) and (4) need one unit that the core refuses by a rule ($W/plain/log, its end:)"
         tail -5 "$W/plain/log" | cut -c1-300; exit 1; }
[ $rc = 0 ] || { bad "plain: the run failed ($W/plain/log)"; tail -5 "$W/plain/log" | cut -c1-300; exit 1; }
# (1)
must run cold "$src" "$core" ARBACE_C2J_UNITS="$st" ARBACE_C2J_KEYED_FIELDS=1
must run warm "$src" "$core" ARBACE_C2J_UNITS="$st"
n=$(wc -l < "$W/cold/units")
same plain cold && same plain warm && [ "$n" -gt 60 ] && [ "$(count cold emitted)" = $((n - 1)) ] && [ "$(count warm kept)" = $((n - 1)) ] \
  && [ "$(awk -F'\t' '$4 ~ /^never/ {print $3}' "$W/warm/units")" = "$ref" ] \
  && ok "(1) $((n - 1)) units of the core's kept, the refused one never; cold and warm the storeless tree" \
  || bad "(1) of $n units $(count cold emitted) written, $(count warm kept) kept, never kept: $(awk -F'\t' '$4 ~ /^never/ {print $3, $4}' "$W/warm/units" | sort | uniq -c | head -5) ($W/plain-cold.diff, $W/plain-warm.diff)"
untold=; for i in plain cold warm; do told $i || untold="$untold $i"; done
[ -z "$untold" ] && ok "(1) the refused unit counted and named by each run, the warm one too" \
  || bad "(1) the refused unit not counted, or not named, by:$untold ($(grep -h '^aot: the core:' "$W/${untold##* }/log" | head -2 | tr '\n' ';' | cut -c1-300))"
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
grep -q 'the core refuses 1 units not known.*arbace/core_fx.ae '"$ref (lower constant)" "$W/unknown/log" \
  && ok "(4) a unit left to c2j and in no list fails the run: $(grep -o "c2j's: arbace/core_fx.ae.*" "$W/unknown/log" | head -1 | cut -c8-120)" || bad "(4) not named ($W/unknown/log)"

# (5)
mkdir -p "$W/twice/arbace"; { cat "$src/arbace/units_fx_twice.ae"; grep '^(definterface' "$src/arbace/units_fx_twice.ae"; } > "$W/twice/arbace/units_fx_twice.ae"
must run tplain "$W/twice:$src" "$core"
must run twarm "$W/twice:$src" "$core" ARBACE_C2J_UNITS="$st"
must run tcheck "$W/twice:$src" "$core" ARBACE_C2J_UNITS="$st" ARBACE_C2J_UNITS_CHECK=1
same tplain twarm && [ "$(count twarm kept)" -gt 60 ] && ! grep -qx arbace.units-fx-twice/overloaded <<< "$(awk -F'\t' '$4 == "kept" {print $3}' "$W/twarm/units")" \
  && ok "(5) an interface defined twice: its user not kept, $(count twarm kept) others are, the storeless tree" \
  || bad "(5) $(count twarm kept) kept, of units-fx-twice: $(awk -F'\t' '$1 ~ /twice/ {print $3, $4}' "$W/twarm/units" | tr '\n' ';') ($W/tplain-twarm.diff)"

# (6)
mkdir -p "$W/late/arbace/kernel"; cp "$root/arbace/kernel/cljemit.ae" "$W/late/arbace/kernel/"
must run late "$W/late:$src" "$core" ARBACE_C2J_UNITS="$W/latestore" UNITS_TEST_EDIT="$W/late/arbace/kernel/cljemit.ae"
same plain late && [ ! -e "$W/latestore" ] && grep -q "the store is not used: the core's emitter: arbace/kernel/cljemit.ae changed since it started" "$W/late/log" \
  && ok "(6) the emitter edited once loaded: the store is not used, nothing written, the storeless tree" || bad "(6) $(grep 'aot: units:' "$W/late/log" | head -2 | cut -c1-200)"

# (7)
fwd() { # N PROTOCOL [form]: the program N
  mkdir -p "$W/fwd$1/arbace"
  printf '%s\n' '(ns arbace.fwd "x")' '(declare area)' '(defn early [x] [:e (area x)])' "(defprotocol $2 (area [s]))" "${3:-}" '(defn late [x] [:l (area x)])' > "$W/fwd$1/arbace/fwd.ae"
}
fwd 1 Shape; fwd 2 Figure; fwd 3 Shape '(def area (partial vector :a))'
nss=arbace.fwd srcs="arbace/fwd.ae "
fcore=ARBACE_C2J_CORE=arbace/fwd.ae
looks() { cat "$W/$1"/aot/arbace/aot_arbace_fwd*.ae | grep -o 'isDyn' | wc -l; } # the calls that look at their target first
must run f1c2j "$W/fwd1" ARBACE_C2J_CORE=
must run f1 "$W/fwd1" "$fcore" ARBACE_C2J_UNITS="$W/fstore"
[ "$(looks f1)" = "$(looks f1c2j)" ] && [ "$(looks f1)" -gt 0 ] && ok "(7) a var called before its protocol is defined: as many looks at a target as in c2j's tree" \
  || bad "(7) $(looks f1) calls look at their target, c2j's $(looks f1c2j)"
for i in 2 3; do
  must run "f${i}plain" "$W/fwd$i" "$fcore"
  must run "f$i" "$W/fwd$i" "$fcore" ARBACE_C2J_UNITS="$W/fstore"
  same "f${i}plain" "f$i" && [ "$(awk -F'\t' '$4 == "kept" {print $3}' "$W/f$i/units" | grep -cx arbace.fwd/early)" = 1 ] \
    && ok "(7) $([ $i = 2 ] && echo "the protocol renamed" || echo "the var defined again after it"): the earlier call kept, the storeless tree" \
    || bad "(7) program $i: $(awk -F'\t' '{print $3, $4}' "$W/f$i/units" | tr '\n' ';') ($W/f${i}plain-f$i.diff)"
done
# (8)
mkdir -p "$W/alias/arbace/kernel"; { cat "$root/arbace/kernel/clojure.ae"; echo '(def ^:private reviewed ::ctl/x)'; } > "$W/alias/arbace/kernel/clojure.ae"
must run alias "$W/alias:$W/fwd1" "$fcore" ARBACE_C2J_UNITS="$W/astore"
same f1 alias && [ ! -e "$W/astore" ] && grep -q "the store is not used: the core's emitter: arbace/kernel/clojure.ae does not read" "$W/alias/log" \
  && ok "(8) an emitter source the plain reader refuses: the store is not used, nothing written" || bad "(8) $(grep 'aot: units:' "$W/alias/log" | head -2 | cut -c1-200)"
# (9)
for v in true 2 arbace.fwd ,; do
  run switch "$W/fwd1" ARBACE_C2J_CORE="$v" && { bad "(9) ARBACE_C2J_CORE=$v passed"; continue; }
  grep -qF "ARBACE_C2J_CORE: neither 0, 1 nor sources' paths: $v" "$W/switch/log" && ok "(9) ARBACE_C2J_CORE=$v is refused" || bad "(9) ARBACE_C2J_CORE=$v: $(tail -1 "$W/switch/log" | cut -c1-200)"
done
# (leftovers-1222 row 39: a path that takes no source fails by name; in a run over listed sources, one that names a source of
# another of the build's runs does not)
takes() { grep -qF "ARBACE_C2J_CORE: takes no source: $1" "$W/switch/log"; }
for v in arbace/nosuch.ae arbace/nosuch/; do
  run switch "$W/fwd1" ARBACE_C2J_CORE="arbace/fwd.ae,$v" && { bad "(9) a path of nothing, $v, passed: $(grep 'aot: the core:' "$W/switch/log" | head -1)"; continue; }
  takes "$v" && ok "(9) a path of nothing, $v, fails by name" || bad "(9) $v: $(tail -1 "$W/switch/log" | cut -c1-200)"
done
run switch "$W/fwd1" ARBACE_C2J_CORE=arbace/fwd.ae,arbace/kernel/c2r.ae && ok "(9) over listed sources, a source of another run passes" || bad "(9) arbace/kernel/c2r.ae beside arbace/fwd.ae failed: $(tail -1 "$W/switch/log" | cut -c1-200)"
run switch "$W/fwd1" ARBACE_C2J_CORE=arbace/kernel/c2r.ae UNITS_TEST_WHOLE=1 && bad "(9) a run over everything took no source of arbace/kernel/c2r.ae and passed" \
  || { takes arbace/kernel/c2r.ae && ok "(9) a run over everything: a path that takes none of its sources fails by name" || bad "(9) whole: $(tail -1 "$W/switch/log" | cut -c1-200)"; }
key() { (. "$root/bin/lib/version.bash"; unset ARBACE_C2J_CORE ARBACE_C2J_CORE_KNOWN; [ $# = 0 ] || export "$@"; arbace_core_key "$root" | sha256sum); }
[ "$(key)" = "$(sha256sum < /dev/null)" ] && [ "$(key ARBACE_C2J_CORE=1)" = "$(key ARBACE_C2J_CORE=1 ARBACE_C2J_CORE_KNOWN="$root/test/core/c2j-core.edn")" ] \
  && [ "$(key ARBACE_C2J_CORE=1)" != "$(key ARBACE_C2J_CORE=1 ARBACE_C2J_CORE_KNOWN="$W/known.edn")" ] && [ "$(key ARBACE_C2J_CORE=1)" != "$(key ARBACE_C2J_CORE=1 ARBACE_C2J_CORE_KNOWN="$W/none.edn")" ] \
  && ok "(9) the builds' key: empty without the switch; with it, the known units' list in it by its bytes" || bad "(9) the builds' key lacks the known units' list"

[ "$fail" = 0 ] && [ -z "${KEEP:-}" ] && rm -rf "$W"
exit $fail
