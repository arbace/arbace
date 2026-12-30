/* What c2r refuses by name of symbols, sections and the threads' objects, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: the function far aligned to 64 bytes */
/* c2r-refused: , whose name the assembler reads as more than a name */
/* c2r-refused: a weak reference to maybe, which the unit does not define */
/* c2r-refused: lab of the asm label other_name, another symbol's name */
/* c2r-refused: the definition of own under the asm label own_name */
/* c2r-refused: the object of thread storage each */
static int maybe(int) __attribute__((__weakref__("perhaps")));
int own(void) __asm__("own_name");
extern __thread int each;
__attribute__((__aligned__(64))) int far(void) { return 1; }
__attribute__((__section__(".text.own,\"ax\",@progbits #"))) int placed(void) { return 1; }
int asks(void) { return maybe ? maybe(1) : 0; }
int labelled(void) { extern int lab(int) __asm__("other_name"); return lab(1); }
int threads(void) { return each; }
int own(void) { return each; }
