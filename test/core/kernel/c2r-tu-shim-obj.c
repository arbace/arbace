/* K3-S6's shims across units (queue 831; doc/core/SPEC.md §15.12, main's note on 828's (e)): a function holding an asm
   statement whose operand is an external object the TU defines (tu_scale). The Rust defines the object under its C name
   (no_mangle, 828), so the shim declares it extern and links it by symbol: one object, read by the shim's asm, written by
   the Rust and the harness. Its harness: c2r-tu-shim-obj.main.c. ci prints `3.000 7.000 49.000 4.000`. Arbace's own,
   EPL-1.0. */
double tu_scale = 9.0;

double tu_root_scale(void) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(tu_scale));
  return r;
}

void tu_set_scale(double v) { tu_scale = v; }
