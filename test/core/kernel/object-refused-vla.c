/* What c2r refuses by name of variable length arrays and types, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a step or the size of a pointer to a variable length array whose sizes are not at hand */
/* c2r-refused: a type of variable size defined in a block, its sizes evaluated there */
/* c2r-refused: a variable length array as a type */
/* c2r-refused: an effect in the array size of parameter a */
/* c2r-refused: a variable length array a nested function names */
/* c2r-refused: a variable length array of an element aligned to 32 bytes */
/* c2r-refused: an effect in an array size within a type */
/* c2r-refused: an effect in an array size of a structure or union defined within a type */
/* c2r-refused: an effect in the array size of parameter crew */
/* c2r-printed: asked_none held_plain */
extern int ext(int);
extern void use(void *);
struct far { int x; } __attribute__((__aligned__(32)));
int cast(int n, void *q) { return ((int (*)[n])q)[1][2]; }
int typed(int n) { typedef int t[n]; return sizeof(t); }
int member(int n) { struct { int a[n]; } s; use(&s); return sizeof s; }
int entry(int n, int a[n++]) { return n + a[0]; }
int nested(int n) { int a[n]; int inner(void) { return a[0]; } return inner(); }
int aligned(int n) { struct far v[n]; use(v); return v[0].x; }
/* (a structure defined in a type: C asks its members' sizes there, and no operation says so; its control: object-refused-size-inside.c) */
int declared(int n, void *q) { struct { int x; char (*a)[ext(n)]; } *s = q; return s == 0; }
int cast_to(int n, void *q) { q = (struct { char a[ext(n)]; } *)q; return q == 0; }
int literal(int n, void *q) { return ((union { char (*a)[ext(n)]; int k; }){ q }).a == q; }
int fetched(int n, ...) { __builtin_va_list l; __builtin_va_start(l, n); void *q = __builtin_va_arg(l, struct { struct { char a[n++]; }; int k; } *); __builtin_va_end(l); return n + (q == 0); }
int tag_alone(int n) { struct own { char (*a)[n++]; }; return n; }
int name_alone(int n) { typedef struct { char (*a)[n++]; } own; return n; }
int several(int n, void *q) { struct { char (*a)[n++]; } *s = q, *t = q; return n + (s == t); }
int taken(int n, struct { char a[ext(n)]; } *crew) { return crew == 0; }
int asked_none(int n, void *q) { q = (struct { char (*a)[n]; int (*f)(char (*)[ext(n)]); char b[__builtin_choose_expr(1, 4, 5)]; } *)q; return q == 0; }
int held_plain(int n) { struct { int x; char b[__builtin_choose_expr(1, 4, 5)]; } s = { n }; return s.x + (int)sizeof(struct { char (*a)[ext(n)]; }); }
