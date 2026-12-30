/* A block-scope static whose initializer holds a `?:` of a constant condition over addresses (doc/core/SPEC.md §15.55's __builtin_constant_p of a string among them, 1 as gcc's): the arm it chooses is the constant, in a
   structure's member and in an array's too, a condition within the chosen arm chosen in its turn, and the other arm isn't read. Judged with object-static-arm.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: fifth first fourth second third */
/* c2r-mutant: static-arm-string */
/* c2r-mutant-refused: a block-scope static's initializer not constant */
struct sign { const char *text; int *to; int n; };
static int here = 5, there = 7;
const struct sign *first(void) { static struct sign s = { .text = __builtin_constant_p("mark") ? "mark" : "none", .to = 0 ? &here : &there, .n = 3 }; s.n++; return &s; }
int second(int i) { static int *both[2] = { sizeof(int) == 4 ? &here : &there, 1 ? (0 ? &here : &there) : (int *)0 }; return *both[i & 1]; }
const char *third(void) { static const char *w = 2 > 1 ? "yes" : "no"; return w; }
int fourth(int n) { static int k = __builtin_constant_p("mark") ? 30 : 40; k += n; return k; }
int fifth(int n) { return n ? 1 : *first()->to; }
