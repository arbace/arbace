/* { dg-do compile } */
/* { dg-options "-std=gnu17 -w" } */
/* c-composite-1224: before C23 two structures or enumerations declared in one translation unit are two types, whatever their tags and members (gcc 15.2). */
struct S { int x; } s; enum E { E0 } e; union U { int x; } u;
void f (void)
{
  struct S { int x; } t; enum E { E0 } g; union U { int x; } v;
  _Static_assert (_Generic (&s, struct S *: 1, default: 2) == 2, "");
  _Static_assert (!__builtin_types_compatible_p (__typeof__ (e), __typeof__ (g)), "");
  _Static_assert (!__builtin_types_compatible_p (__typeof__ (u), __typeof__ (v)), "");
  _Static_assert (_Generic (&t, struct S *: 1, default: 2) == 1, "");
  struct S *p = &s; /* { dg-error "incompatible pointer type" } */
}
struct S *q = &s;
extern struct S s;
int a (int (*)[]); int a (int (*)[3]);
_Static_assert (_Generic (a, int (*) (int (*)[4]): 1, default: 2) == 2, "");

/* a declarator without a prototype agrees with a prototype whose parameters the promotions leave alone, or, a definition after it, as written */
void v1 (int c, void (*p) (int, ...), void (*r) (float), void (*s) (int, double, char *), void (*q) ())
{
  c ? s : q;
  c ? p : q; /* { dg-error "pointer type mismatch in conditional expression" } */
  c ? r : q; /* { dg-error "pointer type mismatch in conditional expression" } */
}
int d1 (a) char a; { return a; }
int d1 (char); /* { dg-error "conflicting types for 'd1'" } */
int d2 (a) char a; { return a; }
int d2 (int);
int d3 (float); int d3 (a) float a; { return a; }
int d7 (int, char, double); int d7 (a, b, c) char a, b; float c; { return a; }
int d4 (int, ...); int d4 (a) int a; { return a; }
int d5 (); int d5 (long, enum E *);
int d6 (); int d6 (short); /* { dg-error "conflicting types for 'd6'" } */
