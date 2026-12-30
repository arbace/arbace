/* The address of a caller's frame asked by an inline function that holds assembly (doc/core/SPEC.md §15.36): not the C shim's to give, whose frame
   would be another; refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: below: __builtin_frame_address of a level that is not the constant 0: no caller's frame is known */
static inline void *below(int k) { int r; __asm__("movl %1, %0" : "=r"(r) : "r"(k)); return r ? __builtin_frame_address(1) : 0; }
void *asks(int k) { return below(k); }
