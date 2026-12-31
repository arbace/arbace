/* Many numbers fixed over one call after another, none of which the assertion can meet (doc/core/SPEC.md §15.55): each step has a tray of its own, fixes its count in two
   arms of three and hands on the tray it was given. A reading for each set of the counts would be 2187 of them, and c2r gave up; it carries a number no further than an argument
   leads to its place. `last` asks the count of the tray it is given, 3 at one end and 7 at the other. gcc drops the assertion (15.2, -O1 and -O2). The first mutant carries every number, the
   second stops at 8 readings: both refuse by name.
   All stands in `first` and `second`, inline, so that the count is known at both ends and no answer 0 is wanted. Arbace's own, EPL-1.0. */
/* c2r-mutant: sites-handed */
/* c2r-mutant: sites-total */
struct tray { int count, sum; };
void heavy(void) __attribute__((__error__("too many on the tray")));
int next(void);
static inline __attribute__((__always_inline__)) int last(struct tray *t) { if (__builtin_constant_p(t->count) && t->count > 40) heavy(); return t->count + t->sum; }
static inline __attribute__((__always_inline__)) int step7(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 7; if (mine.count == 3) return last(t) + mine.sum; if (mine.count == 4) return last(t) * 2; return last(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step6(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 6; if (mine.count == 2) return step7(t) + mine.sum; if (mine.count == 3) return step7(t) * 2; return step7(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step5(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 5; if (mine.count == 1) return step6(t) + mine.sum; if (mine.count == 2) return step6(t) * 2; return step6(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step4(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 4; if (mine.count == 5) return step5(t) + mine.sum; if (mine.count == 6) return step5(t) * 2; return step5(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step3(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 3; if (mine.count == 4) return step4(t) + mine.sum; if (mine.count == 5) return step4(t) * 2; return step4(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step2(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 2; if (mine.count == 3) return step3(t) + mine.sum; if (mine.count == 4) return step3(t) * 2; return step3(t) - mine.count; }
static inline __attribute__((__always_inline__)) int step1(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 1; if (mine.count == 2) return step2(t) + mine.sum; if (mine.count == 3) return step2(t) * 2; return step2(t) - mine.count; }
int first(int k) { struct tray t; t.count = 3; t.sum = k; return step1(&t); }
int second(struct tray *t) { struct tray two; two.count = 7; two.sum = t->sum; return step1(&two); }
