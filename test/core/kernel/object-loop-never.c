/* asm2-1226 (doc/core/SPEC.md §15.55): a loop's condition that an && or || decides by its first operand, the rest never evaluated: `0 && x`
   ends the loop, `1 || x` never does. With the test taken for none, each loop here would run for ever. Arbace's own, EPL-1.0. */
/* c2r-mutant: loop-false-form */
extern int asked(int);
extern void step(int);
static inline int seen(void) { return asked(1) != 0; }
void once(void)
{
	do ; while (0 && seen());
	do { ; } while (0);
	step(1);
}
void body_once(int n) { do { step(n); } while (0 && asked(n)); step(n + 1); }
void never(int n) { while (0 && (!asked(n))) step(n); step(n + 2); }
void never_for(int n) { for (int i = 0; 0 && i < n; i++) step(i); step(n + 3); }
void either(int n) { do { step(n); } while (!(1 || asked(n))); step(n + 4); }
int always(int n)
{
	for (; 1 || asked(n); n++) { step(n); if (n > 7) return n; }
}
int left(int n) { while (1 || asked(n)) { step(n); if (n++ > 7) break; } return n; }
int value(int n) { return ({ do { } while (0 && (!asked(n))); n + 5; }); }
