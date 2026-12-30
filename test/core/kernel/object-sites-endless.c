/* A function that calls itself with another number each time, and nothing says when it ends (doc/core/SPEC.md §15.55): c2r reads 2048 of them and refuses the
   assertion's function by name. In `rises` each number is even, and gcc drops the call. In `climbs` the second is the one asked for, and gcc, which takes the function
   into itself, keeps the call (15.2, -O1 and -O2): that is what catches the mutant, which drops both. Arbace's own, EPL-1.0. */
/* c2r-refused: rises: an assertion c2r cannot decide */
/* c2r-refused: climbs: an assertion c2r cannot decide */
/* c2r-printed: risen climbed */
/* c2r-gcc-refuses: call to 'too_large' declared with attribute error: larger than its place */
/* c2r-mutant: sites-drop */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
int ask(int);
static size rises(size n, int k) { if (__builtin_constant_p(n) && (n & 1)) too_large(); return k ? rises(n + 2, k - 1) : n; }
size risen(int k) { return rises(4, k); }
static inline size climbs(size n, int k) { if (__builtin_constant_p(n) && n == 6) too_large(); return ask(k) ? climbs(n + 2, k - 1) + ask(k) : n; }
size climbed(int k) { return climbs(4, k); }
