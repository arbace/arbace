#!/bin/bash
# GG1 (doc/GREAT-GREAT-SURVEY.md §2.2; GGS3-GGS9 (a)): the seed out of git, fetched by its pin. On a fabricated checkout (bin/seed
# and its libraries copied, a fake seed: a tar.xz holding SEED.edn alone), with its own cache, mirror and file:// places, no
# network and no build:
#   --check fetches nothing and passes with no archive here, fails on a cached archive that is not the pin's, on a pin that is not
#   one sha256sum line and on a places file of another seed;
#   --fetch: ARBACE_SEED_OFFLINE=1 refuses with no cache, naming the cache and a URL; a tampered archive at the first URL is
#   discarded (the negative control) and the next place's taken; only tampered places: refused, nothing cached; the mirror's
#   orphan branch (ARBACE_SEED_MIRROR) serves an empty cache; ARBACE_SEED_GO's file is taken into the cache;
#   --kept accepts a stage 0 of the pins with no archive anywhere (a kept stage 0 never downloads);
#   --published passes when the mirror holds it and a URL serves its bytes, fails when the mirror lacks it, when no URL answers and
#   when one serves other bytes (seed-audit-1223: it asked only whether the URL answers);
#   --publish-commands prints the release and the mirror's commands, runs none; --make refuses the tree's old path.
# Usage: test/gate/seed-fetch-test.bash
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/seed-fetch-test.XXXXXX"); trap 'rm -rf "$T"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
unset ARBACE_SEED_GO ARBACE_SEED_PIN ARBACE_SEED_URLS ARBACE_SEED_CACHE ARBACE_SEED_OFFLINE ARBACE_SEED_MIRROR ARBACE_HOST_EXE
P=$T/root
mkdir -p "$P/bin/lib" "$P/seed" "$P/.git" "$T/goroot/src" # (.git: queue 638, the libraries load in a checkout; git init below fills it)
cp "$src/bin/seed" "$P/bin/"; for f in tmpdir renamed-env seed-go version arbace2026 root-guard; do cp "$src/bin/lib/$f.bash" "$P/bin/lib/"; done
echo go1.27.1 > "$T/goroot/VERSION"; echo 'package x' > "$T/goroot/src/x.go"; export ARBACE_GOROOT=$T/goroot
echo "$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_goroot_hash '$T/goroot'")  go1.27.1" > "$P/seed/goroot.sha256"
printf '.tmp/\ntarget/\n' > "$P/.gitignore"
# the fake seed and a tampered copy
mkdir -p "$T/s/arbace-seed-go"
printf '{:format 1\n :version {:describe "x" :commit "%s" :dirty false :runtime "r"}}\n' "$(printf '%040d' 7)" > "$T/s/arbace-seed-go/SEED.edn"
tar -C "$T/s" -cf - arbace-seed-go | xz -c > "$T/seed.tar.xz"
cp "$T/seed.tar.xz" "$T/tampered.tar.xz"; printf 'x' >> "$T/tampered.tar.xz"
sha=$(sha256sum < "$T/seed.tar.xz" | cut -c1-64); id=${sha:0:8}
echo "$sha  arbace-seed-go.tar.xz" > "$P/seed/arbace-seed-go.tar.xz.sha256"
mkdir -p "$T/rel/seed-$id" "$T/bad/seed-$id"
cp "$T/seed.tar.xz" "$T/rel/seed-$id/arbace-seed-go.tar.xz"; cp "$T/tampered.tar.xz" "$T/bad/seed-$id/arbace-seed-go.tar.xz"
urls() { { echo "# the places"; for l in "$@"; do echo "$l"; done; } > "$P/seed/arbace-seed-go.tar.xz.url"; }
good=file://$T/rel/seed-$id/arbace-seed-go.tar.xz badu=file://$T/bad/seed-$id/arbace-seed-go.tar.xz
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$badu" "$good"
git -C "$P" init -q && git -C "$P" add -A && git -C "$P" -c user.name=t -c user.email=t@t commit -qm one || { echo "FAIL: git"; exit 1; }
# the mirror: a bare repository with the orphan branch seeds (an empty one for the control)
git init -q --bare "$T/mirror.git"; git init -q --bare "$T/empty.git"
blob=$(git -C "$T/mirror.git" hash-object -w "$T/seed.tar.xz")
tree=$(printf '100644 blob %s\t%s\n' "$blob" "$sha.tar.xz" | git -C "$T/mirror.git" mktree)
tree=$(printf '040000 tree %s\tarbace-seed-go\n' "$tree" | git -C "$T/mirror.git" mktree)
git -C "$T/mirror.git" update-ref refs/heads/seeds "$(git -C "$T/mirror.git" -c user.name=t -c user.email=t@t commit-tree "$tree" -m seed)"
seed() { (cd "$P" && env ARBACE_SEED_CACHE="$T/cache" ARBACE_SEED_MIRROR="${mirror:-$T/none.git}" TMPDIR="$T/tmp" bin/seed "$@") > "$T/out" 2>&1; }
mkdir -p "$T/tmp"

