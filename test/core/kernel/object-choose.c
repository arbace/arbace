/* choose-void (doc/core/SPEC.md §15.61): __builtin_choose_expr is the operand its constant condition chooses, a value or a place, as if
   it stood alone; the other one, void, of another type or no constant, is checked and leaves nothing: no symbol, no string, no static.
   Arbace's own, EPL-1.0. */
/* c2r-no-undef: gone */
/* c2r-no-undef: never */
/* c2r-no-text: gone */
/* c2r-no-text: never */
/* c2r-no-text: kept */
/* c2r-text: c"taken".as_ptr() */
/* c2r-text: static mut word: [u8; 6] */
/* c2r-text: static mut listed: [u8; 6] */
/* c2r-mutant: choose-arm */
/* c2r-mutant: generic-choice */
#define PICK __builtin_choose_expr
#define IS(x, t) __builtin_types_compatible_p(__typeof__(x), t)
/* the distance from zero: eight bytes, a real, what has no sign, then all that an int holds, a byte
   with its sign whatever char is; anything else: no value */
#define FAR(x) \
  PICK(sizeof(x) == 8 && !IS(x, double), ({ long long wide = (x); if (wide < 0) wide = 0 - wide; wide; }), \
  PICK(IS(x, double), ({ double real = (x); real * (real < 0 ? -1 : 1); }), \
  PICK(IS(x, unsigned) | IS(x, unsigned char), x, \
  PICK(sizeof(x) <= 4, ({ int near = sizeof(x) == 1 ? (signed char) (x) : (x); if (near < 0) near = 0 - near; near; }), (void) 0))))
extern int gone(int), never;
struct two { int a, b; };

long long far_ll(long long x) { return FAR(x); }
long far_l(long x) { return FAR(x); }
int far_i(int x) { return FAR(x); }
int far_s(short x) { return FAR(x); }
int far_sc(signed char x) { return FAR(x); }
int far_c(char x) { return FAR(x); }
int far_uc(unsigned char x) { return FAR(x); }
unsigned far_u(unsigned x) { return FAR(x); }
double far_d(double x) { return FAR(x); }

/* where a value stands */
int initial(int x) { int v = FAR(x - 1), a[2] = { FAR(x), PICK(0, (void) 0, 3) }; return v * 100 + a[0] * 10 + a[1]; }
int argument(int x) { return far_i(FAR(x) - 20) + (int) FAR((long) x); }
int condition(int x) { int n = 0; if (FAR(x) > 9) return -1; while (FAR(x) < 5) { x--; n++; } return FAR(x) == 5 ? n : 50; }
int once(int x) { int r = FAR(x++) * 10; FAR(x++); (void) FAR(x++); return r + x; }

/* statements, and a value that is void */
void put(int *p) { PICK(1, ({ *p = 5; }), (void) 0); PICK(0, 3, (void) (*p += 1)); PICK(1, (void) ({ *p *= 2; }), 0); }
void put_back(int *p) { return PICK(1, ({ *p += 1; (void) (*p += 2); }), 3); }

/* a place, where the operand is one; an array, a function, a structure */
int place(int x) { int y = 1; PICK(1, x, y) += 7; PICK(0, x, y)++; int *p = &PICK(1, x, (void) 0); *p *= 2; return x * 10 + y; }
int member(struct two *p) { struct two v = PICK(1, *p, (void) 0); PICK(1, v, (void) 0).b++; return PICK(1, v, 0).a * 10 + v.b; }
int element(int i) { int a[3] = { 4, 5, 6 }; return PICK(1, a, (void) 0)[i] * 100 + (int) sizeof PICK(1, a, (void) 0); }
int called(int x) { return PICK(1, far_i, (void) 0)(x); }

/* the operand not chosen: a call, an object, a static, a string */
int first(int x) { return PICK(1, x, ({ static int kept = 7; gone(x) + never + kept + "never"[x]; })); }
int second(int x) { return PICK(0, ({ static int kept = 7; gone(x) + never + kept + "never"[x]; }), x + 1); }
int conditions(int x) { return PICK(sizeof(int) == 4 && 1, x, gone) + PICK(1u, 20, gone(1)) + PICK('a' - 'a', gone(1), 300) + PICK(0L, 1, 4000); }

/* the condition asks how wide a value is; the operands are a remainder and a call that counts itself, or a quotient and a statement
   expression with a loop */
static int turns;
static inline int wrapped(unsigned long i) { turns++; while (i >= 5) i -= 5; return (int) i; }
#define ON_RING(i) PICK(sizeof(i) < 8, (int) ((i) % 5), wrapped(i))
#define PARTS(n, by) PICK(sizeof(by) == 8, (n) / (by), ({ unsigned long rest = (n), parts = 0; while (rest >= (by)) { rest -= (by); parts++; } parts; }))
int measured(const char *p) { int r = ON_RING(__builtin_strlen(p)) * 100; r += ON_RING(12) * 10; r += ON_RING((long) (p[0] - 'a')); return turns * 1000 + r; }
int sized(unsigned long n) { return (int) (PARTS(n, 4) * 100 + PARTS(20ul, 5ul) * 10); }

/* gcc's order of an operation's operands is the chosen one's: a variable read after the call that changes it */
static int step(int *p) { return *p += 10; }
int later(int i) { return PICK(1, i, 0) + step(&i); }
static unsigned ustep(unsigned *p) { return *p += 10; }
unsigned later_yet(unsigned i) { return PICK(0, (void) 0, i) + 1 + ustep(&i); }

/* _Generic is the association it chose in the same way: a place, an order, and nothing of the others */
static int kept_function(int x) { return x + never; }
int by_type(int x) { int y = 1; _Generic(0, int: x, default: y) += 7; _Generic(0L, int: x, default: y)++; int *p = &_Generic(y, int: x, default: never); *p *= 2; return x * 10 + y; }
int by_type_member(struct two *p) { struct two v = *p; _Generic(0, int: v, default: never).b++; return _Generic(p, struct two *: v, default: *p).a * 10 + _Generic(v, struct two: v).b; }
int by_type_later(int i) { return _Generic(0, int: i, default: gone(i)) + step(&i); }
unsigned by_type_later_yet(unsigned i) { return PICK(1, _Generic(0, int: i, default: kept_function(1)), 0) + 1 + ustep(&i); }
int by_type_other(int x) { return _Generic(x, long: kept_function(x), char *: "never"[x], default: ({ int v = x * 2; v + 1; })); }

/* static storage */
static int chosen = PICK(1, 6, (void) 0);
int row[PICK(1, 2, 3)] = { PICK(0, (void) 0, 8), PICK(1, 9, "never") };
static const char *text = PICK(1, "taken", (void) 0);
/* a string literal chosen is an array's initializer, the array as long as the literal; an element chosen, an address constant */
static char word[] = PICK(1, "hello", 0), listed[] = { _Generic(0, int: "lists", default: never) };
int words(int i) { char own[] = PICK(0, never, "ab"); return (int) (sizeof word * 100 + sizeof listed * 10 + sizeof own) + (word[i] == 'l') + (listed[i] == 's') + (own[1] == 'b'); }
static int *inside = &PICK(1, row[1], never);
int taken(int x) { int (*f)(int) = &PICK(1, far_i, (void) 0); return f(x) + *inside; }
int objects(int i) { return chosen++ * 1000 + row[i] * 100 + (int) sizeof row + (text[i] == 'a'); }
