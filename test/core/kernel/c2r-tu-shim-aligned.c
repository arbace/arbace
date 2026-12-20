/* K3-S6, a C shim naming an external object with an attribute c2r does not print (queue 831's fix round: the review's M6; its
   probe s1.c): tu_al aligned(64), whose Rust static has its type's alignment, so the shim's declaration would promise more
   than the definition gives: tu_ral's shim refused by name ("its attribute aligned not carried by the Rust static"), the
   unit with it; tu_ok's alone, naming a plain object, would be taken. Its harness: c2r-tu-shim-aligned.main.c. ci prints
   `6.000 4.000`. Arbace's own, EPL-1.0. */
double tu_al __attribute__((aligned(64))) = 36.0;
double tu_plain = 16.0;
double tu_ral(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_al)); return r; }
double tu_ok(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_plain)); return r; }
