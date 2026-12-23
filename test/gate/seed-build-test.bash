#!/bin/bash
# bin/seed --build pins no incomplete stage 0 (seed-audit-1223): on a fabricated checkout, seed and toolchain (its bin/go a stub that
# writes a stub executable, which "prepares" the image and prints what STUB_PREPARE says), bin/seed --build --no-aot
#   builds, pins and then keeps a stage 0 whose namespaces all prepare (the control);
#   refuses one of which a namespace does not load ("image: not prepared: ...", exit 0 of the preparing run), leaving no pins and
#   no seed.sha256, so that nothing keeps it. Until then the line was printed and the stage 0 pinned, kept from then on.
#   scans each executable it built before it pins any (go-scan-seed-1223), and pins none on a refusal or a scan that failed.
# No executable, no build, seconds. By hand: test/gate/seed-build-test.bash [CHECKOUT]
set -uo pipefail
src=$(cd "${1:-$(dirname "$0")/../..}" && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/seed-build-test.XXXXXX"); trap 'rm -rf "$T"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
unset ARBACE_SEED_GO ARBACE_SEED_PIN ARBACE_SEED_FORCE SEED_BUILD_LOCKED ARBACE_HOST_EXE
P=$T/root; g=$T/goroot
mkdir -p "$P/bin/lib" "$P/seed" "$P/.git" "$g/bin" "$g/src/runtime" "$T/cache"
cp "$src/bin/seed" "$P/bin/"; for f in tmpdir renamed-env seed-go version root-guard; do cp "$src/bin/lib/$f.bash" "$P/bin/lib/"; done
# bin/narrowspill's stub (seed_go_scan): STUB_SCAN its status, SCANNED the file it notes the executable in
printf '#!/bin/bash\necho "$1" >> "%s"\n[ "${STUB_SCAN:-0}" = 0 ] || echo "split	main.f	(the stub)"\nexit ${STUB_SCAN:-0}\n' "$T/scanned" > "$P/bin/narrowspill"; chmod +x "$P/bin/narrowspill"
echo go1.27.1 > "$g/VERSION"; echo 'package runtime' > "$g/src/runtime/x.go"
# go build ... -o EXE ...: EXE a script that writes the image ARBACE_PREPARE names
cat > "$g/bin/go" <<'EOT'
#!/bin/bash
while [ $# -gt 0 ]; do [ "$1" = -o ] && out=$2; shift; done
printf '#!/bin/bash\necho image > "$ARBACE_PREPARE"\nprintf %%s "${STUB_PREPARE:-}"\n' > "$out"; chmod +x "$out"
EOT
chmod +x "$g/bin/go"
hash=$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_goroot_hash '$g'")
echo "$hash  go1.27.1" > "$P/seed/goroot.sha256"
s=$T/pack/arbace-seed-go; mkdir -p "$s/mod/cmd/arbace" "$s/overlay/runtime"
: > "$s/mod/cmd/arbace/image.bin"; echo 'module arbace' > "$s/mod/go.mod"; echo 'package runtime' > "$s/overlay/runtime/p.go"
printf 'arbace.a\narbace.b\n' > "$s/namespaces.txt"
printf '{:format 1\n :version {:describe "x"}\n :go "go1.27.1"\n :goroot-sha256 "%s"\n :files 5}\n' "$hash" > "$s/SEED.edn"
tar -C "$T/pack" -cf - arbace-seed-go | xz -c > "$T/seed.tar.xz"
sha=$(sha256sum < "$T/seed.tar.xz" | cut -c1-64); mv "$T/seed.tar.xz" "$T/cache/$sha.tar.xz"
echo "$sha  arbace-seed-go.tar.xz" > "$P/seed/arbace-seed-go.tar.xz.sha256"
build() { (cd "$P" && ARBACE_GOROOT=$g ARBACE_SEED_CACHE=$T/cache ARBACE_SEED_OFFLINE=1 bin/seed --build --no-aot "$@") > "$T/log" 2>&1; }
kept() { (cd "$P" && ARBACE_GOROOT=$g bin/seed --kept target/seed) > "$T/kept.log" 2>&1; }

build && kept && ok "a stage 0 whose namespaces prepare: built, pinned, kept" || bad "the control: $(tail -3 "$T/log" "$T/kept.log" | tr '\n' ' ')"
if STUB_PREPARE=$'image: not prepared: arbace.b no such var\n' build --force; then bad "a stage 0 without a namespace built (exit 0)"
else grep -q 'a namespace not prepared' "$T/log" && ok "a stage 0 without a namespace: refused" || bad "refused for another reason: $(tail -3 "$T/log" | tr '\n' ' ')"; fi
kept && bad "the stage 0 without a namespace is kept: $(cat "$T/kept.log")" || ok "... and nothing keeps it: $(cat "$T/kept.log" | cut -c1-80)"

# go-scan-seed-1223: the scan's status 1 (a hit) and 2 (nothing judged) both refuse; the executable scanned is the one built, once
for st in 1 2; do
  : > "$T/scanned"
  if STUB_SCAN=$st build --force; then bad "a stage 0 the scan refuses (status $st) was built, exit 0"
  else grep -q "refused: .*status $st" "$T/log" && ok "the scan's status $st: refused" || bad "status $st refused for another reason: $(tail -2 "$T/log")"; fi
  kept && bad "status $st: kept all the same" || ok "... and nothing keeps it"
  [ "$(cat "$T/scanned")" = "$P/target/seed/$(uname -m | sed 's/x86_64/amd64/; s/aarch64/arm64/')/arbace" ] && ok "... the executable built was the one scanned" || bad "scanned: $(cat "$T/scanned")"
done
build --force --arch amd64,arm64 && [ "$(tail -2 "$T/scanned" | sed 's|.*/seed/||' | tr '\n' ' ')" = "amd64/arbace arm64/arbace " ] && ok "two architectures: both scanned, then pinned" || bad "two architectures: $(tail -2 "$T/scanned")"
: > "$T/scanned"; build --arch amd64,arm64 && [ ! -s "$T/scanned" ] && ok "a stage 0 kept is not scanned again" || bad "kept: $(cat "$T/scanned") $(tail -1 "$T/log")"

[ "$fails" = 0 ] && { echo "PASS: seed-build-test"; exit 0; }
echo "FAIL: seed-build-test ($fails)"; exit 1
