/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-composite-1224: the composite type of two compatible ones (C23 6.2.7), shown by sizeof and _Generic: every assertion is gcc 15.2's answer, and */
/* each line without a dg-error is one gcc takes. */
#define PARM(f) _Generic (f, int (*) (int (*)[9]): 1, default: 0) /* 1 where the parameter's array has no size left */

/* through pointers, arrays and functions, by ?: */
void a1 (int c, int (*(*p)[])[3], int (*(*q)[2])[]) { static_assert (sizeof (*(c ? p : q)) == 16 && sizeof (**(c ? p : q)) == 8 && sizeof (***(c ? q : p)) == 12); }
void a2 (int c, int (**p)[], int (**q)[5]) { static_assert (sizeof (**(c ? p : q)) == 20 && sizeof (**(c ? q : p)) == 20 && sizeof (**(c ? p : c ? p : q)) == 20); }
void a3 (int c, const int (*p)[], int (*q)[5]) { static_assert (_Generic (c ? p : q, const int (*)[5]: 1, int (*)[5]: 2) == 1); }
void a4 (int c, int (*p)[][3], int (*q)[2][3], int (*z)[0], int (*n)[]) { static_assert (sizeof (*(c ? p : q)) == 24 && sizeof (*(c ? n : z)) == 0 && sizeof (*(c ? z : n)) == 0); }
void a5 (int c, int (*p) (int (*)[]), int (*q) (int (*)[3])) { static_assert (!PARM (c ? p : q) && !PARM (c ? q : p) && PARM (p)); }
void a6 (int c, int (*(*p) (void))[], int (*(*q) (void))[4]) { static_assert (sizeof (*(c ? p : q) ()) == 16 && sizeof (*(c ? q : p) ()) == 16); }
void a7 (int c, int (**p)[], int (**q)[3], int (**r)[4]) { c ? (c ? p : q) : r; } /* { dg-error "pointer type mismatch in conditional expression" } */
void a8 (int c, int (*p) (), int (*q) (int (*)[3])) { c ? p : q; } /* { dg-error "pointer type mismatch in conditional expression" } */
enum E { E0 }; enum F { F0 };
void a9 (int c, enum E *p, unsigned *q) { static_assert (_Generic (c ? q : p, enum F *: 1, default: 2) == 2 && _Generic (c ? p : q, enum E *: 1, default: 2) == 1); }

/* through structures and unions of one tag, in two scopes */
extern struct S { char (*x)[3]; char (*y)[]; } s;
void b1 (int c) { struct S { char (*x)[]; char (*y)[4]; } t; static_assert (sizeof *(c ? &s : &t)->x == 3 && sizeof *(c ? &s : &t)->y == 4 && sizeof *(c ? t : s).x == 3 && sizeof *(c ? s : t).y == 4); }
void b2 (void) { extern struct S { char (*x)[]; char (*y)[4]; } s; static_assert (sizeof *s.x == 3 && sizeof *s.y == 4); }
void b3 (void) { extern struct S { char (*x)[2]; char (*y)[]; } s; } /* { dg-error "conflicting types for 's'" } */
struct N { struct N *next; char (*a)[3]; char (*b)[]; } n;
void b4 (int c) { struct N { struct N *next; char (*a)[]; char (*b)[4]; } t; static_assert (sizeof *(c ? &n : &t)->next->next->a == 3 && sizeof *(c ? &n : &t)->next->next->b == 4); }
struct A { struct B *b; char (*x)[3]; }; struct B { struct A *a; char (*y)[]; }; struct A a0;
void b5 (int c) { struct B; struct A { struct B *b; char (*x)[]; }; struct B { struct A *a; char (*y)[4]; }; struct A t; static_assert (sizeof *(c ? &a0 : &t)->x == 3 && sizeof *(c ? &a0 : &t)->b->y == 4); }
struct I { int z; struct { int k; char (*x)[]; }; int f : 3; } i0;
void b6 (int c) { struct I { int z; struct { int k; char (*x)[6]; }; int f : 3; } t; static_assert (sizeof *(c ? &i0 : &t)->x == 6 && sizeof *(c ? &i0 : &t) == sizeof i0); &(c ? &i0 : &t)->f; } /* { dg-error "bit-field" } */
struct K { char (*x)[]; } k0;
void b8 (int c) { struct K { char (*x)[2]; } t; { struct K { char (*x)[3]; } u; c ? (c ? &k0 : &t) : &u; } } /* { dg-error "pointer type mismatch in conditional expression" } */

