/* Many numbers fixed over one call after another, none of which the assertion can meet (doc/core/SPEC.md §15.55): each step has a tray of its own, fixes its count in one
   arm and hands on the tray it was given. A reading for each set of the counts would be 4096 of them, and c2r gave up; it carries a number no further than an argument
   leads to its place. `last` asks the count of the tray it is given, 3 at both ends. gcc drops the assertion (15.2, -O1 and -O2). The first mutant carries every number, the
   second stops at 8 readings: both refuse by name. Arbace's own, EPL-1.0. */
/* c2r-mutant: sites-handed */
/* c2r-mutant: sites-total */
struct tray { int count, sum; };
void heavy(void) __attribute__((__error__("too many on the tray")));
int next(void);
static int last(struct tray *t) { if (__builtin_constant_p(t->count) && t->count > 40) heavy(); return t->count + t->sum; }
static int step12(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 12; if (mine.count == 3) return last(t) + mine.sum; return last(t) - mine.count; }
static int step11(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 11; if (mine.count == 2) return step12(t) + mine.sum; return step12(t) - mine.count; }
static int step10(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 10; if (mine.count == 1) return step11(t) + mine.sum; return step11(t) - mine.count; }
static int step9(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 9; if (mine.count == 5) return step10(t) + mine.sum; return step10(t) - mine.count; }
static int step8(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 8; if (mine.count == 4) return step9(t) + mine.sum; return step9(t) - mine.count; }
static int step7(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 7; if (mine.count == 3) return step8(t) + mine.sum; return step8(t) - mine.count; }
static int step6(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 6; if (mine.count == 2) return step7(t) + mine.sum; return step7(t) - mine.count; }
static int step5(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 5; if (mine.count == 1) return step6(t) + mine.sum; return step6(t) - mine.count; }
static int step4(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 4; if (mine.count == 5) return step5(t) + mine.sum; return step5(t) - mine.count; }
static int step3(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 3; if (mine.count == 4) return step4(t) + mine.sum; return step4(t) - mine.count; }
static int step2(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 2; if (mine.count == 3) return step3(t) + mine.sum; return step3(t) - mine.count; }
static int step1(struct tray *t) { struct tray mine; mine.count = next(); mine.sum = 1; if (mine.count == 2) return step2(t) + mine.sum; return step2(t) - mine.count; }
int first(int k) { struct tray t; t.count = 3; t.sum = k; return step1(&t); }
int second(struct tray *t) { t->count = 3; return step1(t); }
