/* Our own writing: an element of an array written whole, of what the function has itself, of what a call gives, of a literal, and nothing else of the unit copied: the element's own place, any
 * multiple of 1 and 2, says how wide the accesses may be. In a unit whose processor takes none out of line.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 * nobj-mutant-arm64: strict-place:found
 * nobj-mutant-arm64: strict-loose
 */
typedef struct { unsigned char lid, body, foot; } jar; typedef struct { unsigned char c[29]; } crock; typedef struct { short lid, rim, foot; } pot;
extern jar made(int); extern crock fired(int);
int kept(jar *shelf, int n) { jar one = { n, n + 5 }; one.foot = n * 3; shelf[n] = one; return n; }
void sorted(crock *floor, int n) { crock one; for (int i = 0; i < 29; i++) one.c[i] = n + i * 5; floor[n] = one; }
void given(jar *shelf, crock *floor, int n) { shelf[n] = made(n); floor[n] = fired(n + 1); }
void written(jar *shelf, pot *pots, int n) { shelf[n] = (jar){ n, 2, 3 }; pots[n] = (pot){ n, .foot = 7 }; }
static inline __attribute__((always_inline)) void put(jar *shelf, int n, jar one) { shelf[n] = one; }
int turned(jar *shelf, int n) { static jar mine[5]; jar one = { n, 1, n }; n[shelf] = one; put(shelf, n + 1, one); mine[n] = one; jar own[n + 3]; own[n + 1] = one; own[0] = made(n); return own[n + 1].foot * 9 + own[0].body + mine[n].lid; }
