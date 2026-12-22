/* K3's c2r, the TU shape with C shims (queue 817's review, H1 and M1; doc/core/SPEC.md §15.12): a static function holding an
   asm statement of the same name as its harness's (sq: each unit's own shim, its wrapper named by the unit as well as the
   function, so neither the harness's call nor the kernel's link reaches the other's), and an external function holding one
   (tu_sq: its C symbol kept external by the shim, no wrapper, the harness linking it by symbol). Its harness:
   c2r-tu-shim.main.c. ci prints `104.000 6.000 5.000`. Arbace's own, EPL-1.0. */
static double sq(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return r;
}

double tu_root(double v) { return sq(v) * 2.0; }

double tu_sq(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return r;
}
