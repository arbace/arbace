#!/bin/bash
# GT9's tooling (doc/GATE-SURVEY.md, "As built: GT9 (write-ahead)"): the hosts' identities from test/gate/steps.edn's
# :host-ids (bin/gate's gate_host_id; :gcc's recipe gives gate_gcc_id's identity, so moving :gcc into the table rekeys nothing),
# a fabricated host's identity following its executable, version, files and environment, none without a :require command,
# hosts.edn gaining only the table's hosts a step names (bin/gate's gate_host_ids); the gated crops' pins as bin/gate --pins's
# awk reads them and as test/gate/crops.ae does; GTS216 (a)'s concurrent chains; the GT9 rules (gate.crops check) on a made-up
# table and on steps.edn itself; a crop's fragment spliced into steps.edn (gate.crops splice); the fragments' steps and groups equal to the table's (gate-copies-1224). Seconds, no build, no gate run.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
exe=${ARBACE_HOST_EXE:-$src/target/seed/amd64/arbace}
[ -x "$exe" ] || { echo "crops-test: no executable $exe" >&2; exit 2; }
export ARBACE_HOST_EXE=$exe
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
w=$(mktemp -d "$TMPDIR/crops-test.XXXXXX")
trap 'rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }
root=$src
. "$src/bin/lib/tools.bash"
. "$src/bin/lib/core/ask.bash" # out_lacks
crops() { ARBACE_PATH=$src/test "$exe" -m gate.crops "$@"; }
# bin/gate's GT9 functions (between its markers) and the runner's gate_gcc_id
eval "$(sed -n '/^# --- gt9-hosts begin/,/^# --- gt9-hosts end/p' "$src/bin/gate")"
eval "$(sed -n '/^gate_crop_pins_list() {/,/^}/p' "$src/bin/gate")"
eval "$(sed -n '/^gate_gcc_id() {/,/^}/p' "$src/bin/lib/gate-run.bash")"
type gate_host_id > "$w/type" 2>&1 && type gate_host_ids >> "$w/type" 2>&1 && type gate_crop_pins_list >> "$w/type" 2>&1 \
  && ok "bin/gate's GT9 functions extracted" || { bad "bin/gate's GT9 functions: $(cat "$w/type")"; exit 1; }

