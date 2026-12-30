#!/bin/sh
# record.sh: what GNU make 4.4.1 does with this Makefile, into want.txt, by hand (bin/repr-asm kmake-check --record runs it too). It is make's shell there itself: `-c LINE` does the LINE and writes down
# the files it changed.
state() { find . ! -type d | LC_ALL=C sort | while read -r f; do echo "$f $(readlink "$f") $(cksum < "$f")"; done; }
if [ "${1:-}" = -c ]; then
  before=$(state); /bin/sh -c "$2"; st=$?
  changed=$({ echo "$before"; state; } | LC_ALL=C sort | uniq -u | sed 's,^\./,,;s, .*,,' | uniq | tr '\n' ' ')
  printf '%s\t%s\n' "$(echo ${changed:--})" "$2" >> "$LOG"; exit $st
fi
here=$(cd "$(dirname "$0")" && pwd) || exit 1
[ "$(make --version | sed -n 1p)" = 'GNU Make 4.4.1' ] || { echo "record.sh: the record is GNU make 4.4.1's" >&2; exit 2; }
work=$(mktemp -d "${TMPDIR:?}/lines.XXXXXX") && mkdir "$work/out" && cd "$work/out" || exit 1
LOG=$work/log LC_ALL=C make -s -rR SHELL="$here/record.sh" -f "$here/Makefile" day > /dev/null 2> "$work/err" || { cat "$work/err" >&2; exit 1; }
sed "s:$here:S:g" "$work/log" > "$here/want.txt"
# and what `$(shell ...)` says there afterwards to each line of asks.txt; what find names stands in no order of its own: sorted
sed "s:S/:$here/:g" "$here/asks.txt" | while read -r l; do
  case $l in \#*) continue ;; *find*) f='$(sort $(shell $(l)))' ;; *) f='$(shell $(l))' ;; esac
  printf 'export l := %s\n$(info =%s)\nx:;@:\n' "$l" "$f" | make -s -rR -f -
done | sed "s:$here:S:g" > "$here/answers.txt"
