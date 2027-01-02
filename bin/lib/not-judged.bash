# What a check's run leaves unjudged is said by lines that begin "not judged: ITEM: REASON", which the gate's runner counts and shows
# beside the step's ok, and is held to test/gate/not-judged.txt (2027-01-01: a check that skipped something and said so in its log
# alone passed as if it had looked). Sourced after $root is set.
#
#   not_judged CHECK "ITEM..." "LEFT..."
#       ITEM...: everything the check could leave; LEFT...: what this run left (none: nothing printed, status 0). Prints, for each LEFT,
#       the line "not judged: LEFT: REASON", the reason the one test/gate/not-judged.txt gives it for CHECK; a FAIL line and status 1
#       for each LEFT that the file doesn't name, for each line of CHECK whose item is no ITEM any more, and where there is no such
#       file. A line whose item this run judged stays: another host may still leave it.
#
#   not_judged_lines CHECK LOG SOURCE...
#       the same for lines LOG already has (a tool printed them, with its own reason): only the FAIL lines are printed. What CHECK could
#       leave is read from the text of SOURCE...: each "not judged: ITEM: in them.
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1

not_judged() {
  local check=$1 items=" $2 " left=$3 known=$root/test/gate/not-judged.txt st=0 x why
  [ -n "${left// /}" ] || return 0
  [ -f "$known" ] || { echo "FAIL: $check: not judged: $left, and no test/gate/not-judged.txt names it"; return 1; }
  for x in $left; do
    why=$(awk -v s="$check" -v i="$x" '$1 == s && $2 == i && NF > 2 { sub(/^[^ ]+ +[^ ]+ +/, ""); print; exit }' "$known")
    if [ -n "$why" ]; then echo "not judged: $x: $why"
    else echo "FAIL: $check: $x is not judged, and test/gate/not-judged.txt has no line \"$check $x WHY\""; st=1; fi
  done
  for x in $(awk -v s="$check" '$1 == s { print $2 }' "$known"); do
    case $items in *" $x "*) ;; *) echo "FAIL: $check: test/gate/not-judged.txt names $check $x, which the check has no more"; st=1 ;; esac
  done
  return $st
}

not_judged_lines() {
  local check=$1 log=$2 left could out st=0; shift 2
  left=$(sed -n 's/^not judged: \([^ ]*\): .*/\1/p' "$log" | sort -u | tr '\n' ' ')
  could=$(grep -ohE '"not judged: [A-Za-z0-9-]+: ' "$@" | sed 's/^"not judged: //; s/: $//' | sort -u | tr '\n' ' ')
  out=$(not_judged "$check" "$could" "$left") || st=1
  if [ $st != 0 ]; then grep '^FAIL' <<< "$out"; fi
  return $st
}
