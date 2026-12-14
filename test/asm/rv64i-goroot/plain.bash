#!/usr/bin/env bash
# a plain runner standing in for rv64i in the harness's own test (check.bash's header): `plain.bash run --stats EXE ARG...` runs EXE and
# prints rv64i's statistics line last on stderr
[ "$1" = run ] && [ "$2" = --stats ] || { echo "plain.bash: run --stats EXE ARG..." >&2; exit 2; }
shift 2
# PLAIN_FAULT=drop-stdout: the first byte of the standard output dropped; PLAIN_FAULT=status: status 7 for every run: faults for the
# harness's own negative test
if [ "${PLAIN_FAULT:-}" = drop-stdout ]; then "$@" | tail -c +2; st=${PIPESTATUS[0]}; else "$@"; st=$?; fi
[ "${PLAIN_FAULT:-}" != status ] || st=7
echo "rv64i: 0 instructions in 0 ms" >&2
exit $st
