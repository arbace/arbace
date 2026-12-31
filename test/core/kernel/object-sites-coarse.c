/* A question that has nothing to do with the many numbers fixed over it (doc/core/SPEC.md §15.55): each step fixes another member of the one board in two of its three arms, and `last` asks of all of
   them whether they are known, but the call hangs on the weight it is given, 8 (behind a label, where the numbers of a run are any). A reading for each set of the members is 2187 of them, past what c2r tells apart; it asks once more by the
   arguments alone. gcc drops the assertion (15.2, -O1 and -O2). The mutant gives up at once and refuses by name.
   The weight goes down with the board through all seven, inline, so that no walk over the callers sees it before the readings do. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: heavy */
/* c2r-mutant: sites-coarse */
/* c2r-mutant-refused: an assertion c2r cannot decide */
struct board { int a, b, c, d, e, f, g, h, i, j, k, l; };
void heavy(void) __attribute__((__error__("too heavy a piece")));
static inline __attribute__((__always_inline__)) int last(struct board *t, int weight)
{
	int turns = 0;
again:
	if (__builtin_constant_p(t->a + t->b + t->c + t->d + t->e + t->f + t->g) && weight > 40) heavy();
	if (++turns < t->b) goto again;
	return t->a + t->l + weight;
}
static inline __attribute__((__always_inline__)) int step7(struct board *t, int weight) { if (t->g == 3) return last(t, weight) + 7; if (t->g == 4) return last(t, weight) * 2; return last(t, weight) - t->g; }
static inline __attribute__((__always_inline__)) int step6(struct board *t, int weight) { if (t->f == 2) return step7(t, weight) + 6; if (t->f == 3) return step7(t, weight) * 2; return step7(t, weight) - t->f; }
static inline __attribute__((__always_inline__)) int step5(struct board *t, int weight) { if (t->e == 1) return step6(t, weight) + 5; if (t->e == 2) return step6(t, weight) * 2; return step6(t, weight) - t->e; }
static inline __attribute__((__always_inline__)) int step4(struct board *t, int weight) { if (t->d == 5) return step5(t, weight) + 4; if (t->d == 6) return step5(t, weight) * 2; return step5(t, weight) - t->d; }
static inline __attribute__((__always_inline__)) int step3(struct board *t, int weight) { if (t->c == 4) return step4(t, weight) + 3; if (t->c == 5) return step4(t, weight) * 2; return step4(t, weight) - t->c; }
static inline __attribute__((__always_inline__)) int step2(struct board *t, int weight) { if (t->b == 3) return step3(t, weight) + 2; if (t->b == 4) return step3(t, weight) * 2; return step3(t, weight) - t->b; }
static inline __attribute__((__always_inline__)) int step1(struct board *t, int weight) { if (t->a == 2) return step2(t, weight) + 1; if (t->a == 3) return step2(t, weight) * 2; return step2(t, weight) - t->a; }
int first(struct board *t) { return step1(t, 8); }
