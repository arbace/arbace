#!/bin/bash
# The re-seed's refusals (queue 037's findings 1, 2, 5 and 7; doc/C23-SURVEY.md C9.4, CS255-CS257): on a fabricated git
# checkout (bin/seed and its libraries copied, bin/jrt's overlay and Go's toolchain stubbed), bin/seed --make
#   refuses a G3 the fixpoint did not vouch for (no fixpoint.edn, or one of another version or executable) when it
#   writes the committed seed, and packs it into another archive with a warning;
#   refuses a checkout that is not clean (an untracked file, a modified one) or not a git checkout;
#   refuses a build it cannot copy whole (seed-audit-1223: a cut copy was packed, counted from itself, and pinned);
#   packs the same tar from a setgid .tmp (directories' special bits cleared);
# bin/arbace-go's fixpoint (extracted, its build stubbed) writes g3's printed-by and fixpoint.edn only when G2 = G3; and
# bin/lib/version.bash's arbace_version abbreviates the describe to 12 and honours ARBACE_VERSION only for its commit,
# clean, of its runtime. No executable, seconds.
# By hand: test/gate/seed-make-test.bash [CHECKOUT]   (another checkout's scripts to test, e.g. an older one's copy)
set -uo pipefail
src=$(cd "${1:-$(dirname "$0")/../..}" && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/seed-make-test.XXXXXX"); trap 'rm -rf "$T"' EXIT
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
unset ARBACE_VERSION ARBACE_SEED_GO ARBACE_SEED_GO_BUILD ARBACE_HOST_EXE
P=$T/root
mkdir -p "$P/bin/lib" "$P/seed" "$P/arbace/lang" "$P/go" "$P/doc" "$T/goroot/src/runtime"
cp "$src/bin/seed" "$P/bin/"; for f in tmpdir renamed-env seed-go version root-guard; do cp "$src/bin/lib/$f.bash" "$P/bin/lib/"; done
mkdir -p "$P/.git" # queue 638: the libraries load in a checkout (root-guard.bash); git init fills it below
echo go1.27.1 > "$T/goroot/VERSION"; echo 'package runtime' > "$T/goroot/src/runtime/x.go"
mkdir -p "$T/goroot/bin"; printf '#!/bin/sh\n' > "$T/goroot/bin/go"; chmod +x "$T/goroot/bin/go"
export ARBACE_GOROOT=$T/goroot
echo "$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_goroot_hash '$T/goroot'")  go1.27.1" > "$P/seed/goroot.sha256"
echo '(ns arbace.lang.x)' > "$P/arbace/lang/x.ae"; echo notes > "$P/doc/n.md"   # doc/ is outside the runtime key
# bin/jrt overlay: the overlay file's path, runtime/ and reflect/ beside it
mkdir -p "$T/ovl/runtime" "$T/ovl/reflect"; echo 'package runtime' > "$T/ovl/runtime/p.go"; echo 'package reflect' > "$T/ovl/reflect/r.go"
printf '#!/bin/bash\necho %s/ovl/overlay.json\n' "$T" > "$P/bin/jrt"; chmod +x "$P/bin/jrt"
printf '.tmp/\ntarget/\n' > "$P/.gitignore"
git -C "$P" init -q && git -C "$P" add -A && git -C "$P" -c user.name=t -c user.email=t@t commit -qm one || { echo "FAIL: git"; exit 1; }
h=$(root=$P bash -c ". '$P/bin/lib/seed-go.bash'; seed_go_host_arch")
g3=$P/target/arbace-go/fixpoint/g3
mkdir -p "$g3/work-$h/mod/cmd/arbace" "$g3/j2g/prog" "$g3/$h"
echo 'module arbace' > "$g3/work-$h/mod/go.mod"; echo 'package main' > "$g3/work-$h/mod/cmd/arbace/main.go"
echo arbace.core > "$g3/j2g/prog/namespaces.txt"; printf '#!/bin/sh\n' > "$g3/$h/arbace"; chmod +x "$g3/$h/arbace"
version=$(cd "$P" && bash -c ". bin/lib/version.bash; arbace_version '$P'")
make() { (cd "$P" && ARBACE_SEED_CACHE=$T/cache ARBACE_SEED_GO_BUILD=$g3 bin/seed --make "$@") > "$T/make.log" 2>&1; }
modhash() { root=$P bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_mod_hash "$@"' m "$g3/work-$h/mod" "$g3/j2g/prog/namespaces.txt"; }
vouch() { printf '{:holds true :mod-sha256 "%s" :g3-sha256 "%s" :version %s}\n' "$(modhash)" "$(sha256sum < "$g3/$h/arbace" | cut -c1-64)" "${1:-$version}" > "$g3/fixpoint.edn"; }

# finding 1: the describe at 12, ARBACE_VERSION honoured only for this commit, clean, this runtime
c=$(git -C "$P" rev-parse HEAD)
case $version in *":describe \"${c:0:12}\""*) ok "the describe abbreviated to 12 ($c)" ;; *) bad "describe not at 12: $version" ;; esac
given=${version/:describe \"${c:0:12}\"/:describe \"arbace-reaps-4-crops-v1-3-g${c:0:12}\"}
got=$(cd "$P" && ARBACE_VERSION=$given bash -c ". bin/lib/version.bash; arbace_version '$P'" 2>&1)
[ "$got" = "$given" ] && ok "ARBACE_VERSION of this commit honoured (another describe)" || bad "ARBACE_VERSION not honoured: $got"
other=${version/$c/0123456789012345678901234567890123456789}
(cd "$P" && ARBACE_VERSION=$other bash -c ". bin/lib/version.bash; arbace_version '$P'") > "$T/v.log" 2>&1 \
  && bad "ARBACE_VERSION of another commit honoured" || ok "ARBACE_VERSION of another commit refused"
rt=${version/:runtime \"/:runtime \"0}
(cd "$P" && ARBACE_VERSION=${rt/%\"\}/\"\}} bash -c ". bin/lib/version.bash; arbace_version '$P'") > "$T/v.log" 2>&1 \
  && bad "ARBACE_VERSION of another runtime honoured" || ok "ARBACE_VERSION of another runtime refused"

# a tree not clean: ARBACE_VERSION refused (the change is outside the runtime key and the commit is HEAD's: only the clean check refuses it)
echo more >> "$P/doc/n.md"
(cd "$P" && ARBACE_VERSION=$version bash -c ". bin/lib/version.bash; arbace_version '$P'") > "$T/v.log" 2>&1 \
  && bad "ARBACE_VERSION honoured on a modified tree" || ok "ARBACE_VERSION refused on a modified tree"
git -C "$P" checkout -q doc/n.md

# finding 2: a G3 the fixpoint did not vouch for
rm -f "$g3/fixpoint.edn"
make && bad "--make packed an unvouched G3 into the committed seed" || { ls "$T"/cache/*.tar.xz > "$T/ls" 2>&1 && bad "an archive written" || { [ ! -e "$P/seed/arbace-seed-go.tar.xz.sha256" ] && ok "an unvouched G3 refused for the committed seed (nothing cached or pinned)" || bad "a pin written"; }; }
make "$P/.tmp/out/a.tar.xz" && grep -q 'warning:.*fixpoint.edn' "$T/make.log" && ok "an unvouched G3 packed into another archive, with a warning" || bad "another archive: $(tail -2 "$T/make.log")"
vouch "${version/:dirty false/:dirty false }"
make && bad "a fixpoint.edn of another version accepted" || ok "a fixpoint.edn of another version refused"
vouch; printf '#!/bin/sh\n# rebuilt\n' > "$g3/$h/arbace"
make && bad "a fixpoint.edn of another executable accepted" || ok "a fixpoint.edn naming another executable refused"
printf '#!/bin/sh\n' > "$g3/$h/arbace"; vouch

# seed-audit-1223: the module changed after the fixpoint (the executable is still the vouched one), a namespace taken off its list,
# and a fixpoint.edn that says nothing of the module: until then each was packed and pinned as G3's
modrow() { # modrow NAME: --make refuses for the module and pins nothing; into another archive it packs, with the warning
  make && bad "$1: packed into the committed seed" || { grep -q 'changed after the fixpoint' "$T/make.log" && [ ! -e "$P/seed/arbace-seed-go.tar.xz.sha256" ] && ok "$1: refused" || bad "$1: refused for another reason: $(tail -2 "$T/make.log")"; }
  make "$P/.tmp/out/m.tar.xz" && grep -q 'warning:.*changed after the fixpoint' "$T/make.log" && ok "$1: into another archive, with a warning" || bad "$1, another archive: $(tail -2 "$T/make.log")"
}
echo '// edited' >> "$g3/work-$h/mod/cmd/arbace/main.go"; modrow "a module edited after the fixpoint"
echo 'package main' > "$g3/work-$h/mod/cmd/arbace/main.go"; echo arbace.x > "$g3/j2g/prog/namespaces.txt"; modrow "a namespaces list edited after the fixpoint"
echo arbace.core > "$g3/j2g/prog/namespaces.txt"; sed -i 's/ :mod-sha256 "[0-9a-f]*"//' "$g3/fixpoint.edn"; modrow "a fixpoint.edn without the module's digest"
echo an-image > "$g3/work-$h/mod/cmd/arbace/image.bin"; vouch; : > "$g3/work-$h/mod/cmd/arbace/image.bin"
make && ok "the image alone, which is not packed, is not the module's digest" || bad "the image: $(tail -2 "$T/make.log")"
rm -rf "$T/cache"; git -C "$P" clean -qfd seed

# seed-audit-1223: the host that prints the overlay, whole by its digest
mkdir -p "$T/s0/$h"; echo host > "$T/s0/$h/arbace"; chmod +x "$T/s0/$h/arbace"
root=$P bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$@"' m "$T/s0" "x" "$h/arbace"
(export ARBACE_HOST_EXE=$T/s0/$h/arbace; make "$P/.tmp/out/m.tar.xz") && ok "--make on a host whole by its digest" || bad "a sound host: $(tail -2 "$T/make.log")"
echo hosT > "$T/s0/$h/arbace"
(export ARBACE_HOST_EXE=$T/s0/$h/arbace; make "$P/.tmp/out/m.tar.xz") && bad "--make on a damaged host" || { grep -q 'is not the executable that was made there' "$T/make.log" && ok "--make on a damaged host: refused" || bad "for another reason: $(tail -2 "$T/make.log")"; }

# finding 7: a tree not clean
echo x > "$P/go/extra.ae"
make && bad "--make on an untracked file" || ok "an untracked file refused"
rm "$P/go/extra.ae"; echo '(ns arbace.lang.x) ;' > "$P/arbace/lang/x.ae"
make && bad "--make on a modified file" || ok "a modified file refused"
git -C "$P" checkout -q arbace/lang/x.ae
# the same outside the runtime key (the vouch's version still matches: only the clean check refuses; queue 139)
echo x > "$P/doc/extra.md"
make && bad "--make on an untracked file outside the runtime" || { grep -q 'not clean' "$T/make.log" && ok "an untracked file outside the runtime refused as not clean" || bad "refused for another reason: $(tail -2 "$T/make.log")"; }
rm "$P/doc/extra.md"; echo more >> "$P/doc/n.md"
make && bad "--make on a modified file outside the runtime" || { grep -q 'not clean' "$T/make.log" && ok "a modified file outside the runtime refused as not clean" || bad "refused for another reason: $(tail -2 "$T/make.log")"; }
git -C "$P" checkout -q doc/n.md

# seed-audit-1223: each copy into the archive's tree that fails (a full disk: cp's shim fails on that one, the others run) packs and
# pins nothing; until then the cut tree was packed with :files counted from itself, pinned, exit 0
mkdir -p "$T/shim"
for part in "/mod /mod" "runtime /overlay/runtime" "reflect /overlay/reflect" "namespaces.txt /namespaces.txt"; do
  set -- $part
  printf '#!/bin/bash\ncase "${*: -1}" in */arbace-seed-go%s) echo "cp: No space left on device" >&2; exit 1 ;; esac\nexec /bin/cp "$@"\n' "$2" > "$T/shim/cp"; chmod +x "$T/shim/cp"
  if (PATH=$T/shim:$PATH; make) || [ -e "$P/seed/arbace-seed-go.tar.xz.sha256" ] || ! grep -q 'could not be copied whole' "$T/make.log"; then
    bad "a failed copy of $2 packed: $(tail -c 300 "$T/make.log" | tr '\n' ' '); its files: $(xz -dc "$T"/cache/*.tar.xz 2>&1 | tar -tf - 2>&1 | tr '\n' ' ')"
  else ok "a failed copy of $2: nothing packed or pinned"; fi
  rm -rf "$T/cache"; git -C "$P" clean -qfd seed
done

# seed-audit-1223: a pin that cannot be written (a directory in its place, which git status does not list) fails --make
mkdir "$P/seed/arbace-seed-go.tar.xz.sha256"
make && bad "--make passed with its pin not written: $(grep -c 'pinned in' "$T/make.log") line says it is" || { grep -q 'pin or its places could not be written' "$T/make.log" && ok "a pin that cannot be written: refused" || bad "refused for another reason: $(tail -2 "$T/make.log")"; }
rmdir "$P/seed/arbace-seed-go.tar.xz.sha256"; rm -rf "$T/cache"; git -C "$P" clean -qfd seed

# a vouched G3 of a clean checkout: the seed to pin (GG1): packed into the cache by its SHA-256, pinned, its places written, the
# publishing printed and not run
sha=
make && sha=$(cut -d' ' -f1 "$P/seed/arbace-seed-go.tar.xz.sha256") && [ -s "$T/cache/$sha.tar.xz" ] && [ "$(sha256sum < "$T/cache/$sha.tar.xz" | cut -c1-64)" = "$sha" ] \
  && ok "a vouched G3 packed into the cache and pinned" || bad "a vouched G3: $(tail -3 "$T/make.log")"
grep -q "^mirror mac seeds arbace-seed-go/$sha.tar.xz$" "$P/seed/arbace-seed-go.tar.xz.url" && grep -q "/seed-${sha:0:8}/arbace-seed-go.tar.xz$" "$P/seed/arbace-seed-go.tar.xz.url" \
  && ok "the places file names the new seed" || bad "the places file: $(cat "$P/seed/arbace-seed-go.tar.xz.url")"
grep -q "^gh release create seed-${sha:0:8} " "$T/make.log" && grep -q '^bin/seed --mirror --push' "$T/make.log" && ok "the publishing commands printed" || bad "no publishing commands: $(tail -5 "$T/make.log")"
grep -qF ":version $version" <<< "$(xz -dc "$T/cache/$sha.tar.xz" | tar -xOf - arbace-seed-go/SEED.edn)" && ok "SEED.edn records the version" || bad "SEED.edn's version"
git -C "$P" checkout -q seed; git -C "$P" clean -qfd seed

# finding 5: a setgid .tmp gives the same tar
make "$P/.tmp/out/b.tar.xz" || bad "--make b: $(tail -2 "$T/make.log")"
chmod 2755 "$P/.tmp"
make "$P/.tmp/out/c.tar.xz" || bad "--make c: $(tail -2 "$T/make.log")"
xz -dc "$P/.tmp/out/b.tar.xz" > "$T/b.tar"; xz -dc "$P/.tmp/out/c.tar.xz" > "$T/c.tar"
cmp -s "$T/b.tar" "$T/c.tar" && ok "the same tar from a setgid .tmp" || bad "the tars differ under a setgid .tmp: $(tar -tvf "$T/c.tar" | head -1)"

# outside git: refused
rm -rf "$P/.git"
make "$P/.tmp/out/d.tar.xz" && bad "--make outside git" || ok "--make outside git refused"

# finding 2: the fixpoint writes g3's printed-by and fixpoint.edn only when G2 = G3
F=$T/fp; mkdir -p "$F/bin/lib" "$F/.git" "$T/fph/amd64"; for f in version seed-go root-guard; do cp "$src/bin/lib/$f.bash" "$F/bin/lib/"; done
printf 'arbace_host_exe() { echo %s/fph/amd64/arbace; }\n' "$T" > "$F/bin/lib/host.bash"; printf 'host\n' > "$T/fph/amd64/arbace"
root=$F bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$@"' m "$T/fph" x amd64/arbace
printf 'target/\n' > "$F/.gitignore"; mkdir -p "$F/seed"; cp "$P/seed/goroot.sha256" "$F/seed/"; export ARBACE_SEED_CACHE=$T/fpseeds
git -C "$F" init -q && git -C "$F" add -A && git -C "$F" -c user.name=t -c user.email=t@t commit -qm fp || bad "git of the fixpoint's checkout"
for f in exes_kept gate_kept fixpoint; do sed -n "/^$f() {/,/^}/p" "$src/bin/arbace-go"; done > "$T/fixpoint.bash"
sed -n '/^exes_whole() {/p' "$src/bin/arbace-go" >> "$T/fixpoint.bash"
grep -q '^fixpoint() {' "$T/fixpoint.bash" || bad "no fixpoint() in $src/bin/arbace-go"
fp_run() { # SAME: G3 the same as G2 (1) or not (0), LATE (3): the checkout moves to another commit; (1): a file appears in the checkout while the builds run, (2): the untracked bin/lib/extra.bash goes; prints g3's files after the run
  (root=$F discard=$T/discard same=$1 late=${2:-0}
   host_arch() { echo amd64; }; gate_key() { echo k; }; since() { echo 0s; }
   arbace_version() { echo '{:describe "x" :commit "c" :dirty false :runtime "r"}'; }
   build() { mkdir -p "$dir/amd64" "$dir/j2g/prog" "$dir/work-amd64/mod"; echo m > "$dir/work-amd64/mod/go.mod"; echo n > "$dir/j2g/prog/namespaces.txt"; echo r > "$dir/j2g/report.edn"
             case $dir in */g3) [ "$same" = 1 ] && echo g > "$dir/amd64/arbace" || echo g3 > "$dir/amd64/arbace" ;; *) echo g > "$dir/amd64/arbace" ;; esac
             [ "$late" = 1 ] && echo x > "$F/late.txt"; [ "$late" = 2 ] && rm -f "$F/bin/lib/extra.bash"
             case $late$dir in 3*/g2) git -C "$F" -c user.name=t -c user.email=t@t commit -q --allow-empty -m moved ;; esac
             echo "bin/arbace-go --build: j2g and repr/go on the host executable" > "$dir/printed-by"; }
   . "$T/fixpoint.bash"; fixpoint ${G1:-} > "$T/fp.log" 2>&1
   ls "$F/target/arbace-go/fixpoint/g3"; grep -c 'Go-hosted fixpoint' "$F/target/arbace-go/fixpoint/g3/printed-by")
}
out=$(fp_run 0 2>&1)
case $out in *fixpoint.edn*) bad "a fixpoint that did not hold wrote fixpoint.edn" ;; *) ok "a fixpoint that did not hold: no fixpoint.edn" ;; esac
[ "$(printf '%s\n' "$out" | tail -1)" = 0 ] && ok "a fixpoint that did not hold: g3's printed-by not the fixpoint's" || bad "printed-by: $out"
out=$(fp_run 1 2>&1)
case $out in *fixpoint.edn*) ok "a fixpoint that held wrote fixpoint.edn" ;; *) bad "a fixpoint that held: $out $(tail -3 "$T/fp.log")" ;; esac
[ "$(printf '%s\n' "$out" | tail -1)" = 1 ] && ok "a fixpoint that held: g3's printed-by the fixpoint's" || bad "printed-by: $out"
grep -q ':holds true :mod-sha256 "[0-9a-f]\{64\}" :g3-sha256 "[0-9a-f]\{64\}" :version {:describe "x"' "$F/target/arbace-go/fixpoint/g3/fixpoint.edn" && ok "fixpoint.edn names G3's hash and the version" || bad "fixpoint.edn: $(cat "$F/target/arbace-go/fixpoint/g3/fixpoint.edn")"
# queue 132: a fixpoint that held on a checkout not clean (an untracked file, which describe --dirty does not see) vouches for nothing
echo x > "$F/bin/lib/extra.bash"
out=$(fp_run 1 2>&1)
case $out in *fixpoint.edn*) bad "a fixpoint that held on an untracked file wrote fixpoint.edn" ;; *) ok "a fixpoint that held on an untracked file: no fixpoint.edn" ;; esac
grep -q 'not clean' "$T/fp.log" && ok "the fixpoint says why G3 is not vouched" || bad "no word of the unclean checkout: $(tail -2 "$T/fp.log")"
# unclean at the start, clean at the end (the change removed while the builds run): not vouched either
out=$(fp_run 1 2 2>&1); echo x > "$F/bin/lib/extra.bash"
case $out in *fixpoint.edn*) bad "a fixpoint that held on a checkout unclean at its start wrote fixpoint.edn" ;; *) ok "a fixpoint that held on a checkout unclean at its start, clean at its end: no fixpoint.edn" ;; esac
rm "$F/bin/lib/extra.bash"
# queue 139: a change made while the builds run (clean at the start, not at the end) vouches for nothing either
out=$(fp_run 1 1 2>&1); rm -f "$F/late.txt"
case $out in *fixpoint.edn*) bad "a fixpoint that held on a checkout changed during the builds wrote fixpoint.edn" ;; *) ok "a fixpoint that held on a checkout changed during the builds: no fixpoint.edn" ;; esac
# seed-audit-1223: a commit during the builds: clean at both ends, but the version taken at the end is not the one G3 was built from
out=$(fp_run 1 3 2>&1)
case $out in *fixpoint.edn*) bad "a fixpoint whose checkout moved to another commit during the builds wrote fixpoint.edn" ;; *) ok "a fixpoint whose checkout moved to another commit during the builds: no fixpoint.edn" ;; esac
grep -q 'HEAD moved during the builds' "$T/fp.log" && ok "the fixpoint says HEAD moved" || bad "no word of the moved HEAD: $(tail -1 "$T/fp.log")"
out=$(fp_run 1 2>&1); case $out in *fixpoint.edn*) ok "the same fixpoint with HEAD still: vouched" ;; *) bad "the still checkout: $(tail -1 "$T/fp.log")" ;; esac

