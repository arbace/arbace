#!/bin/bash
# bin/seed --build pins no incomplete stage 0 (seed-audit-1223): on a fabricated checkout, seed and toolchain (its bin/go a stub that
# writes a stub executable, which "prepares" the image and prints what STUB_PREPARE says), bin/seed --build --no-aot
#   builds, pins and then keeps a stage 0 whose namespaces all prepare (the control);
#   refuses one of which a namespace does not load ("image: not prepared: ...", exit 0 of the preparing run), leaving no pins and
#   no seed.sha256, so that nothing keeps it. Until then the line was printed and the stage 0 pinned, kept from then on;
#   records the executable's size and SHA-256 beside the pins (exes.sha256): a cut one is kept by nothing (--kept, --link, --build,
#   bin/lib/host.bash) and built again, one changed at its size is found by the whole digest (seed_go_exes_whole, the start of what
#   is vouched for);
#   takes the caller's GO* and CGO_* variables away from the toolchain but the caches' and the limits' (seed_go_env_clear), as the
#   other callers do (bin/arbace-go's go_env, bin/jrt's goenv, bin/lib/go-build.bash's go_build_plan);
#   refuses a toolchain whose bin/go or pkg/tool changed on this host with the pin unchanged (seed_go_tools_check);
#   and bin/lib/host.bash builds again rather than run a stage 0 of another Go pin.
#   scans each executable it built before it pins any (go-scan-seed-1223), and pins none on a refusal or a scan that failed.
# No executable, no build, seconds. By hand: test/gate/seed-build-test.bash [CHECKOUT]
set -uo pipefail
src=$(cd "${1:-$(dirname "$0")/../..}" && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/seed-build-test.XXXXXX"); trap 'rm -rf "$T"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
unset ARBACE_SEED_GO ARBACE_SEED_PIN ARBACE_SEED_FORCE SEED_BUILD_LOCKED ARBACE_HOST_EXE GOMEMLIMIT GOMAXPROCS GOGC GOCACHE GOMODCACHE GOPATH # (the last six, let through, are the rows' own to set)
P=$T/root; g=$T/goroot
mkdir -p "$P/bin/lib" "$P/seed" "$P/.git" "$g/bin" "$g/src/runtime" "$T/cache"
cp "$src/bin/seed" "$P/bin/"; for f in tmpdir renamed-env seed-go version root-guard written-env; do cp "$src/bin/lib/$f.bash" "$P/bin/lib/"; done
sed -i 's/"ARBACE_GOROOT ARBACE_SEED_\* SEED_BUILD_LOCKED/&  STUB_*/' "$P/bin/seed" # (the stub's own switch, through the environment written out)
# bin/narrowspill's stub (seed_go_scan): STUB_SCAN its status, SCANNED the file it notes the executable in
printf '#!/bin/bash\necho "$1" >> "%s"\n[ "${STUB_SCAN:-0}" = 0 ] || echo "split	main.f	(the stub)"\nexit ${STUB_SCAN:-0}\n' "$T/scanned" > "$P/bin/narrowspill"; chmod +x "$P/bin/narrowspill"
echo go1.27.1 > "$g/VERSION"; echo 'package runtime' > "$g/src/runtime/x.go"
# go build ... -o EXE ...: EXE a script that writes the image ARBACE_PREPARE names
cat > "$g/bin/go" <<'EOT'
#!/bin/bash
env | grep '^GO\|^CGO_' | LC_ALL=C sort > "$(dirname "$0")/../../go.env"
while [ $# -gt 0 ]; do [ "$1" = -o ] && out=$2; shift; done
printf '#!/bin/bash\nenv > "$(dirname "$0")/../../../../prepare.env"\necho image > "$ARBACE_PREPARE"\nprintf %%s "${STUB_PREPARE:-}"\n' > "$out"; chmod +x "$out"
EOT
chmod +x "$g/bin/go"
hash=$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_goroot_hash '$g'")
echo "$hash  go1.27.1" > "$P/seed/goroot.sha256"
s=$T/pack/arbace-seed-go; mkdir -p "$s/mod/cmd/arbace" "$s/overlay/runtime"
: > "$s/mod/cmd/arbace/image.bin"; echo 'module arbace' > "$s/mod/go.mod"; echo 'package runtime' > "$s/overlay/runtime/p.go"
printf 'arbace.a\narbace.b\n' > "$s/namespaces.txt"
printf '{:format 1\n :version {:describe "x"}\n :go "go1.27.1"\n :goroot-sha256 "%s"\n :files 4\n :bytes 48}\n' "$hash" > "$s/SEED.edn"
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

# ---- the review of seed-audit-1223: what is unpacked is what was packed, and the caller's variables reach nothing
pack() { tar -C "$T/pack" "$@" -cf - arbace-seed-go | xz -c > "$T/p.xz"; local x; x=$(sha256sum < "$T/p.xz" | cut -c1-64); mv "$T/p.xz" "$T/cache/$x.tar.xz"; echo "$x  arbace-seed-go.tar.xz" > "$P/seed/arbace-seed-go.tar.xz.sha256"; }
pack --exclude=p.go; build --force && bad "a seed short of a file built" || { grep -q 'unpacked to 3 files, .*says 4 files, 48 bytes' "$T/log" && ok "a seed short of a file: refused" || bad "for another reason: $(tail -2 "$T/log")"; }
ln -s /etc/hostname "$s/mod/l.go"; pack; rm "$s/mod/l.go"; build --force && bad "a seed with a link built" || { grep -q 'l.go is neither a file nor a directory' "$T/log" && ok "a seed with a link: refused, named" || bad "for another reason: $(tail -2 "$T/log")"; }
pack; (export TAR_OPTIONS=--exclude=p.go XZ_OPT=--bad GOFLAGS=-x ARBACE_PATH=/x ARBACE_PATH_FIRST=1 ARBACE_NO_AOT=1; build --force) && [ -f "$P/target/seed/src/overlay/runtime/p.go" ] \
  && [ -s "$T/prepare.env" ] && ! grep -qE '^(ARBACE_PATH|ARBACE_NO_AOT|TAR_OPTIONS|XZ_OPT)' "$T/prepare.env" && grep -q "caller's .*ARBACE_PATH.* dropped" "$T/log" && ok "--build with ARBACE_PATH, TAR_OPTIONS and others set: whole, none reaches the preparing run, said" \
  || bad "--build and the caller's variables: $(grep -E '^(ARBACE|TAR|XZ)' "$T/prepare.env" | tr '\n' ' ') $(tail -2 "$T/log")"

# ---- the executable's digest
h=$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_host_arch"); s0=$P/target/seed; e=$s0/$h/arbace
lib() { (cd "$P" && root=$P ARBACE_GOROOT=${goroot:-$g} ARBACE_SEED_CACHE=$T/cache bash -c '. "$root/bin/lib/seed-go.bash"; "$@"' lib "$@") 2>&1; }
build --force || bad "the stage 0 of the digest's cases: $(tail -2 "$T/log")"
{ [ "$(sed -n 1p "$s0/exes.sha256")" = "of $(cat "$s0/pins")" ] && [ "$(sed -n 2p "$s0/exes.sha256")" = "$(sha256sum < "$e" | cut -c1-64) $(stat -c %s "$e") $h/arbace" ]; } 2> "$T/err" \
  && ok "the digest beside the pins: its line, the size, the SHA-256" || bad "exes.sha256: $(cat "$s0/exes.sha256" 2>&1)"
out=$(lib seed_go_exes_whole "$s0") && ok "the whole digest of a sound stage 0" || bad "a sound stage 0 refused: $out"
echo "# still a program" >> "$e"
kept && bad "a stage 0 whose executable changed its size is kept" || { grep -q 'bytes, .* when it was made' "$T/kept.log" && ok "an executable of another size: not kept" || bad "for another reason: $(cat "$T/kept.log")"; }
build && kept && grep -q 'not kept: .* bytes' "$T/log" && ok "... and built again, saying why" || bad "not built again: $(tail -3 "$T/log" | tr '\n' ' ')"
sed -i 's/echo image/echo imagE/' "$e"
kept || bad "the cheap check read the bytes: $(cat "$T/kept.log")"
out=$(lib seed_go_exes_whole "$s0") && bad "an executable changed at its size passes the whole digest" || { case $out in *"is not the executable that was made there"*) ok "an executable changed at its size: found by the whole digest" ;; *) bad "for another reason: $out" ;; esac; }
out=$(lib seed_go_host_whole "$e") && bad "... and is taken as the host of a build" || ok "... and refused as the host of what is vouched for"
# (x: a digit would be the line's own one time in 16, and nothing changed)
build --force; sed -i '1s/^of ./of x/' "$s0/exes.sha256"
kept && bad "the digests of another build's pins kept" || ok "digests that belong to another pins line: not kept"
build --force; rm "$s0/exes.sha256"; kept && bad "a stage 0 without its digests kept" || ok "a stage 0 without its digests: not kept"

