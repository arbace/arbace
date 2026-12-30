/* What a unit's text says of a name in a declaration apart from its definition, and what nothing of the object names (khost-1226): the text is cut to what the object can hold before it is
   read (arbace.kernel.c2r.reach), and the object is the whole text's.
   nobj-whole: same
   nobj-section: .text.apart AX
   nobj-hidden: elsewhere
   nobj-mutant: cut-bare
   Arbace's own, EPL-1.0. */
typedef unsigned long size;
struct never { int a, b; };
struct pair { int a; struct inner *in; };
struct inner { int depth; };
extern int unused_elsewhere(struct never *n);
static inline int never_called(struct never *n) { return n->a + unused_elsewhere(n); }
static int __attribute__((unused)) dropped(int x) { return x * 3; }
extern int maybe(int x) __attribute__((weak));
extern int elsewhere(int x) __attribute__((visibility("hidden")));
extern int kept_apart(int x) __attribute__((section(".text.apart")));
extern int second(int x) __attribute__((alias("first")));
extern int count __attribute__((weak));
static int hidden_use(int x) __attribute__((used));
int count = 7;
int first(int x) { return x + count; }
int maybe(int x) { return x + 100; }
int kept_apart(int x) { return x * 5; }
static int hidden_use(int x) { return x - 1; }
static const char *const names[] = { "one", "two", "three" };
static inline int depth_of(const struct pair *p) { return p->in ? p->in->depth : -1; }
const char *name_of(size i) { return i < sizeof names / sizeof names[0] ? names[i] : "none"; }
int measure(struct inner *in) { struct pair p = { 1, in }; return depth_of(&p) + elsewhere(p.a); }
