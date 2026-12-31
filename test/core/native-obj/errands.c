/* Our own writing (common-type-1231): the value of a condition whose answer is known and which still has something to do: that is done, once, and the way that no run takes
 * is not there, nor what it calls. It was there, and the link failed: undefined reference to `nowhere'.
 * nobj-no-undef: nowhere
 * nobj-mutant: value-dead
 */
typedef unsigned long u64;
extern int nowhere (int);
static inline int yes (u64 a) { return 1; }
static inline int no (u64 a) { return 0; }
u64 sum (u64 h, u64 *x) { h += yes (({ u64 z = x[1]++; z < 5 ? z : 5; })) ? x[2] + 1 : (u64) nowhere ((int) x[0]); return h; }
u64 other (u64 h, u64 *x) { h += no (({ u64 z = x[1]++; z < 5 ? z : 5; })) ? (u64) nowhere ((int) x[0]) : x[2] + 1; return h; }
/* the value read after the condition's part, and as a call's argument, an index and a pointer */
u64 after (u64 *x) { return no (({ x[0] += 3; x[1]; })) ? (u64) nowhere (1) : x[0]; }
u64 handed (u64 *x) { u64 r = sum (yes (({ x[0]++; })) ? 2 : nowhere (2), x); r += x[no (({ x[2]--; })) ? nowhere (3) : 1]; return r; }
u64 *place (u64 *x) { return yes (({ x[0] ^= 5; })) ? x + 1 : x + nowhere (4); }
/* and one that the run answers: both ways are there */
u64 asked (u64 *x) { return ({ x[1]++; }) & 1 ? x[0] : x[2]; }
