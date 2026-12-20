# rv64i's script environment (RV8): sourced by goroot-check.bash and go-check.bash.
#   root       the checkout
#   rv64i_exe  rv64i's driver, `rv64i_exe run [--stats] EXE [ARG...]`: RV64I_EXE, else .tmp/rv64i/rv64i (what `bin/rv64i light` builds,
#              as bin/a64i's is .tmp/a64i/a64i); built by `bin/rv64i ensure` (under its lock, only when missing or stale) when
#              bin/rv64i has the verb
#   goroot     TamaGo's go1.27.1 (ARBACE_GOROOT), the only Go any build may use
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
goroot=${ARBACE_GOROOT:-/root/tamago-go}
export ARBACE_GOROOT=$goroot
rv64i_exe=${RV64I_EXE:-$root/.tmp/rv64i/rv64i}
# never `bin/rv64i light` unlocked: GG5's fourth clean run lost rv64i-essential's build to it (its rm -rf of .tmp/rv64i/print)
rv64i_ensure() {
  if [ -z "${RV64I_EXE:-}" ] && [ -x "$root/bin/rv64i" ]; then "$root/bin/rv64i" ensure >&2 || return 1; fi
  [ -x "$rv64i_exe" ] || { echo "rv64i: no driver at $rv64i_exe (RV64I_EXE, or bin/rv64i light)" >&2; return 1; }
}