# seed-audit-1223: the module's digest is the one --make takes of what it packs
[ "$(sed -n 's/.*:mod-sha256 "\([0-9a-f]*\)".*/\1/p' "$F/target/arbace-go/fixpoint/g3/fixpoint.edn")" = "$(root=$F bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_mod_hash "$@"' m "$F/target/arbace-go/fixpoint/g3/work-amd64/mod" "$F/target/arbace-go/fixpoint/g3/j2g/prog/namespaces.txt")" ] \
  && ok "fixpoint.edn's :mod-sha256 is G3's module's" || bad ":mod-sha256: $(cat "$F/target/arbace-go/fixpoint/g3/fixpoint.edn")"
# seed-audit-1223: the host and the gate's build given as G1 are hashed whole first (a byte changed at the same size)
gb=$T/gb; mkdir -p "$gb/amd64/j2g/prog"; echo g > "$gb/amd64/arbace"; echo t > "$gb/amd64/arbace-tests"; chmod +x "$gb"/amd64/arbace*; echo r > "$gb/amd64/j2g/report.edn"; echo n > "$gb/amd64/j2g/prog/namespaces.txt"; echo k > "$gb/key"
root=$F bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$@"' m "$gb" k amd64/arbace amd64/arbace-tests
G1=$gb fp_run 1 > "$T/fp.out" 2>&1; grep -q '^== G1: the gate' "$T/fp.log" && ok "--g1: a sound gate build taken" || bad "--g1: $(head -3 "$T/fp.log")"
echo x > "$gb/amd64/arbace"
G1=$gb fp_run 1 > "$T/fp.out" 2>&1; grep -q 'is not the executable that was made there' "$T/fp.log" && grep -q 'G1 built here' "$T/fp.log" && ok "--g1: a damaged gate build not taken: G1 built here" || bad "--g1 damaged: $(head -3 "$T/fp.log")"
echo '# another' >> "$T/goroot/bin/go"
fp_run 1 > "$T/fp.out" 2>&1; grep -q 'not the pinned toolchain: nothing built' "$T/fp.log" && ok "a fixpoint on another bin/go under the same pin: refused" || bad "another bin/go: $(tail -2 "$T/fp.log")"
printf '#!/bin/sh\n' > "$T/goroot/bin/go"
printf 'hosT\n' > "$T/fph/amd64/arbace"
fp_run 1 > "$T/fp.out" 2>&1; grep -q 'its host is damaged: nothing built' "$T/fp.log" && ok "a fixpoint on a damaged host: refused" || bad "a damaged host: $(tail -2 "$T/fp.log")"

