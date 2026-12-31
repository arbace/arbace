#!/bin/bash
# A class of ours that j2g refused stops the build (c2j-recur-1231): j2g ends well with one, whose uses throw where they run, and until
# then so did bin/arbace-go --build-program and --build; a compiled program fell at its start by it. Both builds' own functions
# (build_program_locked and build of bin/arbace-go, program_refused of bin/lib/program.bash), over stand-ins for c2j, goi, j2g and
# Go's build, the report the stand-in of j2g writes the one thing that changes; no build, seconds.
#  1. --build-program: a class c2j wrote for the program refused, stubbed or dropped, one nested in it, one of the base's, one of the
#     runtime's: status 1, the class and the reason said, Go's build not begun, no key, so that the next build is no cached one
#  2. the same with nothing refused, and with what may be refused (a Java class of the program's own, one of the JDK's, one whose
#     name only begins as ours, a method alone): built; what was refused is said, a method of ours by its name
#  3. --build: a compiled namespace's class refused, one of the runtime's; a class of an input that is no compiled tree is not ours;
#     arbace.lang.XMLHandler, whose superclass is outside the world, is let through for that reason alone, and no other class for it
#  4. a report that is not there, or is none: refused as one that can't be told
#  5. the control: the same functions without the question build every program of 1
# gate-tests: light
# needs: exe (it reads the reports). Usage: test/gate/program-refused-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
. "$here/bin/lib/host.bash"
real=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/program-refused-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
bad=0 n=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
fn() { sed -n "/^$2() {/,/^}/p" "$here/$1"; }