seed --check && grep -q 'pinned; its places 3' "$T/out" && [ ! -e "$T/cache/$sha.tar.xz" ] && ok "--check with no archive: the pin and places, nothing fetched" || bad "--check: $(cat "$T/out")"
ARBACE_SEED_OFFLINE=1 seed --fetch && bad "an offline fetch with no cache passed" \
  || { grep -q "ARBACE_SEED_OFFLINE=1 fetches nothing.*$T/cache/$sha.tar.xz\|$T/cache/$sha.tar.xz.*ARBACE_SEED_OFFLINE=1 fetches nothing" "$T/out" && grep -q 'file://' "$T/out" && ok "ARBACE_SEED_OFFLINE=1 refuses, naming the cache and a URL" || bad "offline: $(cat "$T/out")"; }
# no mirror here (ARBACE_SEED_MIRROR a missing repository): the tampered URL discarded, the good one taken
seed --fetch && [ "$(sha256sum < "$T/cache/$sha.tar.xz" | cut -c1-64)" = "$sha" ] && grep -q "SHA-256 .*not the pin's: discarded" "$T/out" \
  && ok "a tampered archive discarded (the negative control), the next place's taken" || bad "fetch: $(cat "$T/out")"
ARBACE_SEED_OFFLINE=1 seed --check && grep -q 'as pinned' "$T/out" && ok "offline with the cache: checked" || bad "offline check: $(cat "$T/out")"
printf 'x' >> "$T/cache/$sha.tar.xz"
seed --check && bad "--check passed a cached archive that is not the pin's" || ok "a cached archive not the pin's fails --check"
rm -f "$T/cache/$sha.tar.xz"
urls "$badu"
seed --fetch && bad "only a tampered place: fetched" || { [ ! -e "$T/cache/$sha.tar.xz" ] && ok "only a tampered place: refused, nothing cached" || bad "a tampered archive cached"; }
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$badu" "$good"
mirror=$T/mirror.git seed --fetch && grep -q 'fetched from mirror mac seeds' "$T/out" && ok "an empty cache fetched from the mirror's orphan branch" || bad "mirror: $(cat "$T/out")"
# the places' form
urls "mirror mac seeds arbace-seed-go/$(printf '%064d' 0).tar.xz" "$good"
seed --check && bad "a places file of another seed passed" || ok "a places file of another seed fails --check"
urls "ftp://example.invalid/x"
seed --check && bad "a place of no known form passed" || ok "a place of no known form fails --check"
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$good"
cp "$P/seed/arbace-seed-go.tar.xz.sha256" "$T/pin"; echo "$id  arbace-seed-go.tar.xz" > "$P/seed/arbace-seed-go.tar.xz.sha256"
seed --check && bad "a pin that is not one sha256sum line passed" || ok "a malformed pin fails --check"
cp "$T/pin" "$P/seed/arbace-seed-go.tar.xz.sha256"
# ARBACE_SEED_GO: a file at hand, checked against the pin and taken into the cache
rm -rf "$T/cache"
(cd "$P" && ARBACE_SEED_GO=$T/seed.tar.xz ARBACE_SEED_CACHE=$T/cache TMPDIR=$T/tmp bin/seed --fetch) > "$T/out" 2>&1 && [ -f "$T/cache/$sha.tar.xz" ] \
  && ok "ARBACE_SEED_GO's file taken into the cache" || bad "ARBACE_SEED_GO: $(cat "$T/out")"
