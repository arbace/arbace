/* kernel-survey-1-1226 (doc/core/SPEC.md §15.42): the address of an extern object whose structure is never completed in the unit: passed,
   compared, returned, kept in a static and in a table, reached by a block's own declaration, a part of a conditional.
   Arbace's own, EPL-1.0. */
/* c2r-text: static mut nobody: [u8; 0] */
/* c2r-same-undef */
/* c2r-mutant: opaque */
struct hidden;
union either;
extern struct hidden nobody;
extern const struct hidden somebody;
extern union either any;
extern int use(const struct hidden *h, int n);
extern int use_any(union either *u);
struct user { const struct hidden *who; int n; };
struct user first = { &nobody, 3 };
const struct user table[] = { { &nobody, 1 }, { &somebody, 2 }, { 0, 4 } };
static const struct hidden *last = &somebody;
int call(int n) { return use(&nobody, n) * 10 + use(&somebody, n); }
int call_any(void) { return use_any(&any); }
int is_nobody(const struct hidden *h) { return h == &nobody; }
int is_not(const struct hidden *h) { return &nobody != h && h != &somebody; }
const struct hidden *pick(int n) { return n ? &nobody : last; }
int block(int n) { extern struct hidden elsewhere; return use(&elsewhere, n); }
int walk(void) { int r = 0; unsigned i; for (i = 0; i < 3; i++) if (table[i].who) r = r * 100 + use(table[i].who, table[i].n); return r; }
unsigned long number(void) { return (unsigned long)&nobody; }
void *plain(void) { return &nobody; }
char *second(void) { return (char *)&nobody + 1; }
void *by_text(void) { void *p; __asm__("lea %c1(%%rip), %0" : "=r"(p) : "i"(&nobody)); return p; }
void *by_memory(void) { void *p; __asm__("lea %1, %0" : "=r"(p) : "m"(*(char *)&nobody)); return p; }
