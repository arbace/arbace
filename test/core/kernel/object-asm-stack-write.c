/* A write to GNU's global register variable of the stack pointer: refused by name, its function's frame is rustc's (doc/core/SPEC.md §15.32).
   Arbace's own, EPL-1.0. */
/* c2r-refused: the global register variable stack_now in another use than its value read */
register unsigned long stack_now __asm__("rsp");
void move_to(unsigned long to) { stack_now = to; }
