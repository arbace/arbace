#!/bin/bash
# The pack's judge (test/asm/encode-edges-arm64/README.md): each line of each FAMILY.s, its text given to llvm-mc alone
# (`-triple=aarch64 -mattr=+fullfp16 -show-encoding`, an empty standard input but the line), held to Arbace's word or refusal on
# the line (`// VERDICT ours: [B0,B1,B2,B3]` or `ours: refused`). Bash and awk, no Python.
#
# Usage: judge.sh LLVM-MC [DIR]   DIR the pack (default: this script's directory). Prints a line for each fault and for each
#        line where llvm-mc's verdict is not the architecture's the pack states, then the counts; exit 1 when a fault:
#          same      the same word, or both refuse
#          refused   Arbace refuses, llvm-mc gives a word (a refusal by name: no fault)
#          FAULT differ     both give a word, not the same one: Arbace's encodes something else
#          FAULT accepted   Arbace gives a word, llvm-mc an error: Arbace takes what LLVM refuses
#          either           the same on a line whose verdict is either (GNU as's `fcmp d0, #0`): no fault, named
mc=${1:?judge.sh LLVM-MC [DIR]}; dir=${2:-$(cd "$(dirname "$0")" && pwd)}
"$mc" --version 2>&1 | grep -m1 -i 'version' || { echo "judge.sh: $mc does not run" >&2; exit 2; }
n=0 same=0 refused=0 differ=0 accepted=0 unlike=0 either=0
for f in "$dir"/*.s; do
  fam=$(basename "$f" .s)
  while IFS= read -r line; do
    case $line in ''|'//'*) continue ;; esac
    text=${line%%$'\t'//*} rest=${line##*$'\t'// } verdict=${rest%% *} ours=${rest##* ours: }
    out=$(printf '%s\n' "$text" | "$mc" -triple=aarch64 -mattr=+fullfp16 -show-encoding 2>&1); st=$?
    enc=$(printf '%s\n' "$out" | sed -n 's/.*encoding: \(\[[^]]*\]\).*/\1/p' | head -1)
    if [ "$st" = 0 ] && [ -n "$enc" ]; then llvm=$enc; else llvm=error; fi
    n=$((n + 1))
    if [ "$ours" = refused ]; then
      if [ "$llvm" = error ]; then same=$((same + 1)); else refused=$((refused + 1)); fi
    elif [ "$llvm" = "$ours" ]; then same=$((same + 1))
    elif [ "$llvm" = error ] && [ "$verdict" = either ]; then either=$((either + 1)); echo "either $fam: $text: ours $ours, llvm-mc refuses"
    elif [ "$llvm" = error ]; then accepted=$((accepted + 1)); echo "FAULT accepted $fam: $text: ours $ours, llvm-mc: $(printf '%s\n' "$out" | grep -m1 'error' | sed 's/^[^:]*:[0-9]*:[0-9]*: //')"
    else differ=$((differ + 1)); echo "FAULT differ $fam: $text: ours $ours, llvm-mc $llvm"; fi
    # the architecture's verdict the pack states (ok, refuse; either: none) against llvm-mc's
    case $verdict:$llvm in
      ok:error) unlike=$((unlike + 1)); echo "unlike $fam: $text: the pack says ok, llvm-mc refuses" ;;
      refuse:error|either:*|ok:*) ;;
      refuse:*) unlike=$((unlike + 1)); echo "unlike $fam: $text: the pack says refuse, llvm-mc gives $llvm" ;;
    esac
  done < "$f"
done
echo "judge.sh: $n lines: $same the same (a word or both refusing), $refused refused by Arbace alone, $differ differ, $accepted accepted by Arbace alone, $either by its own verdict; $unlike unlike the pack's verdict"
[ $((differ + accepted)) = 0 ]
