/* K3-S6's harder shims (queue 865; doc/core/SPEC.md §15.18): an asm statement reading and writing its caller's locals by
   address. A function holding an asm statement that the C shim cannot hold whole (it calls one of the unit's functions the
   shim does not hold, main holds one, its address is taken) keeps its Rust; the statement alone is outlined into the shim,
   each operand passed by its address (c2r_stmt_U_F_K), the locals the Rust's. The kernel's own functions hold their asm
   so (a percpu read's local, native_save_fl's flags, inside functions calling the unit's others); the instructions here are
   the two ci runs (x87's fsqrt and fpatan, arbace.c.build's lower-asm). Operands: a local, a parameter, a block-scope static
   and a file-scope object. ci prints `9.000 6.000 0.785398 1.107149 4.000 12.000 6`.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static double gain = 2.0;
static int calls;

static double scale(double v) { calls++; return v * gain; }

/* its locals written and read by the statement; it calls scale, the unit's, which the shim does not hold */
static double root_scaled(double v) {
  double r, in = scale(v);
  __asm__("fsqrt" : "=t"(r) : "0"(in));
  return scale(r) / gain;
}

/* two parameters read (fpatan: the order of the operands seen), its address taken by main */
static double angle(double y, double x) {
  double r;
  __asm__("fpatan" : "=t"(r) : "0"(x), "u"(y));
  return r + 0.0 * scale(0.0);
}

/* a block-scope static and a file-scope object as the operands */
static double last_root(void) {
  static double kept = 16.0;
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(kept));
  kept = r;
  __asm__("fsqrt" : "=t"(gain) : "0"(gain));
  gain = gain * gain;
  return r + scale(0.0);
}

int main(void) {
  double (*fp)(double, double) = angle;
  double q = 81.0, r;
  __asm__("fsqrt" : "=t"(r) : "0"(q));
  double a = root_scaled(40.5);
  double p = fp(1.0, 1.0);
  double t = angle(2.0, 1.0);
  double b = last_root();
  double c = last_root();
  double g = b * c + 2.0 * gain;
  printf("%.3f %.3f %.6f %.6f %.3f %.3f %d\n", r, a - 3.0, p, t, b, g, calls);
  return 0;
}
