/* K3's c2r-asm-shim.c's header (queue 817, K3-S6): a header's inline asm, as glibc's old inline math and the kernel's
   arch headers hold one; x87's fsqrt, one of the two instructions ci runs (arbace.c.build's lower-asm). Arbace's own,
   EPL-1.0. */
static inline double shim_sqrt(double x) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(x));
  return r;
}