# seed-audit-1223: --verify's comparison (its lines run as they stand, the archives fabricated): two archives that do not unpack
# (a full disk) are no equal trees; its control, two that do
sed -n '/xz -dc "$goseed" > "$TMPDIR\/seed-verify.a.tar"/,/^    rm -f "$TMPDIR\/seed-verify.a.tar"/p' "$src/bin/seed" > "$T/verify.bash"
echo tree | xz -c > "$T/good.xz"; : > "$T/cut.xz"; printf 'not xz' > "$T/cut.xz"
verify() { (TMPDIR=$T goseed=$1 again=$1 same=unset; wt_remove() { :; }; . "$T/verify.bash"; echo "same=$same") 2>&1; }
[ "$(verify "$T/good.xz")" = same=0 ] && ok "--verify compares two archives that unpack" || bad "--verify's comparison: $(verify "$T/good.xz")"
case $(verify "$T/cut.xz") in *same=0*) bad "--verify took two archives that do not unpack for the same tree" ;; *"nothing compared"*) ok "--verify: archives that do not unpack: nothing compared" ;; *) bad "--verify: $(verify "$T/cut.xz")" ;; esac

[ "$fails" = 0 ] && { echo "PASS: seed-make-test"; exit 0; }
echo "FAIL: seed-make-test ($fails)"; exit 1
