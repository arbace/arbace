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
