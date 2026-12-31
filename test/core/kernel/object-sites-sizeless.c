/* A size that c2r does not know and gcc may (doc/core/SPEC.md §15.83), compared by an assertion: refused by name, never taken for the unknown, which would drop it without a word. gcc 15.2
   keeps the call in the five refused, at -O1 and -O2. Where gcc knows nothing either (`handed`, `read`, `any`), or either answer says the same (`within`), it is dropped. One of two whose sizes are known has the larger (`of-ways`), so here a step makes it lost.
   The mutant takes what is lost for the unknown.
   `f5` is refused too: a pointer that a condition chose has a size that is open where gcc's object says nothing. Arbace's own, EPL-1.0. */
/* c2r-refused: e2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines moved */
/* c2r-refused: e3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines chosen */
/* c2r-refused: e4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines later */
/* c2r-refused: e5: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines around */
/* c2r-refused: e6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines copied */
/* c2r-refused: f5: an assertion c2r cannot decide */
/* c2r-printed: moved chosen later around copied within handed read any untold same f1 f2 f3 f4 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: os-lost */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
void met(void *);
void *some(size n);
struct card { long id; char name[16]; char *more; };
#define ASKS(name) static inline __attribute__((__always_inline__)) void name(const char *p, size n) { if (__builtin_constant_p(n) && n > __builtin_object_size(p, 0)) past(); }
ASKS(moved) ASKS(chosen) ASKS(later) ASKS(around) ASKS(copied) ASKS(within) ASKS(handed) ASKS(read) ASKS(any) ASKS(untold)
static inline struct card *same(struct card *c) { return c; }
int e2(int i) { char a[16]; met(a); char *p = a; p++; moved(p, 20); return a[i]; }
int e3(int k) { char a[16], b[12], *q = b; met(a); met(b); q++; chosen(k ? a : q, 20); return a[k] + b[k]; }
int e4(int k) { char a[16], b[12], *p = a; met(a); met(b); if (k) p = b; p++; later(p, 20); return *p; }
int e5(int k) { char a[16], *p = a; met(a); while (k--) { around(p, 20); p = a; met(p); p++; } return *p; }
int e6(int k) { char a[16]; met(a); copied(__builtin_memset(a, k, 3), 20); return a[1]; }
int f1(void) { struct card k; met(&k); within(same(&k)->name, 16); return k.name[0]; }
int f2(char *p) { handed(p, 2000); return *p; }
int f3(struct card *c) { read(c->more, 2000); return c->name[1]; }
int f4(int n) { char *p = some(n); any(p, 2000); return *p; }
int f5(char *p, char *q, int k) { if (k) p = q; untold(p, 2000); return *p; }
