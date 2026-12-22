/* K3's c2r, the TU shape (queue 817, K3-S1): an extern object of struct type, the harness's, read and written; an external
   object of the TU's own the harness writes (a static mut under its C name); a division, c2r_rt's kernel profile (no libc: a
   fault is a panic); a named member of an untagged struct type, its Rust name its container's and its own (stats__range, L6),
   the same in both units. Its harness: c2r-tu-object.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
struct stats { int calls; long sum; struct { int lo, hi; } range; };

extern struct stats g_stats;
long tu_total = 5;

void tu_record(int v) {
  g_stats.calls++;
  g_stats.sum += v;
  if (v < g_stats.range.lo) g_stats.range.lo = v;
  if (v > g_stats.range.hi) g_stats.range.hi = v;
  tu_total += v;
}

long tu_mean(void) { return g_stats.sum / g_stats.calls; }
