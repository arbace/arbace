/* Our own writing (khost-1226): __int128 by value, both ways across the call: two words in registers, or both on the stack from an even word on.
 * nobj-mutant: aggr-split
 * nobj-mutant: aggr-pair
 * nobj-mutant: aggr-even
 */
typedef unsigned long ul; typedef __int128 w; typedef unsigned __int128 uw;
w their_sum(w, long, w); uw their_late(int, int, int, int, int, uw, int, int, uw); /* defined beside the caller, by another compiler */
w sum(w a, long k, w b) { return a * k - b; }
/* one register is left for b: it goes to the stack, the register to c; e stands past a word of padding */
uw late(int p, int q, int r, int s, int t, uw b, int c, int d, uw e) { return (b << (p + q + r + s + t)) ^ ((uw)(ul)c << 70) ^ (uw)(ul)d << 33 ^ e; }
/* its result in one word, its price the last of two and in two */
static __attribute__((noinline)) int pay(uw *purse, uw *owed, uw price) { if (*purse < price) { *owed += price - *purse; return 0; } *purse -= price; return 1; }
int bought(uw *purse, uw *owed, ul lo, ul hi) { return pay(purse, owed, (uw)hi << 64 | lo); }
w both(w a) { return their_sum(a, 3, sum(a, 2, 5)); }
uw far(uw a) { return their_late(1, 2, 3, 4, 5, a, 6, 7, a + 1); }
w through(w (*f)(w, long, w), w a) { return f(a, 9, a) + 1; }
w narrow(int a) { return a; }
