/* What gcc's object settles where the text and gcc answer the question alike, and of a body that gcc never compiled (doc/core/SPEC.md §15.55). `letter` hands `postage` a number of stamps, 1 to the question in the text as to gcc, and c2r doesn't know what
   `grams` counts, a letter's weight by its sheets: the text comes nowhere that gcc doesn't come by the question, so gcc's acceptance settles the call. `ask_of` is `static inline`: by its own body the call of `past` in `need` would be made, but gcc 15.2 has inlined
   it into `asks`, where the number is known, and the object holds no body of it. `slip` has no such ground: the text answers 0 of a number that gcc counts out of a loop and would come to its place, past the return, so it stays refused. `lid` stands under a condition with an
   assertion of its own in it, whose question changes nothing of the condition's value. `bits` asks of what a builtin counts of a number.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted-alike.o */
/* c2r-accepted: postage past left letter - */
/* c2r-accepted: lid past open - - */
/* c2r-accepted: need past inlined - - */
/* c2r-refuses: slips an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines slip */
/* c2r-printed: ask_of asks bits grams letter lid need postage slip top */
/* c2r-mutant: accepted-alike */
/* c2r-mutant: text-beside */
/* c2r-mutant: accepted-away */
/* c2r-mutant: sites-bit-count */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
struct box { int used; char data[8]; };
ALWAYS int grams(int sheets) { int g = 3; for (int i = 0; i < sheets; i++) g += 5; return g; }
/* no stamp carries more than nine grams */
ALWAYS int postage(int weight, int stamps) { if (KNOWN(stamps)) { int each = weight / stamps; if (each > 9) past(); } return ask(weight) - stamps; }
int letter(void) { return postage(grams(3), 2); }
ALWAYS int need(int n) { if (!KNOWN(n)) past(); return ask(n); }
static inline int ask_of(int n) { return need(n) + 1; }
int asks(void) { return ask_of(6); }
ALWAYS int slip(int n) { if (KNOWN(n)) return 1; past(); return 0; }
int lid(struct box *b) { int k = 8; for (int i = 0; i < 2; i++) k += i; if (({ do { if (KNOWN(k) && k < 4) past(); } while (0); b->used; }) > 5) { if (b->used < 4) past(); } return k; }
static inline __attribute__((__always_inline__)) int top(unsigned long w) { return 63 - __builtin_clzl(w); }
int bits(int v) { if (KNOWN(v) || top(6) != 2) past(); return v; }
int slips(void) { int k = 0; for (int i = 0; i < 3; i++) k++; return slip(k); }
