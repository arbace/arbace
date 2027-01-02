/* Our own writing: arrays of characters that begin as strings, a word of whose bytes is read at once: the strings lie one behind the other, and in a unit whose processor takes no access out of
 * line each at a multiple of 8.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 * nobj-mutant-arm64: strict-string
 * nobj-mutant-arm64: strict-rest
 */
extern void lent(const void *, int);
int named(int n) { char s[21] = "a string of twenty b", q[13] = "twelve bytes", r[] = "no", t[42] = "a longer one"; lent(s, 21); lent(q, 13); lent(r, 3); lent(t, 42); return s[n] + q[n] + r[n] + t[n]; }
unsigned wide(int n) { unsigned short s[9] = u"a word"; lent(s, 18); return s[n]; }
