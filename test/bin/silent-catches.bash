#!/bin/bash
# The catches that swallow any error without a word (the user, 2027-01-01, relayed by main): each place of the .ae files of arbace/, go/ and test/'s judges that takes Throwable, Exception
# or anything as wide, in Go (recover), and doesn't tell of it is a line of the known file test/bin/silent-catches.tsv. A new one fails, and so does a line whose catch is
# cured or gone. What counts as telling stands in the program's head (test/bin/silent_catches.ae). Then the controls: a new one planted, a stale line, an empty tree, a
# missing known file, each refused. The essential gate's step silent-catches; seconds, on the tools' host.
#
# Usage: test/bin/silent-catches.bash [--root DIR] [--known FILE] [--write|--print]
#        --write: the known file written again, the words kept, a new line's word `?`, which fails until it is written; --print: what is found, with line and text
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/tools.bash"
dir=$root known=$root/test/bin/silent-catches.tsv how=()
while [ $# -gt 0 ]; do
  case $1 in
    --root) dir=$2; shift 2 ;;
    --known) known=$2; shift 2 ;;
    --write|--print) how=("$1"); shift ;;
    *) echo "silent-catches: [--root DIR] [--known FILE] [--write|--print]" >&2; exit 2 ;;
  esac
done
T=$(mktemp -d "$TMPDIR/silent-catches.XXXXXX") || exit 2; trap 'rm -rf "$T"' EXIT
# test/'s programs that are judged, no judges: what is converted from Java, the corpora, the fixtures and the generators of them
judged='^test/(arbace-go-pgo\.ae|build/go/|java/(frameworks|forms|project)/|java-fixtures/|goi/run/|repr/(java/expected|go/(cases|carry|convert))/|core/(bound|m2/probes|clojure/(cr9|cdiff/(libs|jdk|jdk-next|ordinary|kept|gen2?\.ae)))|core/kernel/(jvm_eval|java_probes|java_emit)/|j2g/(fixtures|unit|eval)/|jvm/(fixtures|b2j/cases)/|jrt/serialization/suid/forms/|programs/|oracle/forms/)'
judge() {  # judge DIR KNOWN [HOW]
  (cd "$1" && find arbace go test -name '*.ae' 2> "$T/find" | grep -vE "$judged" | LC_ALL=C sort | tr '\n' '\0' | xargs -0 -r grep -lE '\([[:space:],]*(catch|recover)([^[:alnum:]_*+!?<>=.%$&/-]|$)') > "$T/files"
  [ -s "$T/files" ] || { echo "silent-catches: FAIL $1 has no .ae file with a catch in arbace/, go/ or test/: nothing was looked at"; return 1; }
  arbace_tool -p "$root/test" -m bin.silent-catches "$1" "$2" "$T/files" "${@:3}" < /dev/null
}
judge "$dir" "$known" "${how[@]}" || exit 1
[ ${#how[@]} = 0 ] && [ "$dir" = "$root" ] || exit 0
# the two that the program can't see in itself
mkdir -p "$T/empty/arbace" "$T/empty/go" "$T/empty/test"; bad=0
if judge "$T/empty" "$known" > "$T/out" 2>&1; then echo "silent-catches: FAIL control: an empty tree passes"; bad=1; fi
mkdir -p "$T/one/arbace" "$T/one/go" "$T/one/test"; echo '(defn a [] (try (f) (catch Exception _ nil)))' > "$T/one/arbace/a.ae"
if judge "$T/one" "$T/none.tsv" > "$T/out" 2>&1 || ! grep -qF 'no known file' "$T/out"; then echo "silent-catches: FAIL control: a missing known file passes"; bad=1; fi
: > "$T/none.tsv"
if judge "$T/one" "$T/none.tsv" > "$T/out" 2>&1 || ! grep -qF 'new: arbace/a.ae:1 a' "$T/out"; then echo "silent-catches: FAIL control: a new one in a file passes"; bad=1; fi
[ $bad = 0 ] && echo "silent-catches: 3 controls on made trees as they must"
exit $bad
