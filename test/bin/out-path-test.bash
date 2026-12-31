#!/bin/bash
# No tool of bin/ replaces a device given as its output (bin/lib/out-path.bash).
# 1. the rule itself, asked by name (it reads, it writes nothing): paths under /dev and through `..`, and links and links to links (into the
#    stand-in of 2: this test makes no link to a device); for a directory that is removed first also /, the checkout, one above it and one
#    that holds a .git.
# 2. each tool that takes its output from the command line, called with a stand-in for /dev under this test's own directory
#    (ARBACE_OUT_DEV): its `null` and `stdout`, plain files, and a link to one. The tool must refuse by its name and leave every file as it was.
#    No tool is ever called with a path under /dev, with / or with the checkout, so a guard that is gone costs a file of this test's alone;
#    ARBACE_HOST_EXE and ARBACE_GOROOT are stubs, so that no work is done behind it either.
# 3. the judge's control: a tool of this test's own without the guard, which renames onto its output, is found.
# arbace.kernel.asm.real's `lower` holds the same rule in its own text (no command of bin/ calls it): not asked here.
# `bin/repr-java declarations OUT`, which removes OUT, does not ask yet: that script is in the digest that jdk/provenance.edn and three more
# files keep of the Java reader, so the line goes in with the reader's next change (arbace_out_dir_ok "repr-java declarations" "$1").
# `bin/seed --build -o DIR`, which removes what it finds in DIR, does not ask yet either: 2a.
# Seconds, no executable. Usage: test/bin/out-path-test.bash
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd); root=$src
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
d=$(mktemp -d "$TMPDIR/out-path-test.XXXXXX") && d=$(cd -P "$d" && pwd) || exit 2; trap 'rm -rf "${d:?}"' EXIT
fails=0 n=0
ok() { n=$((n + 1)); }
bad() { echo "FAIL $1"; fails=$((fails + 1)); }
. "$src/bin/lib/out-path.bash" || exit 2
unset ARBACE_OUT_DEV

# 1. the rule
mkdir "$d/dev0"; : > "$d/dev0/null"; ln -s "$d/dev0" "$d/devdir"; ln -s "$d/dev0/null" "$d/tonull"; ln -s "$d/dev0/none" "$d/tonone"; ln -s tonull "$d/tolink"; mkdir "$d/plain" "$d/repo" "$d/repo/.git" "$d/wt" "$d/other"
echo "gitdir: $d/store/worktrees/wt" > "$d/wt/.git"; echo "gitdir: $d/elsewhere/worktrees/wt" > "$d/other/.git"; : > "$d/file"
up=../../../../../../../../../../../../../../../../../../../..
for p in /dev /dev/null /dev/stdout /dev/fd/1 /dev/shm/x /dev//./new "$d/$up/dev/x" "$d/devdir" "$d/devdir/x/y" "$d/tonull" "$d/tonone" "$d/tolink" ''; do
  if ARBACE_OUT_DEV=$d/dev0 arbace_out_ok t "$p" 2> "$d/e" || ! grep -q '^t: refused: ' "$d/e"; then bad "the rule takes the output '$p'"; else ok; fi
done
for p in "$d/file" "$d/plain" "$d/new/x" "$d/plain/../new" /devices/x bin/new; do if arbace_out_ok t "$p"; then ok; else bad "the rule refuses the output $p"; fi; done
for p in / "$d/$up" "$src" "$src/bin/.." "${src%/*}" "$d/repo" "$d/wt" /dev/null; do
  if arbace_out_dir_ok t "$p" 2> "$d/e" || ! grep -q '^t: refused: ' "$d/e"; then bad "the rule takes the directory $p"; else ok; fi
done
if arbace_out_dir_ok t --of "$d/store" "$d/other" 2> "$d/e"; then bad "another repository's worktree is taken"; else ok; fi
for p in "$d/plain" "$d/new" "$d/wt"; do if arbace_out_dir_ok t --of "$d/store" "$p"; then ok; else bad "the rule refuses the directory $p"; fi; done

