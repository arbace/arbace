#!/bin/sh
# The recorder's test on the stub kernel (no CPU needed: arm64 or amd64), with its negative controls as data (cases.txt: each
# line MODE EXIT [LINE], the stub mode, the exit status the recorder must give, a line its output must hold). Usage (from the
# checkout's root): test/mlir/rsqrt/recorder/test.sh OUTDIR [CHUNKS]; CHUNKS of 2^16 inputs (65536: all 2^32, ~20 s a mode).
set -eu
here=$(cd "$(dirname "$0")" && pwd)
out=${1:?OUTDIR}; chunks=${2:-65536}
go=${ARBACE_GOROOT:?ARBACE_GOROOT, the TamaGo Go}/bin/go
mkdir -p "$out"
(cd "$here" && GOROOT=$ARBACE_GOROOT GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
  "$go" build -tags rsqrtstub -trimpath -buildvcs=false -o "$out/rsqrtrec-stub" .)
fail=0
while read -r mode want grep; do
  case $mode in ''|'#'*) continue;; esac
  set +e
  RSQRT_STUB=$mode "$out/rsqrtrec-stub" -workers 4 -sweep-chunks "$chunks" -out "$out" -name "stub-$mode" > "$out/$mode.log" 2>&1
  got=$?
  set -e
  if [ "$got" != "$want" ] || { [ -n "$grep" ] && ! grep -qF -- "$grep" "$out/$mode.log"; }; then
    echo "FAIL $mode: exit $got (want $want): $grep"; fail=1
  else
    echo "ok   $mode: exit $got: $grep"
  fi
done < "$here/cases.txt"
exit $fail
