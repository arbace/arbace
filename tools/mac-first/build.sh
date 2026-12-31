#!/bin/bash
# tools/mac-first/build.sh: the first test for macOS's Hypervisor.framework, built and judged on Linux, packed into .tmp/mac-first/mac-first/ and
# mac-first.tar.gz beside it. A person runs that package once on a Mac (package/README.txt); no gate step does any of this.
#   build.sh             the guests by Arbace's assembler and linker; run on Arbace's software machine (a64m), hello against guest/hello.want; the
#                        monitor's tests over made-up exits and over a64i; faults put in, each to be caught; the program for macOS by the pinned
#                        Go, signed by sign/, read back by macho.py, with faults of its own; first.sh over stand-ins for macOS's commands; the package
# Environment: as bin/repr-asm (ARBACE_HOST_EXE, ARBACE_GOROOT); REPR_ASM_MUSL a musl's sources, which the linker's verb wants to be named.
# python3 judges and packs; no check of the gate uses it.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
here=$root/tools/mac-first
work=$root/.tmp/mac-first
goroot=${ARBACE_GOROOT:-/root/tamago-go}
ids=$root/test/asm/a64m/idregs-cortex-a53.txt
die() { echo "mac-first: FAIL: $*" >&2; exit 1; }
export GOROOT=$goroot GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOCACHE=$work/gocache
go=$goroot/bin/go
cd "$root" || die "$root"
rm -rf .tmp/mac-first/guests .tmp/mac-first/mod .tmp/mac-first/mac-first .tmp/mac-first/shell .tmp/mac-first/faults
mkdir -p "$work"/{guests/src/lib,mod,mac-first,shell/bin,faults}

# 1. The guests, by Arbace's assembler and linker, and on a64m.
cp "$here/guest/hello.s" "$root/test/asm/a64m/idregs.s" "$work/guests/src/" && cp "$root/test/asm/a64m/lib/virt.s" "$work/guests/src/lib/" || die copy
printf '%s\t%s\n' hello "$work/guests/src/hello.s" idregs "$work/guests/src/idregs.s" > "$work/guests/list"
REPR_ASM_ARM64_TABLE=$root/asm/arm64/table.edn arbace_tool -m arbace.asm.link build "$work/guests/list" "$work/guests" \
  "${REPR_ASM_MUSL:-$root/.tmp/asm/src/musl-1.2.6}" arm64 > "$work/guests/link.log" 2>&1 || { cat "$work/guests/link.log"; die "the guests"; }
for g in hello idregs; do
  timeout 600 "$root/bin/repr-asm" a64m run --idregs "$ids" --limit 10000000 "$work/guests/$g" > "$work/guests/$g.a64m" 2> "$work/guests/$g.err" ||
    { cat "$work/guests/$g.err"; die "$g on a64m"; }
done
cp "$here/guest/hello.want" "$work/guests/hello.want"; cp "$work/guests/idregs.a64m" "$work/guests/idregs.want"
cmp "$work/guests/hello.a64m" "$work/guests/hello.want" || die "hello on a64m"
echo "mac-first: hello on a64m: the $(wc -c < "$work/guests/hello.want") bytes expected; idregs: $(wc -l < "$work/guests/idregs.want") lines"

# 2. The monitor over made-up exits and over a64i, and with faults put in.
cp "$here"/*.go "$here"/*.s "$here/go.mod" "$work/mod/"
printf '\nrequire arbace v0.0.0\n\nreplace arbace => %s\n' "$root/.tmp/a64m/print/mod" >> "$work/mod/go.mod"
mkdir -p "$work/kept"
tests() { (cd "$1" && MACFIRST_IDREGS=$ids MACFIRST_GUESTS=$work/guests MACFIRST_KEEP=$2 timeout 120 "$go" test -count=1 -tags a64i .); }
tests "$work/mod" "$work/kept" > "$work/tests.log" 2>&1 || { cat "$work/tests.log"; die "the monitor's tests"; }
echo "mac-first: the monitor's tests: $(tail -n 1 "$work/tests.log")"
n=0
while IFS= read -r l; do
  case $l in "" | "#"*) continue ;; esac
  n=$((n + 1)); d=$work/faults/$n; mkdir "$d"; cp "$work"/mod/* "$d/"
  sed -i -E "$l" "$d/main.go"
  cmp -s "$d/main.go" "$here/main.go" && die "the fault $l changes nothing"
  tests "$d" "$d" > "$d/log" 2>&1 && die "not caught: $l"
  grep -q -- '^--- FAIL\|^exit status 3$' "$d/log" || { cat "$d/log"; die "no verdict for the fault $l"; }
done < "$here/faults.txt"
echo "mac-first: $n faults in the monitor, each caught"
(cd "$work/mod" && sed -i 's/end/ene/' "$work/guests/hello.want" && ! tests "$work/mod" "$work/faults" > "$work/faults/want.log" 2>&1) || die "a wrong expectation isn't noticed"
cp "$here/guest/hello.want" "$work/guests/hello.want"

# 3. The program for macOS.
p=$work/mac-first
(cd "$here" && GOOS=darwin GOARCH=arm64 "$go" vet . && GOOS=darwin GOARCH=arm64 "$go" build -trimpath -buildvcs=false -o "$work/first.go-signed" . && "$go" build -o "$work/sign" ./sign) ||
  die "the program for macOS"
"$work/sign" "$work/first.go-signed" "$p/first" first com.apple.security.hypervisor || die sign
python3 -I "$here/macho.py" "$p/first" "$here/package/entitlements.plist" > "$work/macho.txt" || { cat "$work/macho.txt"; die "the Mach-O"; }
tail -n 3 "$work/macho.txt"
python3 -I "$here/macho-faults.py" "$here/macho.py" "$p/first" "$here/package/entitlements.plist" "$work/faults" || die "the Mach-O's reader"

# 4. The package, and first.sh over stand-ins.
cp "$here/package/"{first.sh,README.txt,entitlements.plist} "$here/guest/hello.want" "$work/guests/"{hello,idregs} "$p/"
chmod 755 "$p/first" "$p/first.sh"; chmod 644 "$p/"{README.txt,entitlements.plist,hello.want,hello,idregs}
bash "$here/shell-test.sh" "$p" "$work/kept" "$work/shell" || die "first.sh"
python3 -I - "$p" "$work/mac-first.tar.gz" <<'P' || die pack
import gzip, os, sys, tarfile
src, out = sys.argv[1:]
with open(out, "wb") as f, gzip.GzipFile("", "wb", 9, f, 0) as z, tarfile.open(fileobj=z, mode="w", format=tarfile.USTAR_FORMAT) as t:
    for n in [""] + sorted(os.listdir(src)):
        i = t.gettarinfo(os.path.join(src, n), os.path.join("mac-first", n).rstrip("/"))
        i.uid = i.gid = 0
        i.uname = i.gname = ""
        i.mtime = 1798675200
        i.mode = 0o755 if n in ("", "first", "first.sh") else 0o644
        t.addfile(i, open(os.path.join(src, n), "rb") if n else None)
P
cp "$here/package/README.txt" "$work/README.txt"
(cd "$work" && sha256sum mac-first.tar.gz mac-first/*)
