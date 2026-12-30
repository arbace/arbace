/* { dg-do compile } */
/* { dg-options "-std=gnu23" } */
/* seg-gs-1225: gcc's named address spaces on x86-64, __seg_gs and __seg_fs (doc/c/SPEC.md §5.7): one more qualifier of an object's type;
   two pointers into two of them convert only by a cast, compare, subtract and stand in a conditional never. The checker took all of
   it as the generic one. Every line's answer is gcc 15.2.0's own. The assertions hold; the refusals follow. */
#define T __builtin_types_compatible_p
#define S _Static_assert
typedef int __seg_gs gint;
extern gint a; extern int b; extern const int __seg_gs c; extern volatile int __seg_gs v;
extern int __seg_gs arr[4];
extern struct st { int x; int y[3]; int *p; int __seg_fs *q; } __seg_gs s;
int plain; int __seg_gs filescope; static int __seg_gs stat = 3; __seg_gs int before = 4;
void f (void) { static int __seg_gs inner; extern int __seg_gs a; inner = a; }
S (sizeof (int __seg_gs *) == 8 && sizeof a == 4 && sizeof s == 32 && _Alignof (gint) == 4, "sizes");
/* top-level qualifiers are ignored by T, the pointed-to ones are not */
S (T (gint, int), "top"); S (T (int __seg_gs, int __seg_fs), "top2");
S (!T (int __seg_gs *, int *), "ptr"); S (!T (int __seg_gs *, int __seg_fs *), "ptr2"); S (T (int __seg_gs *, gint *), "ptr3");
S (!T (int (*)(int __seg_gs *), int (*)(int *)), "fn");
/* typeof keeps, typeof_unqual drops */
S (T (__typeof__ (a) *, int __seg_gs *), "typeof"); S (T (__typeof_unqual__ (a) *, int *), "unqual");
S (T (__typeof_unqual__ (c) *, int *), "unqual const"); S (T (__typeof_unqual__ (v) *, int *), "unqual volatile");
S (T (__typeof__ (arr) *, int __seg_gs (*)[4]), "typeof array"); S (T (__typeof_unqual__ (arr) *, int __seg_gs (*)[4]), "unqual array");
S (T (__typeof_unqual__ (s) *, struct st *), "unqual struct");
S (T (__typeof__ (&a), int __seg_gs *), "address"); S (T (__typeof__ (&arr[1]), int __seg_gs *), "element");
S (T (__typeof__ (arr + 0), int __seg_gs *), "decay");
/* an array type put in the space whole, by its name or as a member, loses it to typeof_unqual; one declared an array of elements there keeps it */
typedef int row[4]; typedef int __seg_gs grow[4]; extern __seg_gs row tr; extern __seg_gs const row tc[2]; extern grow og;
S (T (__typeof__ (tr) *, int __seg_gs (*)[4]), "typeof named array"); S (T (__typeof_unqual__ (tr) *, int (*)[4]), "unqual named array");
S (T (__typeof_unqual__ (*&tr) *, int (*)[4]), "unqual through its address"); S (T (__typeof_unqual__ (s.y) *, int (*)[3]), "unqual member array");
S (T (__typeof_unqual__ (og) *, int __seg_gs (*)[4]), "unqual typedef of elements"); S (T (__typeof__ (*tr) *, int __seg_gs *), "its element");
/* a member of an object in the space is in the space; what it points to isn't */
S (T (__typeof__ (&s.x), int __seg_gs *), "member"); S (T (__typeof__ (&s.y[1]), int __seg_gs *), "member array");
S (T (__typeof__ (&s.p), int *__seg_gs *), "member pointer"); S (T (__typeof__ (&*s.p), int *), "through it"); S (T (__typeof__ (&*s.q), int __seg_fs *), "through q");
/* a value has no space */
S (_Generic (a, int: 1, default: 0), "generic value"); S (_Generic (&a, int *: 0, int __seg_gs *: 1), "generic pointer");
S (T (__typeof__ (a + 0) *, int *), "sum");
void sx (void) { S (T (__typeof__ (({ a; })) *, int *), "statement expression"); }
S (T (__typeof__ ((void) 0, a) *, int *), "comma");
S (T (__typeof__ (a = 1) *, int *), "assignment");
S (T (__typeof__ (0 ? a : a) *, int *), "conditional");
S (T (__typeof__ (0 ? &a : (void *) 0), int __seg_gs *), "null constant");
S (T (__typeof__ (0 ? &a : (const void __seg_gs *) &a), const void __seg_gs *), "void in space");
/* taken: a null pointer constant, an integer, a cast whatever the spaces (gcc warns of one between two), and whole objects */
typedef unsigned long ul;
extern struct two { int x, y; } __seg_gs t2;
int __seg_gs *k1 = &a; ul k2 = (ul) &a; int __seg_gs *k3 = 0; int __seg_gs *k4 = (int __seg_gs *) 40;
const void __seg_gs *f1 (void) { return &a; }
int *f2 (void) { return (int *) &a; }
int __seg_gs *f3 (int *p) { return (int __seg_gs *) p; }
int *f4 (void) { return (int *) (ul) &a; }
int f5 (int __seg_gs *p) { return !p + (p ? 1 : 2) + (p == 0) + (p == (void *) 0); }
long f6 (int __seg_gs *p, int __seg_gs *q) { return p - q + (p < q); }
struct two f7 (void) { return t2; }
void f8 (struct two t) { t2 = t; }
void f9 (void __seg_gs *p) { *(int __seg_gs *) p = 0; }
int f10 (void) { __auto_type x = a; int *q = &x; return *q; }
int f11 (void) { int __seg_gs *__seg_gs *pp = 0; (void) &a; (void) a; return pp == 0; }
int __seg_gs *f12 (void) { return (void *) 0; }
/* refused; between them what gcc takes: a function returning a type in the space, a cast to one, a parameter written as an array */
extern int __seg_fs h; extern void take (int *); extern void takev (void *);
int *e1 (void) { return &a; } /* { dg-error "return from pointer to non-enclosed address space" } */
void e2 (void) { int *p; p = &a; } /* { dg-error "assignment from pointer to non-enclosed address space" } */
void e3 (void) { int *p = &a; } /* { dg-error "initialization from pointer to non-enclosed address space" } */
void e4 (void) { take (&a); } /* { dg-error "passing argument 1 .*from pointer to non-enclosed address space" } */
void e5 (void) { takev (&a); } /* { dg-error "passing argument 1 .*from pointer to non-enclosed address space" } */
void e6 (void) { int __seg_gs *p = &b; } /* { dg-error "initialization from pointer to non-enclosed address space" } */
void e7 (void) { int __seg_gs *p = &h; } /* { dg-error "initialization from pointer to non-enclosed address space" } */
int e8 (int __seg_gs *p, int *q) { return p == q; } /* { dg-error "comparison of pointers to disjoint address spaces" } */
long e9 (int __seg_gs *p, int *q) { return p - q; } /* { dg-error "invalid operands to binary -" } */
void *e10 (int c, int __seg_gs *p, int *q) { return c ? p : q; } /* { dg-error "pointers to disjoint address spaces used in conditional expression" } */
void e11 (void) { int __seg_gs local; } /* { dg-error "'__seg_gs' specified for auto variable 'local'" } */
void e12 (void) { register int __seg_gs local; } /* { dg-error "'__seg_gs' combined with 'register' qualifier for 'local'" } */
void e13 (int __seg_gs param) { } /* { dg-error "'__seg_gs' specified for parameter 'param'" } */
struct e14 { int __seg_gs field; }; /* { dg-error "'__seg_gs' specified for structure field 'field'" } */
int __seg_gs __seg_fs e15; /* { dg-error "incompatible address space qualifiers '__seg_fs' and '__seg_gs'" } */
extern int e16; extern int __seg_gs e16; /* { dg-error "conflicting named address spaces .__seg_gs vs generic. for 'e16'" } */
int __seg_gs e17 (void) { return 0; }
int e18 (int __seg_gs *p, void *q) { return p == q; } /* { dg-error "comparison of pointers to disjoint address spaces" } */
void *e19 (int c, int __seg_gs *p, void *q) { return c ? p : q; } /* { dg-error "pointers to disjoint address spaces used in conditional expression" } */
void e20 (void) { int x = (int __seg_gs) { 3 }; } /* { dg-error "compound literal qualified by address-space qualifier" } */
void e21 (void) { int x = (int __seg_gs) 3; }
void e22 (void) { __builtin_memcpy ((void *) 0, &a, 4); } /* { dg-error "passing argument 2 .*from pointer to non-enclosed address space" } */
void e23 (int __seg_gs p[2]) { p[0] = 1; }
void e24 (void) { __atomic_fetch_add (&a, 1, 5); } /* { dg-error "passing argument 1 of '__atomic_fetch_add_4' from pointer to non-enclosed address space" } */
void e25 (void) { typedef int __seg_gs t; t x; } /* { dg-error "'__seg_gs' specified for auto variable 'x'" } */
void e26 (void __seg_gs *p) { void *q = p; } /* { dg-error "initialization from pointer to non-enclosed address space" } */
int __seg_gs *e27 (void) { return (void *) 1; } /* { dg-error "return from pointer to non-enclosed address space" } */
int o1 (int x, int y) { return __builtin_add_overflow (x, y, &a) + __builtin_mul_overflow (x, y, (int __seg_gs *) 0); }
int o2 (void) { return __builtin_constant_p (&a) + __builtin_constant_p (a); }
long e28 (int __seg_gs *p) { return __builtin_object_size (p, 0); } /* { dg-error "passing argument 1 .*from pointer to non-enclosed address space" } */
void e29 (int __seg_gs *p) { __builtin_prefetch (p); } /* { dg-error "passing argument 1 .*from pointer to non-enclosed address space" } */
int e30 (int __seg_gs *p) { return __sync_fetch_and_add (p, 1); } /* { dg-error "passing argument 1 of '__sync_fetch_and_add_4' from pointer to non-enclosed address space" } */
/* a cast between two spaces is no constant of an object of static storage; one of an integer in between is (k2, f4) */
int *e32 = (int *) &a; /* { dg-error "initializer element is not constant" } */
void e33 (void) { static int *p = (int *) &a; } /* { dg-error "initializer element is not constant" } */
int *k5 = (int *) (ul) &a;
int e31 (int __seg_gs *p) { return __atomic_load_n (p, 0); } /* { dg-error "passing argument 1 of '__atomic_load_4' from pointer to non-enclosed address space" } */
