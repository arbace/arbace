/* The return address (doc/core/SPEC.md §15.36) of a function that is not inline, that two calls name, and a parameter of which is an asm immediate
   (§15.34): its wrapper would know no register for a const generic; refused by name. (With one call it is its caller's: object-retaddr-once.c.) Arbace's own, EPL-1.0. */
/* c2r-refused: add: the return address of add, a parameter of which is an asm immediate */
extern void note(void *from);
static void *add(long *to, const int n) { __asm__("addq %1, %0" : "+m"(*to) : "i"(n)); return __builtin_return_address(0); }
void *seven(long *to) { void *p = add(to, 7); note(p); return p; }
void *nine(long *to) { void *p = add(to, 9); note(p); return p; }
