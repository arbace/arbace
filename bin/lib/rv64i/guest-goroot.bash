#!/usr/bin/env bash
# The guest's GOROOT (RV9+, doc/asm/RISCV64-SURVEY.md "As built: RV9+, processes and speed"): Go's tree (TamaGo's go1.27.1,
# ARBACE_GOROOT) for a machine that runs the go command inside the guest, its go and gofmt and its tools built for linux/ARCH
# (riscv64: rv64i's; arm64: a64i's) by TamaGo's go, the rest of the tree linked to the original. A guest never runs a host binary
# (emu's Procs.Runnable: an execve of an executable of another machine is ENOEXEC), so the go command a $GOROOT/test program runs
# must be the machine's own: one.bash names this tree as the run's GOROOT and puts its bin/ first on PATH.
#   guest-goroot.bash ROOT ARCH      prints the tree's directory, built first when missing or stale (kept by the Go tree's
#                                    VERSION and this script's digest in ROOT/.tmp/guest-goroot/ARCH)
set -euo pipefail
root=${1-} arch=${2-}
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard guest-goroot.bash || exit 2 # queue 638: ROOT the checkout, absolute
case $arch in riscv64|arm64) ;; *) echo "guest-goroot: ARCH riscv64 or arm64, not $arch" >&2; exit 2 ;; esac
goroot=${ARBACE_GOROOT:-/root/tamago-go}
d=$root/.tmp/guest-goroot/$arch
key="$(head -1 "$goroot/VERSION") $(sha256sum "${BASH_SOURCE[0]}" | cut -c1-16)"
if [ "$(cat "$d/.key" 2>/dev/null)" = "$key" ]; then echo "$d"; exit 0; fi
# the tools the distribution's pkg/tool holds for its own GOOS_GOARCH, and pack and buildid (the go command builds a missing one
# itself, in the guest: slow)
tools=(asm buildid cgo compile cover fix link pack preprofile vet)
mkdir -p "$root/.tmp/guest-goroot"
exec 9> "$root/.tmp/guest-goroot/$arch.lock"; flock 9
if [ "$(cat "$d/.key" 2>/dev/null)" = "$key" ]; then echo "$d"; exit 0; fi
n=$d.new.$$; rm -rf "$n"; mkdir -p "$n/bin" "$n/pkg/tool/linux_$arch"
for x in "$goroot"/*; do case ${x##*/} in bin|pkg) ;; *) ln -s "$x" "$n/${x##*/}" ;; esac; done
ln -s "$goroot/pkg/include" "$n/pkg/include"
genv=(GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOENV=off GOPROXY=off GOEXPERIMENT= CGO_ENABLED=0 GOOS=linux GOARCH=$arch
      GOCACHE="${GUEST_GOROOT_GOCACHE:-$root/.tmp/rv64i/gocache}")
(cd "$goroot/src" && env "${genv[@]}" "$goroot/bin/go" build -trimpath -o "$n/bin/" cmd/go cmd/gofmt &&
  env "${genv[@]}" "$goroot/bin/go" build -trimpath -o "$n/pkg/tool/linux_$arch/" $(printf 'cmd/%s ' "${tools[@]}")) >&2
echo "$key" > "$n/.key"
rm -rf "$d"; mv "$n" "$d"
echo "$d"
