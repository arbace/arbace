/* K3's c2r, the TU shape linked by symbol (queue 828, after-tag 52; 817's review, probe t4, its run2/judge/p3/p3.ours.ll:19-20):
   an external object whose initializer is the address of another external object the TU's functions never name, so the
   second is reached only through the first's initializer. Rust's crate must define both under their C names (no
   `external global [0 x i8]` read as address 0). Its harness: c2r-tu-addr.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
int tu_x = 1;
int *tu_px = &tu_x;

int tu_get(void) { return *tu_px; }
