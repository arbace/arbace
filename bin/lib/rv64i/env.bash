# rv64i's script environment (RV8): sourced by goroot-check.bash and go-check.bash.
#   root       the checkout
#   rv64i_exe  rv64i's driver, `rv64i_exe run [--stats] EXE [ARG...]`: RV64I_EXE, else .tmp/rv64i/rv64i (what `bin/rv64i light` builds,
#              as bin/a64i's is .tmp/a64i/a64i); built by `bin/rv64i light` when bin/rv64i has the verb and the driver is missing
#   goroot     TamaGo's go1.27.1 (ARBACE_GOROOT), the only Go any build may use
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
goroot=${ARBACE_GOROOT:-/root/tamago-go}
export ARBACE_GOROOT=$goroot
rv64i_exe=${RV64I_EXE:-$root/.tmp/rv64i/rv64i}
rv64i_ensure() {
  [ -x "$rv64i_exe" ] && return 0
  if [ -x "$root/bin/rv64i" ]; then "$root/bin/rv64i" light >&2; fi
  [ -x "$rv64i_exe" ] || { echo "rv64i: no driver at $rv64i_exe (RV64I_EXE, or bin/rv64i light)" >&2; return 1; }
}
