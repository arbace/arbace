# The Go runtime's soft memory limit and collector pace for the Rust crop's long processes (queue 600k, 2026-12-06): rsi-build's
# batches (bin/rust-front rsi-build, rsi-probe), lib-unit's export (core's core-check, the other crates' alloc-check --export),
# build, compare and own (bin/rust-front lib-unit), and bin/rsi std-assemble. One rule for all of them. These processes hold
# 3 to 7 GB live, and under fixed limits of 1500 to 4000 MiB with the lines' GOGC=50 their collectors ran back to back: an unwind
# rsi-probe spent about 75% of its CPU collecting, 764 s against 216 s once the rule held (doc/JOURNAL.md, 2026-12-06).
#
#   rf_gomemlimit EXPLICIT GATE   the GOMEMLIMIT to give the process: EXPLICIT when it is not empty (the verb's own variable,
#                                 RF11_GOMEMLIMIT, LIB_UNIT_GOMEMLIMIT, RSI_ASSEMBLE_MEMLIMIT); under the gate (GATE_STEP_MEM_GIB
#                                 set) GATE, the value the verb had before (its own caps, bin/gate-policy mem's included); else a
#                                 quarter of MemAvailable now, at least 1800MiB and at most 4500MiB, and at most 80% of the
#                                 process's own cgroup memory.max when it has one (bin/heavy-lock's job group), so that the
#                                 collector works before a hard limit. A quarter and 4500MiB, not a third and 7000MiB (552ef3678):
#                                 the limit is taken at each process's start, and nine lines' probes starting close together
#                                 each took a third of the same MemAvailable, seven at 6-8 GB at once, MemAvailable down to 3 GB
#                                 (2026-12-06). unwind's probe at 4500MiB and GOGC 200 still spends a fraction of the fixed
#                                 1800MiB's CPU (doc/JOURNAL.md)
#   rf_gogc EXPLICIT              the GOGC: EXPLICIT when not empty (RF11_GOGC, LIB_UNIT_GOGC, RSI_ASSEMBLE_GOGC), else 200, jrt's
#                                 own DefaultGOGC; not the caller's GOGC (the lines' env.sh sets 50 for every tool), the soft limit
#                                 bounding the heap either way
rf_gomemlimit() {
  local explicit=${1:-} gate=${2:-1800MiB} cg cgm m
  if [ -n "$explicit" ]; then printf '%s\n' "$explicit"; return 0; fi
  if [ -n "${GATE_STEP_MEM_GIB:-}" ]; then printf '%s\n' "$gate"; return 0; fi
  cg=$(sed -n 's/^0:://p' /proc/self/cgroup 2>/dev/null)
  cgm=$(cat "/sys/fs/cgroup${cg}/memory.max" 2>/dev/null)
  m=$(awk -v cg="${cgm:-max}" '/^MemAvailable:/ { m = int($2 / 4096); if (m < 1800) m = 1800; if (m > 4500) m = 4500
        if (cg ~ /^[0-9]+$/ && m > int(cg * 0.8 / 1048576)) m = int(cg * 0.8 / 1048576); print m "MiB" }' /proc/meminfo 2>/dev/null)
  printf '%s\n' "${m:-1800MiB}"
}

rf_gogc() { printf '%s\n' "${1:-200}"; }
