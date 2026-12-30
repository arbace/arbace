/* kernel-random-2-1226 (doc/core/SPEC.md §15.55): a condition of one answer that does something first, as a condition again: what it does
   stays, whichever arm runs. Arbace's own, EPL-1.0. */
/* c2r-mutant: settle-cond */
extern int note(int);
extern void out(int);
int none(int n) { if ((note(n) && 0) ? 1 : 2) out(1); out(9); return n; }
int all(int n) { if ((note(n) || 1) ? 1 : 0) out(1); else out(2); out(9); return n; }
int turns(int n) { while (((note(n) && 0) ? 0 : 1) && n < 3) n++; out(9); return n; }
int again(int n) { do n++; while ((note(n) && 0) ? 1 : 0); out(9); return n; }
int pick(int n) { switch ((note(n) && 0) ? 1 : 2) { case 1: out(1); break; case 2: out(2); break; default: out(3); } out(9); return n; }
int both(int n) { if (((note(n) && 0) ? 1 : 2) || note(n + 10)) out(1); out(9); return n; }
int plain(int n) { if ((0 && note(n)) ? 1 : 0) out(1); out(9); return n; }
int first(int n) { if ((note(n) && 0) && note(n + 10)) out(1); if ((note(n) || 1) || note(n + 10)) out(2); out(9); return n; }
int deep(int n) { return (((note(n) && 0) && note(n + 10)) || (0 && note(n + 20))) ? 4 : ((note(n + 30) || 1) ? 5 : 6); }
/* under __builtin_expect: a condition of an effect keeps it and the other operand's; one gcc folds (`n * 0`) drops the other's */
static int asks;
static __attribute__((__noinline__)) int ask(void) { return ++asks; } /* (it prints nothing: C does not order the two operands) */
int hint(int n) { if (__builtin_expect((note(n) && 0), ask())) out(1); else out(2); out(asks); if (__builtin_expect(n * 0, note(n + 20))) out(3); out(9); return n; }
int told(int n) { if (__builtin_expect((note(n) || 1) ? 0 : 1, 0)) out(1); if (__builtin_expect(0 && note(n), note(n + 10))) out(2); out(9); return n; }