# ---- :gcc's recipe is gate_gcc_id
echo '{}' > "$w/none.edn"
cat > "$w/gcc-table.edn" <<'F'
{:steps [{:name x :phase :essential :cmd "true" :hosts [:gcc]}]}
F
crops host-recipes "$src/test/gate/steps.edn" "$w/none.edn" > "$w/all.tsv" 2>&1 || bad "host-recipes on steps.edn: $(cat "$w/all.tsv")"
# (steps.edn's own steps name :gcc: its recipe is printed when hosts.edn lacks it)
awk -F'\t' '$1 == "gcc" { sub(/^[^\t]*\t/, ""); print }' "$w/all.tsv" > "$w/gcc.tsv"
[ -s "$w/gcc.tsv" ] && ok ":gcc's recipe printed (a step names it, hosts.edn lacks it)" || bad "no :gcc recipe: $(cat "$w/all.tsv")"
# on a fabricated gcc, its cc1 and two of test/c/host/headers.sha256's headers (the rest missing): the host's gcc, until 2026-12-14, was a
# run the step gate-tests does not declare (its audit's host :gcc), and none on a host without one
mkdir -p "$w/gcc/bin" "$w/gcc/root"
cat > "$w/gcc/bin/gcc" <<'F'
#!/bin/sh
case $1 in --version) echo "gcc (fabricated) 15.2.0"; echo "second line" ;; -print-prog-name=cc1) echo "$FAKE_CC1" ;; esac
F
chmod +x "$w/gcc/bin/gcc"; echo cc1 > "$w/gcc/cc1"; export FAKE_CC1=$w/gcc/cc1
headers=$(awk '{print $2}' "$src/test/c/host/headers.sha256" | head -2)
for h in $headers; do mkdir -p "$w/gcc/root$(dirname "$h")"; echo "$h" > "$w/gcc/root$h"; done
# gcc_ids [NAME=VALUE...]: the two identities, the PATH's gcc the fabricated one
gcc_ids() { ( unset ARBACE_GCC ARBACE_GCC_BIN; export PATH=$w/gcc/bin:$PATH ARBACE_GCC_ROOT=$w/gcc/root "$@"; echo "$(gate_host_id "$w/gcc.tsv") $(gate_gcc_id)" ); }
same() {  # same WHAT IDS OTHER...: both identities one SHA-256, and none of the OTHERs'
  local what=$1 a=${2% *} b=${2#* } o; shift 2
  [ "$a" = "$b" ] && [ ${#a} = 64 ] || { bad ":gcc from the table, $what: $a, gate_gcc_id $b"; return; }
  for o in "$@"; do [ "${o% *}" != "$a" ] || { bad ":gcc, $what: the identity $a unchanged"; return; }; done
  ok ":gcc from the table is gate_gcc_id's identity: $what ($(echo "$a" | cut -c1-12))"
}
g1=$(gcc_ids); same "a gcc on the PATH" "$g1"
cp -r "$w/gcc/bin" "$w/gcc/pin"; mv "$w/gcc/pin/gcc" "$w/gcc/pin/wrapped"
g2=$(gcc_ids ARBACE_GCC="$w/gcc/pin/wrapped" ARBACE_GCC_BIN="$w/gcc/pin/wrapped"); [ "$g2" = "$g1" ] && ok ":gcc by ARBACE_GCC and ARBACE_GCC_BIN (the pin's), the same bytes: the same identity" || bad ":gcc by ARBACE_GCC: $g2, not $g1"
echo '# changed' >> "$w/gcc/bin/gcc"; g3=$(gcc_ids); same "its driver changed" "$g3" "$g1"
echo changed >> "$w/gcc/cc1"; g4=$(gcc_ids); same "its cc1 changed" "$g4" "$g1" "$g3"
g5=$(gcc_ids FAKE_CC1=cc1); same "no cc1" "$g5" "$g1" "$g3" "$g4"
for h in $headers; do echo changed >> "$w/gcc/root$h"; done; g6=$(gcc_ids); same "its headers changed" "$g6" "$g1" "$g3" "$g4" "$g5"
g7=$(gcc_ids ARBACE_GCC=no-such-gcc-gt9 ARBACE_GCC_BIN=no-such-gcc-gt9); [ "$g7" = "none none" ] && ok "no gcc: none from both" || bad "no gcc: $g7"

# ---- a fabricated host
mkdir -p "$w/bin" "$w/lib" "$w/root/test"
cat > "$w/bin/fakec" <<'F'
#!/bin/sh
case $1 in --version) echo "fakec 1.0"; echo "second line" ;; -print-prog-name=cc9) echo "$FAKE_PROG" ;; -where) echo "$FAKE_DIR" ;; -v) echo "to stderr" >&2 ;; esac
F
chmod +x "$w/bin/fakec"
echo lib1 > "$w/lib/a.lib"; echo prog > "$w/lib/cc9"
printf '%s  %s\n' x "$w/lib/a.lib" x "$w/lib/gone.h" > "$w/root/test/list.sha256"
export FAKE_PROG=$w/lib/cc9 FAKE_DIR=$w/lib
printf 'require\tfakec\nversion\tfakec\t--version\nversion-any\tfakec\t-v\nlines\tfakec\t--version\nexe\tfakec\nprog\tno cc9\tfakec\t-print-prog-name=cc9\ndir\tfakec\t-where\nfile\t{dir}/a.*\t{dir}/none.lib\ndigest-list\ttest/list.sha256\n' > "$w/fake.tsv"
id() { ( PATH=$w/bin:$PATH; root=$w/root; gate_host_id "$w/fake.tsv" ); }
i1=$(id); i2=$(id)
[ "$i1" = "$i2" ] && [ ${#i1} = 64 ] && ok "a fabricated host's identity, stable ($(echo "$i1" | cut -c1-12))" || bad "fabricated host: $i1 / $i2"
# what the identity is the hash of (the items' lines in order)
want=$( { echo "fakec 1.0"; echo "to stderr"; printf 'fakec 1.0\nsecond line\n'; sha256sum < "$w/bin/fakec" | cut -c1-64
          sha256sum < "$w/lib/cc9" | cut -c1-64; sha256sum < "$w/lib/a.lib" | cut -c1-64; echo "missing $w/lib/none.lib"
          sha256sum "$w/lib/a.lib"; echo "missing $w/lib/gone.h"; } | sha256sum | cut -c1-64)
[ "$i1" = "$want" ] && ok "the identity is the SHA-256 of the items' lines (version, version-any, lines, exe, prog, dir, file, digest-list)" || bad "identity $i1, the items' lines give $want"
echo lib2 > "$w/lib/a.lib"; i3=$(id)
[ "$i3" != "$i1" ] && ok "a :file's change changes it" || bad "a :file's change kept $i3"
FAKE_PROG=$w/lib/nothing; i4=$(id); FAKE_PROG=$w/lib/cc9
[ "$i4" != "$i3" ] && ok ":prog with no file gives its MISSING text (a new identity)" || bad ":prog missing kept the identity"
echo '#' >> "$w/bin/fakec"; i5=$(id)
[ "$i5" != "$i3" ] && ok "the executable's change changes it" || bad "exe change kept $i5"
printf 'require\tfakec\tno-such-command-gt9\nversion\tfakec\t--version\n' > "$w/fake2.tsv"
[ "$( PATH=$w/bin:$PATH; gate_host_id "$w/fake2.tsv")" = none ] && ok "a missing :require command: none" || bad "missing :require not none"
printf 'require\t${FAKE_CMD:-fakec}\nexe\t${FAKE_CMD:-fakec}\n' > "$w/fake3.tsv"
cp "$w/bin/fakec" "$w/bin/otherc"; echo '# other' >> "$w/bin/otherc"
e1=$( PATH=$w/bin:$PATH; unset FAKE_CMD; gate_host_id "$w/fake3.tsv"); e2=$( PATH=$w/bin:$PATH; FAKE_CMD=otherc gate_host_id "$w/fake3.tsv")
[ "$e1" != "$e2" ] && [ "$e1" != none ] && [ "$e2" != none ] && ok "\${NAME:-DEFAULT}: the environment's command, else the default" || bad "\${NAME:-DEFAULT}: $e1 $e2"
# JO4 (JDO7 (a)): :require-dir, a tree a resolver finds (:jdk26u's bin/jdk26u path): none when the command fails or prints no
# directory; else {dir}, its path in no identity (two paths with the same items' lines give one identity)
mkdir -p "$w/tree1" "$w/tree2"; echo same > "$w/tree1/id"; echo same > "$w/tree2/id"
printf 'require-dir\techo\t${FAKE_TREE:-%s}\nfile\t{dir}/id\n' "$w/tree1" > "$w/fake4.tsv"
t1=$(unset FAKE_TREE; gate_host_id "$w/fake4.tsv"); t2=$(FAKE_TREE=$w/tree2 gate_host_id "$w/fake4.tsv")
t3=$(FAKE_TREE=$w/no-tree gate_host_id "$w/fake4.tsv")
printf 'require-dir\tfalse\nfile\t%s/tree1/id\n' "$w" > "$w/fake5.tsv"; t4=$(gate_host_id "$w/fake5.tsv")
echo other > "$w/tree2/id"; t5=$(FAKE_TREE=$w/tree2 gate_host_id "$w/fake4.tsv")
[ "$t1" != none ] && [ "$t1" = "$t2" ] && [ "$t3" = none ] && [ "$t4" = none ] && [ "$t5" != "$t1" ] && [ "$t5" != none ] \
  && ok ":require-dir: none for a failing command or no directory; the tree's items, not its path, in the identity" \
  || bad ":require-dir: $t1 $t2 $t3 $t4 $t5"

# ---- hosts.edn gains the named hosts only
cat > "$w/t1.edn" <<'F'
{:steps [{:name s1 :phase :essential :cmd "true" :hosts [:stage0 :fake]}
         {:name s2 :phase :full :cmd "true" :parts [{:part p :hosts [:fake2]}]}]
 :host-ids {:fake [[:require "fakec"] [:version "fakec" "--version"]]
            :fake2 [[:require "fakec"] [:exe "fakec"]]
            :unused [[:require "fakec"] [:exe "fakec"]]
            :stage0 [[:require "fakec"]]}}
F
mkdir -p "$w/plan"; printf '{:gate "a"\n :stage0 "b"}\n' > "$w/plan/hosts.edn"
( PATH=$w/bin:$PATH GATE_STEPS=$w/t1.edn; export GATE_STEPS; gate_host_ids "$w/plan" ) > "$w/hi.out" 2>&1 || bad "gate_host_ids: $(cat "$w/hi.out")"
ARBACE_PATH=$src/test "$exe" -e "(let [m (read-string (slurp \"$w/plan/hosts.edn\"))] (println (sort (map name (keys m)))) (println (get m :stage0)))" > "$w/hosts.out" 2>&1
[ "$(head -1 "$w/hosts.out")" = "(fake fake2 gate stage0)" ] && ok "hosts.edn gains :fake and :fake2 (a part's), not :unused, and keeps its own :stage0" \
  || bad "hosts.edn: $(cat "$w/hosts.out" "$w/plan/hosts.edn")"
[ "$(sed -n 2p "$w/hosts.out")" = b ] && ok "a host plan_inputs writes is not recomputed from the table" || bad ":stage0 replaced: $(cat "$w/hosts.out")"
printf '{:gate "a"}\n' > "$w/plan/hosts.edn"; cp "$w/plan/hosts.edn" "$w/hosts0.edn"
( GATE_STEPS=$w/gcc-table.edn; export GATE_STEPS; printf '{:steps [{:name x :phase :essential :cmd "true" :hosts [:gate]}] :host-ids {}}\n' > "$w/t0.edn"; GATE_STEPS=$w/t0.edn gate_host_ids "$w/plan" ) > "$w/hi0.out" 2>&1
cmp -s "$w/plan/hosts.edn" "$w/hosts0.edn" && ok "no table host named: hosts.edn untouched (byte for byte)" || bad "hosts.edn changed with no host to add"

# ---- the pins: awk (bin/gate --pins, before stage 0) and gate.crops agree
# batch 4: the table's own gated crops (merge plan batches 1-2: C++, LLVM IR, OCaml, Scheme, Haskell, Rust; Python since queue 317),
# :zz-test's empty entry not (a crop with no :crop-pins line)
gate_crop_pins_list "$src/test/gate/steps.edn" > "$w/pins0.tsv"; crops pins "$src/test/gate/steps.edn" > "$w/pins0-ae.tsv"
sed 's/^ :crops {:shared/ :crops {:zz-test []\n         :shared/' "$src/test/gate/steps.edn" > "$w/pins.edn"
gate_crop_pins_list "$w/pins.edn" > "$w/pins-awk.tsv"; crops pins "$w/pins.edn" > "$w/pins-ae.tsv" 2>&1
cmp -s "$w/pins-awk.tsv" "$w/pins-ae.tsv" && [ "$(cut -f1 "$w/pins-awk.tsv" | LC_ALL=C sort | tr '\n' ' ')" = "$(cut -f1 "$w/pins0.tsv" | LC_ALL=C sort | tr '\n' ' ')" ] \
  && ok "the gated crops' pins (steps.edn's; not :zz-test's empty entry), awk and gate.crops alike" \
  || { bad "the pins differ or are wrong"; diff "$w/pins-awk.tsv" "$w/pins-ae.tsv"; cat "$w/pins-awk.tsv"; }
cmp -s "$w/pins0.tsv" "$w/pins0-ae.tsv" && [ "$(cut -f1 "$w/pins0.tsv" | LC_ALL=C sort | tr '\n' ' ')" = "asm-amd64 asm-arm64 asm-riscv64 cpp haskell js jvm llvm mlir ocaml python rust scheme wasm " ] && ok "steps.edn gates C++, Haskell, LLVM IR, OCaml, Rust and Scheme (merge plan batches 1-2), the two assembly crops (AX10), Python (queue 317), riscv64 assembly (RV9), MLIR (ML11), JavaScript (JS12, 69a3e54f9), and the class files and WebAssembly (their lines 2026-12-17): --pins checks their pins" || bad "steps.edn's crop pins: $(cat "$w/pins0.tsv")"

# ---- GTS216 (a)'s chains
cat > "$w/cc.edn" <<'F'
{:steps [{:name j :phase :full :chain java :cmd "true" :mem-gib 2}
         {:name a1 :phase :full :chain a :cmd "true" :mem-gib 2}
         {:name a2 :phase :full :chain a :cmd "true" :mem-gib 3 :needs [a1 build1]}
         {:name h :phase :full :chain hv :cmd "true" :mem-gib 10 :heavy true}
         {:name big :phase :full :chain big :cmd "true" :mem-gib 2 :parts [{:part p :mem-gib 5}]}
         {:name x :phase :full :chain xc :cmd "true" :mem-gib 1 :needs [j]}
         {:name y :phase :full :chain yc :cmd "true" :mem-gib 1}
         {:name z :phase :full :chain java2 :cmd "true" :mem-gib 1 :needs [y]}
         {:name nm :phase :full :chain nomem :cmd "true"}
         {:name b1 :phase :full :chain b :cmd "true" :mem-gib 4}
         {:name c1 :phase :full :chain c :cmd "true" :mem-gib 3}]
 :crops {:java [j z] :ocaml [a1 a2 h big x y nm b1 c1]}
 :budgets {:crops 10 :new-crops [:ocaml]}
 :night-concurrent {:max-step-gib 4 :max-gib 7}}
F
crops concurrent "$w/cc.edn" > "$w/cc.out" 2>&1
[ "$(tr '\n' ' ' < "$w/cc.out")" = "a b " ] && ok "concurrent chains: a (its needs in the chain or outside :full) and b; not the four's, :heavy, a part above 4 GiB, a need on another chain, one another chain needs, no :mem-gib, nor c past :max-gib" \
  || bad "concurrent chains: $(cat "$w/cc.out")"
crops concurrent "$src/test/gate/steps.edn" > "$w/cc0.out" 2>&1
# not haskell-bounds-2000 (queue 859's review, F4): a :full step whose one need is essential would be a chain of its own (GTS216 (a)) and push rv64i-weekly out; it is in haskell-lib's chain, the serial run's (main's ruling, 2026-12-22)
[ "$(tr '\n' ' ' < "$w/cc0.out")" = "haskell-target-probe scheme-full ocaml-ppx-expect llvm-full asm-amd64-full asm-arm64-full python-read asm-riscv64-full rv64i-weekly " ] && ok "steps.edn: the gated crops' chains beside the serial run (RV9: asm-riscv64-full, and the weekly rv64i-weekly; rv64i-torture in the serial run since the tag's declarations (2026-12-21: llvm-full's llvmi-aot 4 GiB as measured, 4.7 at the last clean run, the chains then past :max-gib 7 with it); not haskell-lib since HF10-P29/P32 (3b577236f, ec06f5853): hsi-check and hsi-check-aot, the serial run's, use its outputs, so it is a chain another needs; haskell-roundtrip is out of --full), haskell-target-probe (HFS-I9 (b)), scheme-full, llvm-full: merge plan batches 1-2; ocaml-full until pregate-1130 (6b50858cb, c0afca7b7: oi-aot 20 GiB and :heavy, oi-suite-aot 6 GiB, both past :max-step-gib); ocaml-ppx-expect, the weekly ppx record's chain, since queue 548 (cebc27496); asm-amd64-full, asm-arm64-full: AX10; wasm-full: WA1-WA3 (B1, WAS23 (a), its crop in :new-crops since B1's revisit) until gate-split (2026-11-20: wai-go-aot's three slices side by side, 7 GiB, past :max-step-gib), pyi-aot: Python's (queue 317; pyi-full's pyi-runtime is 5 GiB, past :max-step-gib) until py-core (9d7d2ee6c, 2026-11-24: its pyi-runtime-textsig 3 -> 6 GiB, past :max-step-gib), python-read since gate-split (within :max-gib once wasm-full left); cpp-full's cpp-check is 8 GiB, past :max-step-gib, and since GD1 rust-full's rsi-essential too, its 6.7 GiB peak declared)" || bad "steps.edn's chains: $(cat "$w/cc0.out")"

# ---- the rules
mkdir -p "$w/r/test/ocaml"; echo '{}' > "$w/r/test/ocaml/controls.edn"; echo x > "$w/r/test/ocaml/other.edn"
cat > "$w/rules.edn" <<'F'
{:groups {:oc ["test/ocaml/" "!test/ocaml/other.edn"]}
 :steps [{:name e1 :phase :essential :cmd "true" :mem-gib 4 :inputs [:oc]}
         {:name e2 :phase :essential :cmd "true" :mem-gib 2 :heavy true :inputs [:oc]}
         {:name e3 :phase :essential :cmd "true" :mem-gib 2 :inputs [:oc] :essential-when-changed :rust}
         {:name e4 :phase :essential :cmd "true" :mem-gib 2 :inputs [:oc] :essential-when-changed :ocaml}
         {:name f1 :phase :full :cmd "true" :inputs [:oc]}
         {:name f2 :phase :full :cmd "true" :mem-gib 2 :inputs [:oc] :hosts [:nohost :gate :h1] :parts [{:part p :hosts [:partless]}]}
         {:name f3 :phase :full :cmd "true" :mem-gib 2 :inputs [:oc]}
         {:name f4 :phase :full :cmd "true" :mem-gib 2 :inputs [:oc]}
         {:name b :phase :build :kind :build :cmd "true"}
         {:name four :phase :full :cmd "true"}]
 :crops {:ocaml [e1 e2 e3 e4 f1 f2 f3 f4 b] :c [four]}
 :budgets {:crops 10 :new-crops [:ocaml :rust] :shares {:rust 0.5 :zz 1} :essential-mem-gib-by {:ocmal 4 :rust "x"} :essential-mem-gib-step {e5 9 e2 "y" e4 1.5}}
 :host-ids {:h1 [[:frob "x"]] :h2 [[:digest-list "test/none.sha256"]] :h3 [[:version]]}
 :crop-pins [[:ocaml "w" "c"] [:java "w" "c"] [:rust "a \"q\"" "c"]]
 :controls {e1 "test/ocaml/controls.edn" e2 {:waived "judges records"} e3 ["test/ocaml/controls.edn" "test/ocaml/gone.edn"] e4 ["test/ocaml/controls.edn" {:waived "a judgment"}] f2 "test/ocaml/other.edn" f3 "test/ocaml/nothing.edn" f4 {:why "x"} gone "x"}}
F
crops check "$w/r" "$w/rules.edn" > "$w/rules.out" 2>&1; st=$?
[ $st = 1 ] && ok "gate.crops check fails on a bad table" || bad "check's status $st"
for p in 'ocaml e1: an essential check of 4 GiB' 'ocaml e2: an essential check :heavy' 'ocaml f1: no :mem-gib' 'ocaml f1: no negative control' \
         'f2: :controls: test/ocaml/other.edn is not among its :inputs' 'f3: :controls: test/ocaml/nothing.edn is no file' 'f4: :controls: a map without :waived' \
         ':controls: gone is no step' ':host-ids :h1: unknown op :frob' ':host-ids :h2: :digest-list test/none.sha256 is no file' ':host-ids :h3: :version without an argument' \
         ':crop-pins :java: crop :java is not in :budgets :new-crops' ':crop-pins :rust: a tab, newline or double quote' ':budgets :shares: :zz is not in :new-crops' \
         'weights sum to 5.5, not :crops 10' ':budgets :essential-mem-gib-by: :ocmal is not in :new-crops' \
         ':budgets :essential-mem-gib-by: :rust'"'"'s "x" is not a positive number of GiB' \
         ':budgets :essential-mem-gib-step: e5 is no step' ':budgets :essential-mem-gib-step: e2'"'"'s "y" is not a positive number of GiB' \
         'ocaml e4: an essential check of 2 GiB, above :essential-mem-gib 1.5' \
         'ocaml e1: :essential-when-changed missing' 'ocaml e3: :essential-when-changed :rust is not its crop' \
         'ocaml e3: :controls: test/ocaml/gone.edn is no file'; do
  grep -qF -- "$p" "$w/rules.out" && ok "rule: $p" || { bad "rule not found: $p"; }
done
others() { sift -v ':essential-mem-gib 1.5' "$w/rules.out"; }
out_lacks 'ocaml e4:' -- others && ok "a merged step's vector of controls, each one good, and its :essential-when-changed its crop: no problem" || bad "the crops tier's merged step e4 (a vector of controls, in the tier) refused"
# queue 648 (647's Low): a host no one declares (neither the gate's own nor :host-ids) is a problem, for a step's and a part's hosts;
# a built-in host and a :host-ids host are not
grep -qF 'f2: its host :nohost is declared nowhere' "$w/rules.out" && grep -qF 'f2: its host :partless is declared nowhere' "$w/rules.out" \
  && ok "rule: a step's and a part's undeclared hosts (:nohost, :partless)" || bad "no undeclared-host problem for f2's :nohost and its part's :partless"
grep -qE 'its host :(gate|h1) is declared' "$w/rules.out" && bad "a built-in host (:gate) or a :host-ids host (:h1) taken for undeclared" \
  || ok "a built-in host and a :host-ids host are declared"
grep -q ' four:' "$w/rules.out" && bad "a step of the four judged by GT9's rules" || ok "the four crops' steps are not GT9's rules' (no control or :mem-gib asked)"
grep -q 'ocaml b: no negative' "$w/rules.out" && bad "a build asked for a control" || ok "a :build step needs no control"
[ $fail = 0 ] || sed 's/^/     /' "$w/rules.out"
crops check "$src" "$src/test/gate/steps.edn" > "$w/real.out" 2>&1 && ok "steps.edn passes GT9's rules" || { bad "steps.edn: GT9's rules"; cat "$w/real.out"; }
# queue 648: gate.crops' builtin-hosts against the table, read apart from the rule: every host steps.edn's steps and parts name is a
# built-in host or a :host-ids host (a host the gate came to write into hosts.edn without the constant fails here, not at plan time)
{ crops builtin-hosts; crops host-names "$src/test/gate/steps.edn"; } 2>&1 | LC_ALL=C sort -u > "$w/declared.txt"
grep -o ':hosts \[[^]]*\]' "$src/test/gate/steps.edn" | sed 's/^:hosts \[//; s/\]$//' | tr ' ' '\n' | sed -n 's/^://p' | LC_ALL=C sort -u > "$w/used.txt"
miss=$(LC_ALL=C comm -23 "$w/used.txt" "$w/declared.txt" | tr '\n' ' ')
[ -s "$w/used.txt" ] && [ -z "$miss" ] && ok "every host steps.edn names ($(wc -l < "$w/used.txt")) is built in or in :host-ids" || bad "steps.edn's hosts declared nowhere: ${miss:-none read}"

# ---- a fragment spliced into steps.edn
cat > "$w/frag.edn" <<'F'
;; notes, left out
;;@ groups
  :gt9-test ["test/gate/"]
;;@ steps
  {:name gt9-test-step :mem-gib 1 :phase :full :chain gt9-test :cmd "true" :hosts [:stage0] :inputs [:gt9-test]}
;;@ crops
         :zz-test [gt9-test-step]
;;@ controls
  gt9-test-step {:waived "a test"}
F
crops splice "$src/test/gate/steps.edn" "$w/frag.edn" > "$w/spliced.edn" 2> "$w/splice.err" && ok "a fragment spliced (the result reads)" || bad "splice: $(cat "$w/splice.err")"
"$exe" -e "(let [t (read-string (slurp \"$w/spliced.edn\"))] (println (:gt9-test (:groups t)) (:name (last (:steps t))) (:zz-test (:crops t)) (get (:controls t) 'gt9-test-step)))" > "$w/sp.out" 2>&1
[ "$(cat "$w/sp.out")" = '[test/gate/] gt9-test-step [gt9-test-step] {:waived a test}' ] && ok "its groups, step, crop and control in place" || bad "spliced: $(cat "$w/sp.out")"
grep -q 'notes, left out' "$w/spliced.edn" && bad "the fragment's notes spliced" || ok "the fragment's notes left out"
[ "$(grep -c ';;@ ' "$w/spliced.edn")" = 4 ] && ok "the markers kept (a second crop splices after)" || bad "markers: $(grep -c ';;@ ' "$w/spliced.edn")"
# a later fragment's steps of a crop already in :crops join its vector (no second key; :zz-test, a crop not gated in steps.edn)
printf ';;@ steps\n  {:name gt9-test-two :mem-gib 1 :phase :full :chain gt9-test :cmd "true" :hosts [:stage0] :inputs [:gt9-test]}\n;;@ crops\n         :zz-test [gt9-test-two]\n;;@ controls\n  gt9-test-two {:waived "a test"}\n' > "$w/frag3.edn"
crops splice "$w/spliced.edn" "$w/frag3.edn" > "$w/spliced3.edn" 2> "$w/splice3.err" || bad "the second splice: $(cat "$w/splice3.err")"
"$exe" -e "(let [t (read-string (slurp \"$w/spliced3.edn\"))] (println (:zz-test (:crops t)) (count (:host-ids t))))" > "$w/sp3.out" 2>&1
[ "$(cat "$w/sp3.out")" = "[gt9-test-step gt9-test-two] $(crops host-names "$src/test/gate/steps.edn" | wc -l)" ] && ok "a second fragment's crop entry joins the crop's vector (no second key; :host-ids untouched)" || bad "second splice: $(cat "$w/sp3.out")"
printf ';;@ nowhere\n x\n' > "$w/frag2.edn"
crops splice "$src/test/gate/steps.edn" "$w/frag2.edn" > "$w/sp2.out" 2>&1 && bad "a section with no marker spliced" || ok "a section with no marker refused"

# ---- the crops' steps as the table holds them (gate-copies-1224): the gate runs steps.edn, a fragment is its copy; a fragment's
# step that drifted (C++'s code generator had no essential check in the gate) or was never put in the table is said here
cat > "$w/copies.ae" <<'F'
(require '[gate.crops :as c] '[arbace.string :as str])
(let [[table dir] *command-line-args*
      t (c/read-table table)
      by (into {} (for [s (:steps t)] [(str (:name s)) s]))]
  (doseq [f (sort-by str (filter #(str/ends-with? (str %) ".edn") (.listFiles (java.io.File. ^String dir))))]
    (let [lines (str/split-lines (slurp f))
          at (fn [l] (second (re-find #"^\s*;;@ ([a-z-]+)\b" l)))
          sec (fn [want] (first (reduce (fn [[acc in] l] (if-let [n (at l)] [acc (= n want)] [(if in (conj acc l) acc) in])) [[] false] lines)))
          steps (sec "steps")]
      (doseq [[k v] (read-string (str "{" (str/join "\n" (sec "groups")) "\n}"))]
        (when (not= v (get (:groups t) k))
          (println "differs" (str "group" k) (.getName f) "rules")))
      (doseq [s (read-string (str "[" (str/join "\n" steps) "\n]"))]
        (if-let [o (by (str (:name s)))]
          (when (not= o s)
            (println "differs" (str (:name s)) (.getName f) (str/join " " (for [k (distinct (concat (keys s) (keys o))) :when (not= (k s) (k o))] (name k)))))
          (println "absent" (str (:name s)) (.getName f)))))))
F
copies() { ARBACE_PATH=$src/test "$exe" "$w/copies.ae" "$1" "$src/test/gate/crops" 2>&1; }
# NAME WHY: the fragments' steps the table does not hold (as each fragment's notes say); none was ever in it since the cut
cat > "$w/left-out" <<'F'
cpp-native-essential batch 5 of GT9's merge plan never spliced (doc/GATE-DIET-SURVEY.md, "The fragments")
cpp-native batch 5, as cpp-native-essential
llvm-roundtrip waits for bin/repr-llvm roundtrip-corpus (LL1)
ocaml-native-essential batch 3 never spliced, as cpp-native-essential
ocaml-native batch 3, as ocaml-native-essential
python-roundtrip held for the records night (python-night.edn's notes); not spliced since its files came
pyi-check-aot-goi as python-roundtrip
pyi-check as python-roundtrip
F
copies "$src/test/gate/steps.edn" > "$w/copies.out" || bad "the copies not read: $(cat "$w/copies.out")"
other=$(grep -v '^absent ' "$w/copies.out")
[ -z "$other" ] && ok "every fragment's group, and step the table holds, is the table's, by data" || bad "a fragment and the table differ: $other"
unlisted=$(comm -3 <(sed -n 's/^absent \([^ ]*\) .*/\1/p' "$w/copies.out" | sort) <(cut -d' ' -f1 "$w/left-out" | sort))
[ -z "$unlisted" ] && ok "the fragments' steps left out of the table are the listed $(wc -l < "$w/left-out")" || bad "left out and not listed, or listed and not left out: $(echo $unlisted)"
# control: one command of the table changed
sed '/{:name cpp-essential /,/:summary/ s|:cmd "export |:cmd "export CHANGED=1 |' "$src/test/gate/steps.edn" > "$w/changed.edn"
cmp -s "$w/changed.edn" "$src/test/gate/steps.edn" && bad "the control changed nothing"
grep -q '^differs cpp-essential cpp.edn cmd$' <(copies "$w/changed.edn") && ok "a command changed in the table is said" || bad "control: $(copies "$w/changed.edn" | head -5)"
# control: one rule of a group of the table changed
sed 's|"tools/ppref/" ||' "$src/test/gate/steps.edn" > "$w/changed.edn"
cmp -s "$w/changed.edn" "$src/test/gate/steps.edn" && bad "the group control changed nothing"
grep -q '^differs group:cpp cpp.edn rules$' <(copies "$w/changed.edn") && ok "a group changed in the table is said" || bad "control: $(copies "$w/changed.edn" | head -5)"

[ $fail = 0 ] && echo "crops-test: ok" || echo "crops-test: FAILED"
exit $fail
