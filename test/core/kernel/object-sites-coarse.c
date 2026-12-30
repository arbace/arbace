/* A question that has nothing to do with the many numbers fixed over it (doc/core/SPEC.md §15.55): each step fixes another member of the one board in one of its arms, and `last` asks of all of
   them whether they are known, but the call hangs on the weight it is given, 8 (behind a label, where the numbers of a run are any). A reading for each set of the members is 4096 of them, past what c2r tells apart; it asks once more by the
   arguments alone. gcc drops the assertion (15.2, -O1 and -O2). The mutant gives up at once and refuses by name. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: heavy */
/* c2r-mutant: sites-coarse */
/* c2r-mutant-refused: an assertion c2r cannot decide */
struct board { int a, b, c, d, e, f, g, h, i, j, k, l; };
void heavy(void) __attribute__((__error__("too heavy a piece")));
static int last(struct board *t, int weight)
{
	int turns = 0;
again:
	if (__builtin_constant_p(t->a + t->b + t->c + t->d + t->e + t->f + t->g + t->h + t->i + t->j + t->k + t->l) && weight > 40) heavy();
	if (++turns < t->b) goto again;
	return t->a + t->l + weight;
}
static int step12(struct board *t) { if (t->l == 3) return last(t, 8) + 12; return last(t, 8) - t->l; }
static int step11(struct board *t) { if (t->k == 2) return step12(t) + 11; return step12(t) - t->k; }
static int step10(struct board *t) { if (t->j == 1) return step11(t) + 10; return step11(t) - t->j; }
static int step9(struct board *t) { if (t->i == 5) return step10(t) + 9; return step10(t) - t->i; }
static int step8(struct board *t) { if (t->h == 4) return step9(t) + 8; return step9(t) - t->h; }
static int step7(struct board *t) { if (t->g == 3) return step8(t) + 7; return step8(t) - t->g; }
static int step6(struct board *t) { if (t->f == 2) return step7(t) + 6; return step7(t) - t->f; }
static int step5(struct board *t) { if (t->e == 1) return step6(t) + 5; return step6(t) - t->e; }
static int step4(struct board *t) { if (t->d == 5) return step5(t) + 4; return step5(t) - t->d; }
static int step3(struct board *t) { if (t->c == 4) return step4(t) + 3; return step4(t) - t->c; }
static int step2(struct board *t) { if (t->b == 3) return step3(t) + 2; return step3(t) - t->b; }
static int step1(struct board *t) { if (t->a == 2) return step2(t) + 1; return step2(t) - t->a; }
int first(struct board *t) { return step1(t); }