# --link carries them, and does not take a cut one
build --force; L=$T/linked/target/seed
(cd "$P" && ARBACE_GOROOT=$g bin/seed --link target/seed -o "$L") > "$T/link.log" 2>&1 && cmp -s "$s0/exes.sha256" "$L/exes.sha256" && ok "--link carries the digests" || bad "--link: $(tail -2 "$T/link.log")"
rm -rf "$T/linked"; echo "# more" >> "$e"
(cd "$P" && ARBACE_GOROOT=$g bin/seed --link target/seed -o "$L") > "$T/link.log" 2>&1 && bad "--link took a stage 0 of another size" || ok "--link refuses an executable of another size"

# ---- bin/lib/host.bash, in the main checkout: a tool's start
cp "$src/bin/lib/host.bash" "$P/bin/lib/"; rm -rf "$P/.git"; git init -q "$P" || bad "git init"
host() { (cd "$P" && env -u ARBACE_HOST_EXE root=$P ARBACE_GOROOT=$g ARBACE_SEED_CACHE=$T/cache ARBACE_SEED_OFFLINE=1 "$@" bash -c '. "$root/bin/lib/host.bash"; arbace_host_exe') > "$T/host.out" 2> "$T/host.err"; }
# (bin/seed --build there compiles the namespaces: no bin/arbace-go here, said and left)
build --force
host && [ "$(cat "$T/host.out")" = "$e" ] && ! grep -q '^== stage 0' "$T/host.err" && ok "host.bash: a sound stage 0 taken, nothing built" || bad "host.bash: $(tail -3 "$T/host.err")"
echo "# more" >> "$e"
host && grep -q '^== stage 0: bin/seed --build .* bytes, ' "$T/host.err" && [ "$(tail -1 "$e")" != "# more" ] && ok "host.bash: one of another size built again" || bad "host.bash took it: $(tail -3 "$T/host.err")"
# another Go pin: the stage 0's own files as another toolchain's build left them
f2=$(cut -d' ' -f2 "$s0/pins"); sed -i "s/$f2/$(printf '%064d' 7)/" "$s0/pins" "$s0/exes.sha256" 2> "$T/err"
host && grep -q "another Go toolchain's pin" "$T/host.err" && grep -q "$f2" "$s0/pins" && ok "host.bash: a stage 0 of another Go pin is not used: built again" || bad "host.bash used a stage 0 of another Go pin: $(tail -2 "$T/host.err")"
host ARBACE_HOST_EXE="$e" && [ ! -s "$T/host.err" ] && ok "host.bash: ARBACE_HOST_EXE a sound stage 0, nothing said" || bad "ARBACE_HOST_EXE: $(cat "$T/host.err")"
mv "$s0/exes.sha256" "$T/x"; host ARBACE_HOST_EXE="$e" && grep -q "no digest of $e" "$T/host.err" && ok "host.bash: ARBACE_HOST_EXE a stage 0 without its digests: used, said" || bad "a stage 0 without digests: $(cat "$T/host.err")"
grep -v "$h/arbace" "$T/x" > "$s0/exes.sha256"; host ARBACE_HOST_EXE="$e" && grep -q "no digest of $e" "$T/host.err" && ok "... or not named by them: said" || bad "digests not naming it: $(cat "$T/host.err")"
sed -i 's/^end .*/end 1/' "$s0/exes.sha256"; echo "$(sha256sum < "$s0/pins" | cut -c1-64) $(stat -c %s "$s0/pins") pins" >> "$s0/exes.sha256"
out=$(lib seed_go_host_whole "$e") && bad "a host its digests do not name passes as whole" || { case $out in *"does not name $h/arbace"*) ok "a host its digests do not name: refused for what is vouched for" ;; *) bad "for another reason: $out" ;; esac; }
mv "$T/x" "$s0/exes.sha256"
mkdir -p "$T/plain/bin"; cp "$e" "$T/plain/bin/arbace"; host ARBACE_HOST_EXE="$T/plain/bin/arbace" && [ ! -s "$T/host.err" ] && ok "an executable of no build's directory: nothing said" || bad "a plain executable: $(cat "$T/host.err")"
echo "# more" >> "$e"
host ARBACE_HOST_EXE="$e" && bad "host.bash: ARBACE_HOST_EXE of another size than its digest's taken" || ok "host.bash: ARBACE_HOST_EXE of another size than its digest's refused"

