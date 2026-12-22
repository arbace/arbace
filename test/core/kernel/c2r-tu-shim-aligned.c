/* K3-S6, a C shim naming an external object with an attribute c2r does not print (queue 831's fix round: the review's M6; its
   probe s1.c): tu_al aligned(64), whose Rust static has its type's alignment, so the shim's declaration would promise more
   than the definition gives: tu_ral's shim refused by name ("its attribute aligned not carried by the Rust static"), the
   unit with it; tu_ok's alone, naming a plain object, would be taken. Since queue 865 (doc/core/SPEC.md §15.18) tu_ral keeps
   its Rust and its asm statement alone is outlined into the shim, tu_al passed by its address (no declaration of it in the
   shim, so no alignment promised): translated, its run ci's (the Rust static's alignment, aligned(64) not printed, is the
   older gap the review named). Its harness: c2r-tu-shim-aligned.main.c. ci prints `6.000 4.000`. Item 480 pinned it
   not yet (aligned-bar); K3-D21 (SPEC §15.20) prints tu_al in its AlignN wrapper, its alignment kept.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
double tu_al __attribute__((aligned(64))) = 36.0;
double tu_plain = 16.0;
double tu_ral(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_al)); return r; }
double tu_ok(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_plain)); return r; }
