#!/bin/bash
# bin/homogeneity's negative controls, on a repository of its own made for the run: a planted foreign file moves the
# figure, the working tree does not, a path no rule covers is refused by name, so are a code file with no language and an
# empty listing, --check fails on another figure, and --elf refuses what is no ELF file. A minute or two; no gate step.
# Environment: ARBACE_HOST_EXE, the tools' host.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
t=$(mktemp -d "${TMPDIR:?}/homogeneity.XXXXXX") || exit 1
trap 'rm -rf "${t:?}"' EXIT
r=$t/repo
git init -q "$r" || exit 1
g() { git -C "$r" -c user.name=control -c user.email=control@invalid -c commit.gpgsign=false "$@"; }
save() { g add -A && g commit -q --allow-empty -m control; }
cat > "$t/classes.edn" <<EDN
{:name "control" :record "$t/record.edn" :commands "^bin/" :checks "^test/"
 :notes {:source "n" :commands "n" :checks "n" :machine "n"} :forms [:lisp]
 :kinds {:lisp [".ae"] :python [".py"]}
 :rules [{:path "\\\\.md\$" :as :document :why "a document"}
         {:path "^src/.*\\\\.(ae|py)\$" :as :code :why "code"}
         {:path "^bin/[^.]*\$" :as :code :why "a command"}]}
EDN
bad=0
# want NAME STATUS PATTERN [ARGS...]: bin/homogeneity on the repository ends with STATUS (0, or 1 for a refusal) and says PATTERN
want() {
  local name=$1 status=$2 pattern=$3 out rc
  shift 3
  out=$("$root/bin/homogeneity" --repo "$r" --classes "$t/classes.edn" "$@" 2>&1); rc=$?
  if [ "$rc" = "$status" ] && grep -q -- "$pattern" <<< "$out"; then
    echo "ok: $name"
  else
    echo "FAIL: $name: status $rc, wanted $status and '$pattern':"; echo "$out"; bad=1
  fi
}
mkdir -p "$r/src" "$r/bin"
save
want "an empty listing fails" 1 "an empty listing"
printf ';; %096d\n' 0 > "$r/src/a.ae"   # 100 bytes
echo text > "$r/README.md"
save
want "forms alone" 0 "^source: 100.00 % with converted code; 100.00 % without (100 of 100 bytes" --record
want "the record holds" 0 "^ok: the record" --check
printf '# %097d\n' 0 > "$r/src/foreign.py"   # 100 bytes
want "the working tree is not read" 0 "^source: 100.00 % with converted code; 100.00 % without (100 of 100 bytes"
save
want "a planted foreign file moves the figure" 0 "^source: 50.00 % with converted code; 50.00 % without (100 of 200 bytes"
sed -i 's/:forms 100,/:forms 99,/' "$t/record.edn"
want "another figure than the record's fails the check" 1 "^FAIL: the record" --check
echo x > "$r/src/uncovered.zzz"
save
want "a path no rule covers is refused by name" 1 "src/uncovered.zzz: no rule covers it"
g rm -q src/uncovered.zzz
echo x > "$r/bin/tool"
save
want "a command with no language is refused" 1 "bin/tool: a code rule covers it, but it has no language"
printf '#!/bin/python3\n' > "$r/bin/tool"
save
want "a #! line gives the language" 0 "^commands: 0.00 % with converted code; 0.00 % without (0 of 15 bytes"
want "what is no ELF file is refused" 1 "is not a 64-bit little-endian ELF file" --elf own="$r/src/a.ae"
[ "$bad" = 0 ] && echo "bin/homogeneity's controls: all held"
exit "$bad"