# 2. the tools: dev/null, dev/stdout, and out, a link to dev/null
stub=$d/stub; mkdir -p "$stub/goroot/bin" "$d/prog/go" "$d/in"; printf '#!/bin/bash\necho "$0 $*" >> "%s"\nexit 9\n' "$d/ran" > "$stub/exe"; chmod +x "$stub/exe"; cp "$stub/exe" "$stub/goroot/bin/go"
echo 1 > "$d/in/a.ml"; echo 1 > "$d/in/a.core"; echo 1 > "$d/in/a.mll"; echo 1 > "$d/in/a.py"
state() { (cd "$d/dev" && ls -li --time-style=+%s && cat null stdout); ls -li --time-style=+%s "$d/out"; }
fresh() { rm -rf "${d:?}/dev" "${d:?}/out" "${d:?}/ran"; mkdir "$d/dev"; echo a null > "$d/dev/null"; echo a stdout > "$d/dev/stdout"; ln -s dev/null "$d/out"; }
# judge NAME CMD.. : every word @ of CMD is the output; 0 when each call is refused by name and nothing changed; else why it is not
judge() {
  local name=$1 p a w st s; shift; why=
  for p in "$d/dev/null" "$d/dev/stdout" "$d/out"; do
    fresh; s=$(state); a=(); for w; do [ "$w" = @ ] && w=$p; a+=("$w"); done
    (cd "$src" && ARBACE_OUT_DEV=$d/dev ARBACE_HOST_EXE=$stub/exe REPR_JAVA_EXE=$stub/exe ARBACE_GOROOT=$stub/goroot timeout 60 "${a[@]}") > "$d/log" 2>&1 < "$d/file"; st=$?
    if [ "$(state)" != "$s" ]; then why="${p#"$d/"} was replaced"; return 1; fi
    if [ $st = 0 ] || ! grep -q "refused: the output $p is under $d/dev" "$d/log"; then why="${p#"$d/"}: status $st, no refusal: $(tail -1 "$d/log" | cut -c1-160)"; return 1; fi
    if [ -s "$d/ran" ]; then why="${p#"$d/"}: it worked before it refused: $(head -1 "$d/ran" | cut -c1-160)"; return 1; fi
  done
}
t() { if judge "$@"; then ok; echo "ok   $1"; else bad "$1: $why"; fi; }
b=$src/bin
t build-go "$b/build-go" --arch amd64 -o @ "$d/prog"
t arbace-go "$b/arbace-go" --build-program "$d/prog" -o @
t jsi-program "$b/jsi" program "$d/prog" --out @
t arbace-build "$b/arbace" build -o @ "$d/in/a.py"
t rsi-list "$b/rsi" list --set samples -o @
t managed-compile "$b/core-kernel" managed-compile -o @ "$d/in/a.core"
t managed-ocaml "$b/core-kernel" managed-compile ocaml -o @ "$d/in/a.ml"
t managed-haskell "$b/core-kernel" managed-compile haskell -o @ "$d/prog"
t ocamllex "$b/repr-ocaml" ocamllex -o @ "$d/in/a.mll"
t goi-table "$b/goi" table --out @
t jrt-convert-predict "$b/jrt-convert" predict --out @
t hsi-dumps "$b/hsi" dumps --out @
t cppi-runtime-swap "$b/cppi" runtime-swap "$d/in" "$d/in" "$d/in" @
t javad-convert "$b/javad" vendor convert @
t native-corpus "$b/lib/repr-go/native-corpus" --src-only x509roots @
t javac-vendor-platform "$b/javac-vendor" platform @
t arbace-2026-worktree "$b/arbace-2026" worktree fake @
t arbace-2026-remove "$b/arbace-2026" worktree --remove @

# 2a. the one command of these that doesn't ask yet, by name: `bin/seed --build -o DIR`. Its bytes are in the line a stage 0 is kept by
#    (bin/lib/seed-go.bash, seed_go_pins), so the rule goes in with the next re-seed. Not called here, for nothing in it would refuse. The day
#    it asks, this exception fails, and the line that belongs in 2 is: t seed-build env ARBACE_SEED_OFFLINE=1 "$b/seed" --build -o @
# asks FILE: the script's text calls the rule, not in a comment
asks() { [ -n "$(grep -v '^[[:space:]]*#' "$1" | grep 'arbace_out_\(dir_\)\?ok')" ]; }
if asks "$b/seed"; then bad "bin/seed asks the rule now: this test's exception for it is out of date (2a)"; else ok; echo "not asked yet, by name: bin/seed --build -o DIR (until the next re-seed)"; fi
if asks "$b/build-go"; then ok; else bad "the exception's own look finds no call in bin/build-go, which has one"; fi

# 3. the judge's control
printf '#!/bin/bash\necho x > "$1.new" && mv "$1.new" "$1"\n' > "$stub/renames"; chmod +x "$stub/renames"
if judge renames "$stub/renames" @; then bad "a tool that renames onto its output passes"; elif [[ $why == *"was replaced" ]]; then ok; else bad "the control fails for another reason: $why"; fi
printf '#!/bin/bash\nexit 1\n' > "$stub/fails"; chmod +x "$stub/fails"
if judge fails "$stub/fails" @; then bad "a tool that only fails passes"; else ok; fi
echo "out-path-test: $n held, $fails failed"; [ $fails = 0 ]
