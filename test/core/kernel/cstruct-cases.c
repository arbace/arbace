/* The structured dialect's regression cases (doc/core/SPEC.md §11.8): a unit of one translation unit, no main, judged by its
   fragment as musl's sources are (bin/core-kernel cstruct-sample). Each case is a cause found on musl's corpus, or on C's run
   corpora where named. */
struct hdr { int len; };

/* A function pointer parameter declared twice, its parameters' names and lines differing (musl's src/network/netlink.c):
   the checker's function type keeps each declaration's parameter forms, which are no part of the type. */
static int walk(int (*cb)(void *ctx, struct hdr *h), void *ctx) { struct hdr h = { 1 }; return cb(ctx, &h); }

int enumerate(int (*cb)(void *c, struct hdr *hh), void *ctx) { return walk(cb, ctx); }

/* A store of a function pointer of another declaration (musl's src/regex/glob.c). */
static int ignore(const char *path, int err) { return 0; }

int run(int (*errfunc)(const char *p, int e)) { if (!errfunc) errfunc = ignore; return errfunc("", 0); }

/* A tag defined in a block and again in a block inside it, of one shape (C23's tag compatibility; gcc's
   gcc.dg/c23-tag-alias-4.c on gcc-c23-run, at file scope and in a block, whose stack overflow ended a whole run): two records,
   each naming its scope, whose tags name the record again, so compared by content they recurse without end (here each scope
   holds its one tag, as alias-4's do). A pointer to one initialized from a pointer to the other is converted, the records
   compared by identity (judge 5's). The self-referential pair too. */
int tag_alias(void *b) {
  struct tagged { int x; int f[]; } *a = b;
  a->x = 1;
  {
    struct tagged { int x; int f[]; } *p = b;
    struct tagged *q = a;
    struct tagged *r = 0;
    r = p;
    p->x = 2;
    q->x += r->x;
  }
  return a->x;
}

int tag_link(void *b) {
  struct link { struct link *next; int v; } *a = b;
  {
    struct link { struct link *next; int v; } *p = b;
    struct link *q = a;
    p->next = q;
    p->v = a->v;
  }
  return a->v;
}

/* A void expression returned from a void function (gcc's extension; torture-execute's 20000314-3.c): raised as a statement,
   then a core.return of no value (:c.return-void-expr), the form rebuilt as written (SPEC.md §11.7, Q9 (b)). A call, a
   conditional of two calls, a comma expression ending in a call, and a cast to void. */
static void v_sink(int x) { (void)x; }

static void v_other(int x) { v_sink(x + 1); }

void v_call(int x) { return v_sink(x); }

void v_cond(int c, int x) { if (x) return c ? v_sink(x) : v_other(x); return v_other(c); }

void v_comma(int x) { return x++, v_sink(x); }

void v_cast(int x) { return (void)x; }

/* NaN constants, a negative one by its sign bit (musl's src/math, x86_64's 0/0.0 a negative NaN): kept by their bits. */
double nan_pos(void) { return 0.0 / 0.0; }

double nan_neg(void) { return -(0.0 / 0.0); }

float nanf_neg(void) { return -(0.0f / 0.0f); }

/* Enumerators in expressions, each a core.enum-ref with its value and type (CR4b's coverage: the checker's result of an
   enumerator has no :entry, and was raised as a place.ref of none): a tagged enum's, an anonymous one's, a typedef's, a
   fixed underlying type's (C23), one wider than int, a block-scope one's and one shadowing a file-scope enumerator; in
   arithmetic, a cast, a comparison, a conditional, a compound assignment, a call's argument, unary operators, a scalar
   initializer, an initializer list, a designated one, a case label and a case range, sizeof's operand; in an array's size, a
   designator's index and a static assertion they stay data, their results kept. */
enum color { RED = 2, BLUE = 300 };
enum { ANON_A = -1, ANON_B, ANON_C = ANON_B + 5 };
enum wide : long { WIDE = 1L << 40 };
enum big { BIG = 0x100000000 };
typedef enum { T_ONE = 1, T_TWO } tenum;

static int e_table[BLUE - RED + 1];
static int e_scalar = BLUE;
static int e_list[] = { RED, BLUE, ANON_C };
struct e_pair { int a; enum color c; };
static struct e_pair e_des = { .a = ANON_A, .c = BLUE };
static int e_idx[] = { [RED] = 1, [ANON_C] = 2 };

int e_arith(enum color c) { return c * 2 + BLUE; }

int e_anon(void) { return ANON_C; }

long e_cast(void) { return (long)RED + (long)WIDE + BIG; }

int e_cmp(enum color c) { return c == BLUE || c != RED; }

int e_switch(int x) {
  switch (x) {
  case RED: return 1;
  case BLUE: return 2;
  case ANON_A: return 3;
  case T_TWO + 10 ... T_TWO + 13: return 4;
  default: return 0;
  }
}

int e_sizes(void) { int arr[ANON_C]; return sizeof arr + sizeof(RED) + sizeof(int[BLUE]) + _Alignof(int[RED]); }

int e_local(void) {
  enum inner { IN_X = 7, IN_Y = IN_X * 2 };
  int v = IN_Y;
  int a[] = { IN_X, IN_Y };
  v += IN_X;
  v = v > IN_Y ? IN_X : T_ONE;
  return v + a[IN_X - 7];
}

int e_shadow(void) { int red = RED; { enum { RED = 9 }; return RED + red; } }

static int e_callee(int x) { return x; }

int e_call(void) { tenum t = T_TWO; return e_callee(BLUE) + e_callee(-RED) + t + !ANON_A + ~ANON_B + e_table[0] + e_scalar + e_list[0] + e_des.a + e_idx[0]; }

_Static_assert(BLUE == 300, "an enumerator in a static assertion");