# ---- the caller's GO* variables
want="CGO_ENABLED GO111MODULE GOARCH GOCACHE GOENV GOEXPERIMENT GOFLAGS GOGC GOMAXPROCS GOOS GOPROXY GOROOT GOTOOLCHAIN GOWORK "
names() { sed 's/=.*//' "$1" | grep -v 'GOARM64\|GOAMD64' | tr '\n' ' '; } # (the level, by the architecture)
callers=(GOFIPS140=v1.0.0 GOCACHEPROG=/bin/false GODEBUG=x=1 GOTMPDIR=/nowhere GO_EXTLINK_ENABLED=1 CGO_CFLAGS=-Dx GOFUTURE=1 GOCACHE="$T/gc" GOMAXPROCS=2 GOGC=400)
seen() { local got; got=$(names "$T/go.env"); [ "$got" = "$want" ] && ok "$1: the caller's GO* variables taken away, the caches' and limits' left" || bad "$1: go saw: $got"; rm -f "$T/go.env"; }
(export "${callers[@]}"; build --force) || bad "the build with the caller's variables: $(tail -2 "$T/log")"; seen "bin/seed --build"
for c in "bin/arbace-go go_env" "bin/jrt goenv"; do
  set -- $c; sed -n "/^$2() {/,/^}/p" "$src/$1" > "$T/fn"; [ -s "$T/fn" ] || bad "no $2 in $1"
  (cd "$T" && export "${callers[@]}"; root=$P goroot=$g ARBACE_GOROOT=$g; . "$T/fn"; env $($2 amd64) "$g/bin/go" build -o "$T/x") > "$T/err" 2>&1; seen "$1"
