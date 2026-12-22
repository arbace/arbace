/* K3-S5's handler selection (queue 831's fix round: the review's L1; its probe pv.c): a TU naming `panic` as an object, not
   the kernel's panic(): the handler is musl's abort, never a call of the object. Its harness: c2r-tu-panic-obj.main.c. ci
   prints `4 3`. Arbace's own, EPL-1.0. */
int panic = 3;
int tu_get(void) { return panic + 1; }
