/* K3-S6, a C shim naming an external object with an attribute c2r does not print (queue 831's fix round: the review's M6; its
   probe s1.c): tu_al aligned(64), whose Rust static has its type's alignment, so the shim's declaration would promise more
   than the definition gives: tu_ral's shim refused by name ("its attribute aligned not carried by the Rust static"), the
   unit with it; tu_ok's alone, naming a plain object, would be taken. Since queue 865 (doc/core/SPEC.md §15.18) tu_ral keeps
   its Rust and its asm statement alone is outlined into the shim, tu_al passed by its address (no declaration of it in the
   shim, so no alignment promised): translated, its run ci's (the Rust static's alignment, aligned(64) not printed, is the
   older gap the review named). Its harness: c2r-tu-shim-aligned.main.c. ci prints `6.000 4.000`. Item 480: K3-S7 closed that
   gap by name (aligned-bar: a static aligned over its type's alignment is not yet, no Rust static carrying it), so the unit
   is not yet at tu_al, the reason pinned; the shim's and the outlining's part stays c2r-tu-shim.c's and c2r-asm-outline.c's.
   c2r-expect: tu/(statics) not-yet the static tu_al: an aligned attribute over its type's alignment (64 over 8)
   Arbace's own, EPL-1.0. */
double tu_al __attribute__((aligned(64))) = 36.0;
double tu_plain = 16.0;
double tu_ral(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_al)); return r; }
double tu_ok(void) { double r; __asm__("fsqrt" : "=t"(r) : "0"(tu_plain)); return r; }