(cd "$P" && ARBACE_SEED_GO=$T/tampered.tar.xz ARBACE_SEED_CACHE=$T/cache2 TMPDIR=$T/tmp bin/seed --fetch) > "$T/out" 2>&1 && bad "ARBACE_SEED_GO's tampered file taken" || ok "ARBACE_SEED_GO's tampered file refused"
# a kept stage 0 needs no archive: --kept with nothing cached and no place
rm -rf "$T/cache"; urls "file://$T/none/seed-$id/x"
h=$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_host_arch")
mkdir -p "$T/s0/$h"; printf '#!/bin/sh\n' > "$T/s0/$h/arbace"; chmod +x "$T/s0/$h/arbace"; echo "$sha" > "$T/s0/seed.sha256"
(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_pins '$P/seed/arbace-seed-go.tar.xz.sha256' $h") > "$T/s0/pins"
root=$P bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$1" "$(cat "$1/pins")" "$2"' d "$T/s0" "$h/arbace"
ARBACE_SEED_OFFLINE=1 seed --kept "$T/s0" && ok "--kept with no archive anywhere (a kept stage 0 never downloads)" || bad "--kept: $(cat "$T/out")"
ARBACE_SEED_OFFLINE=1 seed --build -o "$T/s0" --arch "$h" --no-aot && grep -q 'stage 0 kept' "$T/out" && ok "--build keeps a stage 0 of its pins with no archive" || bad "--build kept: $(cat "$T/out")"
# --published: the mirror holds it and a URL answers; the mirror lacking it fails
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$good"
mirror=$T/mirror.git seed --published && grep -q 'can be fetched' "$T/out" && ok "--published: the mirror holds it, a URL answers" || bad "--published: $(cat "$T/out")"
mirror=$T/empty.git seed --published && bad "--published passed with the mirror lacking it" || ok "--published fails when the mirror lacks it"
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "file://$T/none/seed-$id/arbace-seed-go.tar.xz"
mirror=$T/mirror.git seed --published && bad "--published passed with no URL answering" || ok "--published fails when no URL answers"
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$badu"
mirror=$T/mirror.git seed --published && bad "--published passed with a URL that serves other bytes" || { grep -q 'NOT the pinned bytes' "$T/out" && ok "--published fails when a URL serves other bytes" || bad "for another reason: $(cat "$T/out")"; }
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "$badu" "$good"
mirror=$T/mirror.git seed --published && bad "--published passed with one URL of two serving other bytes" || ok "--published fails when one URL of two serves other bytes"
# --publish-commands: printed, none run (no gh here is fine)
urls "mirror mac seeds arbace-seed-go/$sha.tar.xz" "https://github.com/arbace/arbace/releases/download/seed-$id/arbace-seed-go.tar.xz"
mkdir -p "$T/cache"; cp "$T/seed.tar.xz" "$T/cache/$sha.tar.xz"
seed --publish-commands && grep -q "^gh release create seed-$id .*--repo arbace/arbace --target $(git -C "$P" rev-parse HEAD)" "$T/out" \
  && grep -q "Printed from $(printf '%040d' 7)" "$T/out" && grep -q '^bin/seed --mirror --push' "$T/out" \
  && ok "--publish-commands prints the release's and the mirror's commands" || bad "--publish-commands: $(cat "$T/out")"
seed --make seed/arbace-seed-go.tar.xz && bad "--make into the tree's old path" || { grep -q 'not kept in the tree since GG1' "$T/out" && ok "--make refuses the tree's old path" || bad "--make old path: $(cat "$T/out")"; }

[ "$fails" = 0 ] && { echo "PASS: seed-fetch-test"; exit 0; }
echo "FAIL: seed-fetch-test ($fails)"; exit 1
