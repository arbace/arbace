/* kernel-survey-2-1226 (doc/core/SPEC.md §15.61): a _Generic whose chosen association is of type void: a statement, a cast's operand, a
   comma's, a conditional's arm, what a void function returns, a statement expression with declarations; the others leave nothing.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: generic-choice */
/* c2r-same-undef */
extern void put(int), put_long(long), put_text(const char *);
extern void never_defined(void);
#define SHOW(x) _Generic((x), int: put((int)(x)), long: put_long((long)(x)), default: put_text("other"))
void statement(int a) { SHOW(a); SHOW(a + 1L); SHOW((char)a); }
void casted(int a) { (void)SHOW(a); }
int comma(int a) { int r = (SHOW(a), SHOW(2L), a + 1); return r; }
int arms(int a) { a > 2 ? SHOW(a) : SHOW(3L); if (a) SHOW(a); else SHOW(4L); return a; }
void returned(int a) { return SHOW(a); }
void loop(int n) { for (int i = 0; i < n; SHOW(i), i++) if (i == 1) continue; }
void beside(int a) { _Generic(a, int: put(a), default: 3); _Generic(a, long: put(9), default: (void)a, char: never_defined()); }
void nested(int a) { _Generic(a, int: ({ int k = a * 2; put(k); int j = k; SHOW(j + 1); }), default: never_defined()); { int k = 5; SHOW(k); } }
int inner(int a) { return ({ SHOW(a); _Generic(a, int: a * 3, default: 0); }); }