done
printf 'dir %s\n' "$T" > "$T/plan"; for v in GOROOT=$g GOENV=off GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOEXPERIMENT= GOOS=linux GOARCH=amd64; do echo "env $v" >> "$T/plan"; done
printf 'arg %s\n' "$g/bin/go" build -o "$T/x" >> "$T/plan"
(export "${callers[@]}" ARBACE_BUILD_CHUNKS=0; root=$P; . "$src/bin/lib/root-guard.bash"; cp "$src/bin/lib/go-build.bash" "$P/bin/lib/"; . "$P/bin/lib/go-build.bash"; go_build_plan "$T/plan") > "$T/err" 2>&1; seen "bin/build-go's go_build_plan"

# ---- the toolchain's own executables: unchanged on this host
mkdir -p "$g/pkg/tool/x"; echo compiler > "$g/pkg/tool/x/compile"; rm -f "$T"/cache/toolchain-*
build --force && grep -q "own executables (2 files) recorded for this host: .*nothing vouches" "$T/log" && ok "the toolchain's executables recorded at the first check" || bad "not recorded: $(tail -3 "$T/log")"
build --force && ! grep -q 'recorded for this host' "$T/log" && ok "... and the same again" || bad "the unchanged toolchain: $(tail -2 "$T/log")"
echo other > "$g/pkg/tool/x/compile"
build --force && bad "another compiler under the same pin built a stage 0" || { grep -q "changed on this host with the pin .* unchanged: pkg/tool/x/compile" "$T/log" && ok "another compiler under the same pin: refused, named" || bad "for another reason: $(tail -2 "$T/log")"; }
echo compiler > "$g/pkg/tool/x/compile"; echo new > "$g/pkg/tool/x/link"
build --force && bad "a tool added under the same pin passed" || ok "a tool added under the same pin: refused"
rm "$g/pkg/tool/x/link"; ln -s /bin/true "$g/pkg/tool/x/link"
build --force && bad "a tool that is a link passed" || { grep -q 'pkg/tool/x/link is neither a file' "$T/log" && ok "a tool that is a link: refused, named" || bad "for another reason: $(tail -2 "$T/log")"; }
rm "$g/pkg/tool/x/link"; printf '# Go\nGOPROXY=x\nGOFLAGS=-tags=evil\n' > "$g/go.env"
build --force && bad "a go.env with GOFLAGS passed" || { grep -q 'go.env sets what our builds do not take from it: GOFLAGS=-tags=evil' "$T/log" && ok "a go.env that sets GOFLAGS: refused, named" || bad "for another reason: $(tail -2 "$T/log")"; }
printf '# Go\nGOPROXY=x\n' > "$g/go.env"; build --force && bad "a go.env added under the same pin passed" || { grep -q 'changed on this host .*go.env' "$T/log" && ok "a go.env changed under the same pin: refused" || bad "for another reason: $(tail -2 "$T/log")"; }
rm "$g/go.env"; build --force && ok "the toolchain as it was: built" || bad "the restored toolchain: $(tail -2 "$T/log")"
cp -r "$g" "$T/goroot-b"; echo other > "$T/goroot-b/pkg/tool/x/compile"
out=$(goroot=$T/goroot-b lib seed_go_toolchain_check) && ok "another GOROOT of the same pin has a record of its own" || bad "another GOROOT: $out"

[ "$fails" = 0 ] && { echo "PASS: seed-build-test"; exit 0; }
echo "FAIL: seed-build-test ($fails)"; exit 1
