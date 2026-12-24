#!/bin/bash
# The pack's judge (test/asm/encode-edges-amd64/README.md): each line of each FAMILY.s, its AT&T text given to llvm-mc alone
# (`-triple=x86_64 -show-encoding`), held to Arbace's bytes or refusal on the line (`# VERDICT ours: [B0,...]` or `ours: refused`);
# where both give bytes and they differ, both are decoded back (`llvm-mc -triple=x86_64 -disassemble`) and their texts compared.
# Bash and sed, no Python.
#
# Usage: judge.sh LLVM-MC [DIR]   DIR the pack (default: this script's directory). Prints a line for each fault, each other
#        encoding and each line where llvm-mc's verdict is not the architecture's the pack states, then the counts; exit 1 when a
#        fault:
#          same      the same bytes, or both refuse
#          other     both give bytes, not the same ones, which decode to the same instruction (a longer or shorter right
#                    encoding, a prefix's place): no fault
#          refused   Arbace refuses, llvm-mc gives bytes (a refusal by name: no fault)
#          either    an `either` line Arbace encodes and llvm-mc refuses (the pack names it: no fault)
#          FAULT differ     both give bytes that decode to different instructions: Arbace's encodes something else
#          FAULT accepted   Arbace gives bytes, llvm-mc an error, on an `ok` or `refuse` line: Arbace takes what LLVM refuses
mc=${1:?judge.sh LLVM-MC [DIR]}; dir=${2:-$(cd "$(dirname "$0")" && pwd)}
"$mc" --version 2>&1 | grep -m1 -i 'version' || { echo "judge.sh: $mc does not run" >&2; exit 2; }
dis() { printf '%s\n' "$1" | tr -d '[]' | tr ',' ' ' | "$mc" -triple=x86_64 -disassemble 2>&1 | grep -v '^[[:space:]]*\.text' | sed 's/#.*//; s/[[:space:]]\+/ /g; s/^ //; s/ $//' | grep -v '^$'; }
n=0 same=0 other=0 refused=0 either=0 differ=0 accepted=0 unlike=0
for f in "$dir"/*.s; do
  fam=$(basename "$f" .s)
  while IFS= read -r line; do
    case $line in ''|'#'*) continue ;; esac
    text=${line%%$'\t'#*} rest=${line##*$'\t'# } verdict=${rest%% *} ours=${rest##* ours: }
    out=$(printf '%s\n' "$text" | "$mc" -triple=x86_64 -show-encoding 2>&1); st=$?
    enc=$(printf '%s\n' "$out" | sed -n 's/.*encoding: \(\[[^]]*\]\).*/\1/p' | head -1)
    if [ "$st" = 0 ] && [ -n "$enc" ]; then llvm=$enc; else llvm=error; fi
    n=$((n + 1))
    if [ "$ours" = refused ]; then
      if [ "$llvm" = error ]; then same=$((same + 1)); else refused=$((refused + 1)); fi
    elif [ "$llvm" = "$ours" ]; then same=$((same + 1))
    elif [ "$llvm" = error ]; then
      why=$(printf '%s\n' "$out" | grep -m1 'error' | sed 's/^[^:]*:[0-9]*:[0-9]*: //')
      if [ "$verdict" = either ]; then either=$((either + 1)); echo "either $fam: $text: ours $ours, llvm-mc: $why"
      else accepted=$((accepted + 1)); echo "FAULT accepted $fam: $text: ours $ours, llvm-mc: $why"; fi
    else
      a=$(dis "$ours") b=$(dis "$llvm")
      if [ -n "$a" ] && [ "$a" = "$b" ]; then other=$((other + 1)); echo "other $fam: $text: ours $ours, llvm-mc $llvm, both $a"
      else differ=$((differ + 1)); echo "FAULT differ $fam: $text: ours $ours ($a), llvm-mc $llvm ($b)"; fi
    fi
    # the architecture's verdict the pack states (ok, refuse; either: none) against llvm-mc's
    case $verdict:$llvm in
      ok:error) unlike=$((unlike + 1)); echo "unlike $fam: $text: the pack says ok, llvm-mc refuses" ;;
      refuse:error|either:*|ok:*) ;;
      refuse:*) unlike=$((unlike + 1)); echo "unlike $fam: $text: the pack says refuse, llvm-mc gives $llvm" ;;
    esac
  done < "$f"
done
echo "judge.sh: $n lines: $same the same (bytes, or both refusing), $other other bytes of the same instruction, $refused refused by Arbace alone, $either either lines llvm-mc refuses, $differ differ, $accepted accepted by Arbace alone; $unlike unlike the pack's verdict"
[ $((differ + accepted)) = 0 ]
