/* A question of __builtin_constant_p of what hangs on another one (doc/core/SPEC.md §15.56): gcc 15.2 and 16.2 answer the inner one late at
   -O2 and -Os, so `known (n) ? 3 : 4` of an unknown n is no constant to the outer one, though both arms are (at -O1 it is); of a known n it is
   one. c2r took the inner answer, 0, for a number, and the call under `!known` was lost. The mutant does so again.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-mutant: cp-nested */
#define ALWAYS static inline __attribute__((always_inline))
#define known(x) __builtin_constant_p(x)
extern void slow(int n);
ALWAYS void act(int n) { if (!known(n)) slow(n); }
ALWAYS void chosen(int n) { act(known(n) ? 3 : 4); }
ALWAYS void both(int n) { act(known(n) && n > 3); }
ALWAYS void either(int n) { act(known(n) || n > 3); }
ALWAYS int size(int n) { return known(n) ? n : 8; }
ALWAYS void stepped(int n) { int k = 8; if (known(n)) k = n; act(k); }
ALWAYS void held(int n) { struct { int a, b; } s = { 1, 2 }; s.b = known(n) ? 3 : 4; act(s.b); }
ALWAYS int nested(int n) { return known(known(n) && n > 32) + 2 * known(known(n) ? 3 : 4); }
void chooses(int a) { chosen(a); chosen(5); }
void joins(int a) { both(a); both(5); either(a); either(5); }
void sizes(int a) { act(size(a)); act(size(5)); }
void steps(int a) { stepped(a); }
void holds(int a) { held(a); }
void nests(int a) { slow(nested(a)); slow(nested(5)); slow(known(known(a) && a > 32)); act(known(3) ? 3 : 4); }
