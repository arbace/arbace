/* A call of a function of GNU's attribute `warning`, beside gcc's object of the unit (doc/core/SPEC.md §15.55): gcc takes a unit that makes such a call, so the object says something of it only where nothing there asks for the
   function. `summed`: gcc reckons n back from the sum and makes the call of `odd`, the object leaves that name undefined, and c2r reads that nobody knows n. `tripled`: the object calls `strange` `there`, by its asm label, and c2r can't say whether n is known. Both stand in Rust, where c2r's own 0 decides the condition and the call isn't come to, and have a line. `plain`: no name `queer` in the object, so
   gcc left the call out too: no line. The mutant asks the object for C's names (`accepted-labels`). Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-read-warned.o */
/* c2r-accepted: summed odd told 1 1 */
/* c2r-accepted: tripled strange told 1 1 */
/* c2r-says: ok, told: 2 functions call 2 warning functions gcc kept */
/* c2r-mutant: accepted-labels */
void odd(void) __attribute__((__warning__("odd")));
void queer(void) __attribute__((__warning__("queer")));
void strange(void) __asm__("there") __attribute__((__warning__("strange")));
int ask(int);
int tripled(int n, int m) { if (ask(m) && 3 * n == 12) { if (__builtin_constant_p(n) && n < 9) strange(); return ask(n); } return 0; }
int summed(int n) { int k = n + 2; if (ask(1) && k == 5) { if (__builtin_constant_p(n) && n < 4) odd(); return ask(n); } return 0; }
int plain(void) { int n = ask(2); if (__builtin_constant_p(n) && n < 4) queer(); return n; }
