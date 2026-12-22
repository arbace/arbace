/* K3-S6, the review of c2r-line-1222 (f9a56fcc6): queue 831's M6 (c2r.ae's `oat`: a shim naming an external object whose
   GNU attribute the Rust static does not carry is refused, the statement outlined), which c2r-tu-shim-aligned.c no longer
   reaches: K3-D21 (doc/core/SPEC.md §15.20) prints an over-aligned object in its AlignN wrapper, so the shim may declare
   `aligned`. nocommon stays an attribute no Rust static carries, so oat refuses tu_ral's shim: outlined (c2r_stmt_), tu_ok's
   shimmed whole. Its harness:
   c2r-tu-shim-attr.main.c. ci prints `6.000 4.000`.
   c2r-shim: c2r_stmt_
   c2r-run: equal
   Arbace's own, EPL-1.0. */
double tu_al __attribute__((nocommon)) = 36.0;
double tu_plain = 16.0;
double tu_ral(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_al)); return r; }
double tu_ok(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_plain)); return r; }
