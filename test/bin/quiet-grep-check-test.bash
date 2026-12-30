#!/bin/bash
# quiet-grep-check.bash on made-up scripts: each form of the pipe found, what is none left alone, the list held both ways. Seconds.
# Usage: test/bin/quiet-grep-check-test.bash [CHECK]      (CHECK: another check in its place, a changed copy that must fail)
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd); chk=${1:-$here/quiet-grep-check.bash}
root=$(cd "$here/../.." && pwd); . "$root/bin/lib/tmpdir.bash"
T=$(mktemp -d "$TMPDIR/quiet-grep-check-test.XXXXXX") || exit 2; trap 'rm -rf "$T"' EXIT
n=0 bad=0
is() { n=$((n + 1)); if [ "$2" = "$3" ]; then echo "ok   $1"; else bad=$((bad + 1)); echo "FAIL $1: $3, want $2"; fi; }
# (¦ is the pipe: in this file's own text it would be one)
one() { printf '%s\n' "${2//¦/|}" > "$T/x.sh"; local c; c=$("$BASH" "$chk" --root "$T" x.sh | grep -c '^FAIL x.sh'); is "$1" "$3" "$c"; }
one 'the plain form'                          'w ¦ grep -q X && echo bad ¦¦ echo ok' 1
one 'behind a !'                              '! w ¦ grep -q X ¦¦ fail' 1
one 'in an if that fails on a match'          'if w ¦ grep -q X; then echo FAIL; fi' 1
one 'q among other letters'                   'w ¦ grep -aqxF -- "$x"' 1
one 'q behind the pattern, and --quiet'       $'w ¦ grep X -q\nw ¦ grep --quiet X' 2
one 'egrep, and an environment word'          $'w ¦ egrep -q X\nw ¦ LC_ALL=C grep -q X' 2
one 'a pipe at the end of the line'           $'if w ¦\n   grep -q X; then echo; fi' 1
one 'a pipe at the start of the next line'    $'w\\\n  ¦ grep -q X' 1
one 'the same without a backslash, in $( )'   $'x=$(w ¦\n  sort ¦\n  grep -q X)' 1
one 'two in one line'                         'w ¦ grep -q X && v ¦ grep -q Y' 2
one 'in the text of bash -c'                  "xargs bash -c 'w ¦ grep -q X'" 1
one 'in braces'                               '{ w ¦ grep -q X; } ¦¦ y=1' 1
one '¦& is a pipe'                            'w ¦& grep -q X' 1
one 'a grep of a file behind ¦¦ is none'      'a ¦¦ grep -q X f' 0
one 'a grep that reads all is none'           $'w ¦ grep X > "$o"\nw ¦ grep -c X\nw ¦ grep -v X ¦ sort -q' 0
one 'a here-string is none'                   'grep -q X <<< "$y"' 0
one 'a comment is none'                       $'# w ¦ grep -q X\n  # and w ¦ grep -q X' 0
one 'patterns read from the pipe are none'    $'w ¦ grep -qf - f\nw ¦ grep -qFx -f - "$1"' 0
one '  a pattern of a file is one'            'w ¦ grep -qf pats' 1
one '  the next grep of the line is one'      'w ¦ grep -qf - f; v ¦ grep -q X' 1
one 'out_has and out_lacks are none'          $'. "$root/bin/lib/core/ask.bash"\nout_has X -- w\nout_lacks -w "$x" -- nm -u o ¦¦ fail' 0
one '! before out_lacks'                      $'. "$root/bin/lib/core/ask.bash"\nif \x21 out_lacks X -- w; then :; fi' 1
one 'out_has, and ask.bash never read'        $'out_has X -- w ¦¦ fail\nout_has Y -- w ¦¦ fail' 1
one 'sift in a writer, and it never read'     $'left() { ls ¦ sift -v X; }' 1
printf 'w \174 grep -q X \\\n' > "$T/x.sh"; echo 'echo' > "$T/y.sh"
is "a line left open at a file's end is that file's" 'FAIL x.sh:1' "$("$BASH" "$chk" --root "$T" x.sh y.sh | grep -o '^FAIL [xy].sh:[0-9]*')"
printf 'w \174 grep -q X\n' > "$T/x.sh"
printf '# the list\nx.sh\tw \174 grep -q X\ta control: the form itself\n' > "$T/l"; "$BASH" "$chk" --root "$T" --list "$T/l" x.sh > "$T/o"; is 'a place of the list is let through' '0 quiet-grep-check: 1 found, 1 in the list, 0 failed' "$? $(cat "$T/o")"
printf 'w \174 grep -q X\nw \174 grep -q X\n' > "$T/x.sh"; "$BASH" "$chk" --root "$T" --list "$T/l" x.sh > "$T/o"; is '  one place, not every such line' '1 1' "$? $(grep -c '^FAIL x.sh:2' "$T/o")"
printf 'echo\n' > "$T/x.sh"; "$BASH" "$chk" --root "$T" --list "$T/l" x.sh > "$T/o"; is 'a line of the list that names no pipe fails' '1 1' "$? $(grep -c 'the list names a pipe that is not there' "$T/o")"
"$BASH" "$chk" --root "$T" --list "$T/none" x.sh > "$T/o"; is 'a list that is not there fails' 1 $?
printf 'x.sh\tw\n' > "$T/l"; "$BASH" "$chk" --root "$T" --list "$T/l" x.sh > "$T/o"; is 'a line of the list without a reason fails' 1 $?
echo "quiet-grep-check-test: $n checks, $bad failed"; [ $bad = 0 ]
