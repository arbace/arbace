# RF3's judge, bin/rust-front codegen-check FILE.rs... (silent-judges-0102 took it out of bin/rust-front, so that test/judges/rust.bash can ask it with stand-ins for rustc,
# clang, the helper and Arbace's tool): rust_codegen_check OUT FILE.rs..., no_std programs through rustc's IR and MIR, arbace.rust.back.codegen's forms judged, and our IR linked
# by clang against musl and run, its exit status held to that of rustc's own executable. 1 by any of: a program rustc doesn't read, a function that differs, an emission that
# ends by a fault, a program that isn't built, a status that isn't rustc's; each is said by a line `codegen-check: FAIL ...`. A program with an unsupported function is not run,
# and named. The last three ended 0 until silent-judges-0102. Uses $root, $helper, arbace_tool, rustc and clang.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1

rust_codegen_check() {
  local out=$1 f n oc a b i rc=0 ran=0 okrun=0 names=() files=(); shift
  [ $# -gt 0 ] || { echo "codegen-check: FAIL no program is named"; return 1; }
  mkdir -p "$out"
  for f in "$@"; do
    n=$(basename "$f" .rs); f=$(realpath "$f")
    rm -f "$out/$n".{ll,mir.txt,mir.edn,ours.ll,ours.bin,rustc.bin}
    oc=-Coverflow-checks=off; grep -q '^// rf: overflow-checks' "$f" && oc=-Coverflow-checks=on
    if (ulimit -v 4000000; cd "$out" && "$helper" rustc --mir "$n.mir.txt" --mir-data "$n.mir.edn" -- --edition 2024 --crate-type bin -A warnings \
       -C opt-level=0 -C debuginfo=0 -C no-prepopulate-passes -C panic=abort $oc -Zshare-generics=no --emit=llvm-ir -o "$n.ll" "$f" > "$n.log" 2>&1); then names+=("$n"); files+=("$f")
    else echo "codegen-check: FAIL $n: rustc failed ($out/$n.log)"; rc=1; fi
  done
  [ ${#names[@]} -gt 0 ] || return 1
  (cd "$root" && arbace_tool -m arbace.rust.back.check "$out" "${names[@]}") || { echo "codegen-check: FAIL the forms' judge (above)"; rc=1; }
  arbace_tool -m arbace.rust.back.check --emit "$out" "${names[@]}" 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing' >&2
  [ "${PIPESTATUS[0]}" = 0 ] || { echo "codegen-check: FAIL the emission ended by a fault (above)"; rc=1; }
  for i in "${!names[@]}"; do
    n=${names[i]} f=${files[i]}
    [ -f "$out/$n.ours.ll" ] || { echo "run: $n: not run (a function is unsupported)"; continue; }
    oc=-Coverflow-checks=off; grep -q '^// rf: overflow-checks' "$f" && oc=-Coverflow-checks=on
    if ! (cd "$out" && RUSTC_BOOTSTRAP=1 rustc --edition 2024 -A warnings -C opt-level=0 -C panic=abort $oc --crate-type bin "$f" -o "$n.rustc.bin" >> "$n.log" 2>&1 \
          && clang -w "$n.ours.ll" -o "$n.ours.bin" >> "$n.log" 2>&1); then echo "codegen-check: FAIL $n: the build failed ($out/$n.log)"; rc=1; continue; fi
    "$out/$n.rustc.bin"; a=$?
    "$out/$n.ours.bin"; b=$?
    ran=$((ran+1))
    if [ "$a" = "$b" ]; then okrun=$((okrun+1)); else echo "codegen-check: FAIL $n: rustc's status is $a, ours $b"; rc=1; fi
  done
  echo "codegen-run: $okrun of $ran programs give the status rustc's executable gives"
  return $rc
}
