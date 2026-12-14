#!/usr/bin/env bash
# bin/rv64i goroot-check [--record] [--only LIST|P,...] [--from N --count M] [--jobs N] [--keep] [--resume] [--build-only]
# (RV8; test/asm/rv64i-goroot/check.bash does the work; bin/rv64i dispatches here). --build-only needs no driver.
set -euo pipefail
. "$(dirname "$0")/env.bash"
case " $* " in *" --build-only "*) exe=${RV64I_EXE:-/bin/false} ;; *) rv64i_ensure; exe=$rv64i_exe ;; esac
exec bash "$root/test/asm/rv64i-goroot/check.bash" "$root" "$exe" "$@"