# ---- the stand-ins: a checkout of scripts that note they ran, j2g's writing the report $t/report.edn
root=$t/root dir=$t/dir discard=$t/discard; export T=$t REAL=$real
mkdir -p "$root/bin/lib" "$dir" "$t/base" "$t/fixtures" "$t/prog/src/tram"
echo '{"arbace/walk" "aot_arbace_walk"}' > "$t/base/packages.edn"
echo '(ns tram.main) (defn -main [])' > "$t/prog/src/tram/main.ae"
printf '#!/bin/bash\nexit 0\n' > "$root/bin/goi"; cp "$root/bin/goi" "$root/bin/jrt"
printf '#!/bin/bash\necho x >> "$T/built"\n' > "$root/bin/build-go"
printf '#!/bin/bash\nwhile [ $# -gt 1 ]; do [ "$1" != --out ] || { mkdir -p "$2"; [ ! -f "$T/report.edn" ] || cp "$T/report.edn" "$2/"; }; shift; done\n' > "$root/bin/j2g"
# (the base's executable: the program's compiling a stand-in, what reads a report the real one)
printf '#!/bin/bash\n[ "$1" != -e ] || exec "$REAL" "$@"\nmkdir -p "$T/dir/programs/tram/aot"; echo "{\\"tram/main\\" \\"aot_tram_main\\"}" > "$T/dir/programs/tram/aot/packages.edn"; echo "aot: 1 sources compiled"\n' > "$t/exe"
chmod +x "$root"/bin/* "$t/exe"
eval "$(fn bin/lib/program.bash program_refused)"; eval "$(fn bin/lib/program.bash program_j2g)"
eval "$(fn bin/arbace-go refused_stops)"; eval "$(fn bin/arbace-go program_write_key)"
eval "$(fn bin/arbace-go build_program_locked)"; eval "$(fn bin/arbace-go build)"
for f in program_refused program_j2g refused_stops program_write_key build_program_locked build; do type "$f" > "$t/type" 2>&1 || { no "no function $f"; exit 1; }; done
since() { echo 0 s; }; link_flags() { ldflags=(x); }; program_key() { echo k; }; arbace_switched() { echo k; }
program_base() { base_exe=$t/exe base_aot=$t/base; }
program_build_go() { echo x >> "$t/built"; }
program_done() { :; }
host_arch() { echo arm64; }; build_order() { echo arm64; }; build_go_print_cache_trim() { :; }
host_compiles() { return 0; }; host_compile() { mkdir -p "$2"; cp "$t/base/packages.edn" "$2/"; }; aot_key_write() { :; }
seed_go_list() { :; }; : > "$root/bin/lib/seed-go.bash"; image() { :; }
program_dwarf_flags=()

# report FAILED STUBBED DROPPED METHODS: j2g's report
report() { echo "{:classes 3 :analysis-failures [$1] :refused-methods [${4:-}] :refused {:stubbed [${2:-}] :dropped [${3:-}]} :errors []}" > "$t/report.edn"; }
program() { # the build of the program tram: its status in st, what it said in $t/said
  rm -f "$t/built" "$dir/programs/tram/key"
  ( src=$t/prog main=tram.main cls= name=tram roots= javap= splitp= splitpb= prunep= mutant= parch=arm64 w=$dir/programs/tram t0=0 t1= a= nss= jnss= usrc= props=()
    mkdir -p "$w"; build_program_locked ) > "$t/said" 2>&1; st=$?
}
shipped() { # the shipped build
  rm -f "$t/built" "$dir/programs/tram/key"
  ( variant= j2g_args=(--input "$t/fixtures") exe=arbace J2G_GO_EXE=$real ARBACE_BUILD_CHUNKS=1; build ) > "$t/said" 2>&1; st=$?
}
stopped() { # WHAT TEXT: the build before ended with status 1, said TEXT, and did not begin Go's
  if [ "$st" = 1 ] && [ ! -e "$t/built" ] && grep -qF -- "$2" "$t/said" && [ ! -e "$dir/programs/tram/key" ]; then ok "$1: $2"
  else no "$1: status $st, $([ -e "$t/built" ] && echo built): $(tail -3 "$t/said")"; fi
}
went() { # WHAT [TEXT]
  if [ "$st" = 0 ] && [ -e "$t/built" ] && grep -qF -- "${2:-}" "$t/said"; then ok "$1${2:+: $2}"; else no "$1: status $st: $(tail -3 "$t/said")"; fi
}
why='"analysis: recur/continue outside a loop"'
faults=('["tram/main$stop" '"$why"']||' '|["tram/main$stop$fn__7" '"$why"' ["tram/main$stop invoke x"]]|' '||["tram/main" '"$why"']' '["arbace/walk$walk" '"$why"']||' '["arbace/lang/Tram" '"$why"']||')
names=('tram.main$stop' 'tram.main$stop$fn__7' 'tram.main' 'arbace.walk$walk' 'arbace.lang.Tram')
allowed='["tram/Panel" "analysis: Unable to resolve class: java.awt.Panel"] ["java/awt/Tram" "a variant for a class not in the inputs"] ["tram/mainline$x" "analysis: x"]'

# ---- 1
report ''; program; went "2. nothing refused: built"
for i in "${!faults[@]}"; do
  IFS='|' read -r a b c <<< "${faults[$i]}"
  report "$a" "$b" "$c"; program; stopped "1. --build-program" "class ${names[$i]}: analysis: recur/continue outside a loop"
done
# ---- 2
report "$allowed" '' '' '["tram/main$go" "invoke" "()V" "analysis: Unable to resolve class: java.awt.Robot"]'
program; went "2. what may be refused: built, and said" "j2g refused 3 classes not of ours and 1 methods alone"
went "2. a method of ours by its name" 'a method of ours refused alone: tram.main$go.invoke()V: analysis: Unable to resolve class: java.awt.Robot'
# ---- 3
report "$allowed"; shipped; went "3. --build: nothing of ours refused" "j2g refused 3 classes"
report "${faults[3]%%|*}"; shipped; stopped "3. --build" 'class arbace.walk$walk: analysis: recur/continue outside a loop'
report "${faults[4]%%|*}"; shipped; stopped "3. --build" 'class arbace.lang.Tram: '
xml='["arbace/lang/XMLHandler" "superclass org/xml/sax/helpers/DefaultHandler unavailable"]'
report '' '' "$xml"; shipped; went "3. --build: the one class of ours outside the world" "left out as known: class arbace.lang.XMLHandler: superclass org/xml/sax/helpers/DefaultHandler unavailable"
report '' '' "$xml"; program; went "3. the same in --build-program" "left out as known: class arbace.lang.XMLHandler"
report '["arbace/lang/XMLHandler" '"$why"']'; shipped; stopped "3. that class for another reason" 'class arbace.lang.XMLHandler: analysis: recur/continue'
report '' '' '["arbace/lang/Tram" "superclass org/xml/sax/helpers/DefaultHandler unavailable"]'; shipped; stopped "3. another class for that reason" 'class arbace.lang.Tram: superclass'
# ---- 4
rm -f "$t/report.edn"; rm -rf "$dir/programs/tram"; program; stopped "4. no report" "whether j2g refused a class of ours can't be told"
echo '[]' > "$t/report.edn"; program; stopped "4. a report that is none" "can't be told"
echo '{:analysis-failures [' > "$t/report.edn"; program; stopped "4. a report cut short" "can't be told"
# ---- 5
refused_stops() { :; }   # (as before c2j-recur-1231)
k=0
for i in "${!faults[@]}"; do IFS='|' read -r a b c <<< "${faults[$i]}"; report "$a" "$b" "$c"; program; [ "$st" = 0 ] && [ -e "$t/built" ] && k=$((k + 1)); rm -f "$dir/programs/tram/key"; done
[ "$k" = "${#faults[@]}" ] && ok "5. the control: without the question all $k programs of 1 are built" || no "5. the control: $k of ${#faults[@]} built"

echo "program-refused-test: $((n - bad)) of $n"
[ $bad = 0 ]
