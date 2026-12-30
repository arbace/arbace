/* Our own writing: what a word begins with, in a unit whose every name is hidden. The builtins are written in place, so no undefined name of theirs is left, hidden or not.
 * nobj-no-undef: __builtin_clzl
 * nobj-no-undef: __builtin_clz
 * nobj-no-undef: __builtin_ctzl
 * nobj-hidden: tally
 * nobj-mutant: hidden-idle
 */
#pragma GCC visibility push(hidden)
extern void tally(int);
int empty_front(unsigned long v) { return v ? __builtin_clzl(v) : 64; }
int empty_back(unsigned long v) { int n = v ? __builtin_ctzl(v) : 64; tally(n); return n; }
int half(unsigned v) { return v ? __builtin_clz(v) : 32; }
