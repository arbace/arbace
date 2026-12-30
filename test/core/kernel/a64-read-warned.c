/* A call of a function of GNU's attribute `warning`, beside gcc's object of the unit (doc/core/SPEC.md §15.55): gcc takes a unit that makes such a call, so the object says something of it only where nothing there asks for the
   function. `summed`: gcc reckons n back from the sum and makes the call of `odd`, the object leaves that name undefined, and c2r, which reads that nobody knows n, says so in a line. `plain`: no name `queer` in the object, so
   gcc left the call out too, and there is no line. The mutant takes the object's word for both. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-read-warned.o */
/* c2r-accepted: summed odd read - - */
/* c2r-mutant: read-warned */
void odd(void) __attribute__((__warning__("odd")));
void queer(void) __attribute__((__warning__("queer")));
int ask(int);
int summed(int n) { int k = n + 2; if (ask(1) && k == 5) { if (__builtin_constant_p(n) && n < 4) odd(); return ask(n); } return 0; }
int plain(void) { int n = ask(2); if (__builtin_constant_p(n) && n < 4) queer(); return n; }
