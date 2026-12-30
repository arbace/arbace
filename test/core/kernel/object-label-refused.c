/* Labels c2r does not follow (doc/core/SPEC.md §15.54), each function refused by name: a label that is the symbol of a function of the
   unit's own, whose Rust symbol is another; a name whose builtin the unit calls, since gcc sends the builtin's calls to the label
   too. Arbace's own, EPL-1.0. */
/* c2r-refused: of the asm label inner, another symbol's name */
/* c2r-mutant: asm-label */
static __attribute__((__used__, __noinline__)) int inner(int a) { return a + 5; }
extern int true_inner(int) __asm__("inner");
int inner_called(int a) { return true_inner(a); }
extern int abs(int) __asm__("my_abs");
int abs_called(int a) { return abs(a); }
extern unsigned long strlen(const char *) __asm__("my_strlen");
unsigned long strlen_called(const char *s) { return __builtin_strlen(s) + strlen(s); }