/* declarations of one identifier: the visible ones give the type, all of them are held to each other */
int c1 (int (*)[]); int c1 (int (*)[3]); static_assert (!PARM (c1));
int c2 (int (*)[]); void c2a (void) { int c2 (int (*)[3]); static_assert (!PARM (c2)); } static_assert (PARM (c2));
int c3 (int (*)[]); int c3 (int (*)[3]); int c3 (int (*)[4]); /* { dg-error "conflicting types for 'c3'" } */
int (*c4)[]; int (*c4)[3]; int (*c4)[]; int (*c4)[4]; /* { dg-error "conflicting types for 'c4'" } */
int (*c5)[]; void c5a (void) { extern int (*c5)[5]; static_assert (sizeof *c5 == 20); }
int (*c6)[5]; void c6a (void) { extern int (*c6)[]; static_assert (sizeof *c6 == 20); }
int (*c7 (void))[]; int (*c7 (void))[3]; static_assert (sizeof *c7 () == 12);
extern int d1[]; void d1a (void) { { extern int d1[3]; }
  { extern int d1[4]; } } /* { dg-error "conflicting types for 'd1'" } */
extern int d2[]; void d2a (void) { extern int d2[3]; }
extern int d2[4]; /* { dg-error "conflicting types for 'd2'" } */
extern int d3[]; void d3a (void) { { extern int d3[3]; } { extern int d3[3]; } } int d3[3];
void d4 (void) { extern int d4x[3]; } void d4a (void) { extern int d4x[]; sizeof d4x; } /* { dg-error "incomplete type" } */
void d5 (void) { int d5x (int (*)[3]); }
void d5a (void) { int d5x (int (*)[4]); } /* { dg-error "conflicting types for 'd5x'" } */

/* a tag declared alone in a block is another type there, also after a statement; with a storage class it is not */
struct T { int x; } t0;
void e1 (void) { struct T; struct T *p; struct T { char x[100]; }; static_assert (sizeof *p == 100); }
void e2 (void) { struct T; struct T *p; int c; c = 1; struct T { char y[7]; }; static_assert (sizeof *p == 7); p->y[0] = c; }
void e3 (void) { extern struct T; struct T *p = &t0; static_assert (sizeof *p == 4); }
void e4 (void) { struct T; struct T *p = &t0; } /* { dg-error "incompatible pointer type" } */
void e5 (void) { struct T { int x; }; struct T *p = &t0; int c; c = 1; struct T { int x; }; }
void e6 (void) { struct T { int x; }; int c; c = 1; struct T { int y; }; } /* { dg-error "redefinition of" } */

/* a later declaration is held to those of ended blocks only for a name of external linkage, and to an array's size only as declared */
extern int x1[]; void y1 (void) { extern int x1[5]; } int x1[] = { 1, 2 };
extern int x2[]; void y2 (void) { extern int x2[5]; } int x2[2] = { 1, 2 }; /* { dg-error "conflicting types for 'x2'" } */
static char (*x3)[]; void y3 (void) { extern char (*x3)[3]; } static char (*x3)[4];
static int x4 (char (*)[]); void y4 (void) { int x4 (char (*)[3]); } static int x4 (char (*p)[4]) { return 0; }

/* an object declared again after its constexpr definition, at file scope or in a block, is that constant still */
constexpr int w1 = 3; void y5 (void) { extern const int w1; static_assert (w1 == 3); } extern const int w1; extern const int w1;
void y6 (void) { extern const int w1; enum { A = w1 }; static_assert (w1 == 3); }
struct w { int x, y; }; constexpr struct w w2 = { 1, 2 }; void y7 (void) { extern const struct w w2; static_assert (w2.x == 1); }
constexpr int w3[] = { 1, 2 }; void y8 (void) { extern const int w3[]; static_assert (sizeof w3 == 8); }

/* _Atomic is no qualifier that ?: drops */
void y9 (int c, _Atomic int *p, int *r) { (void) (c ? p : r); } /* { dg-error "pointer type mismatch in conditional expression" } */
void y10 (int c, int (*_Atomic *p)[4], int (**r)[4]) { (void) (c ? p : r); } /* { dg-error "pointer type mismatch in conditional expression" } */
void y11 (int c, _Atomic int *p, int *r) { void *v = c ? p : (void *) r; (void) (c ? p : p); }
void y12 (int c, _Atomic int *p, _Atomic void *v) { (void) (c ? v : v); (void) (c ? p : v); } /* { dg-error "pointer type mismatch in conditional expression" } */
void y13 (const int); void y13 (int);
void y14 (_Atomic int); void y14 (int); /* { dg-error "conflicting types for 'y14'" } */
