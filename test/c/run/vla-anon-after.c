/* c-vla-anon-1225: an anonymous structure or union in a structure with a member of variable size (GNU's), its members after the
   array: ci laid them at the offsets that an array of no bytes leaves, over the array, with no message. Each line is gcc 15.2's.
   One within a union, one that holds the array itself, one in another, bit-fields in one, through a pointer, a call, offsetof,
   sizeof, an address, an assignment of the whole. */
#include <stdio.h>
#include <stddef.h>
#include <string.h>
static int three (void) { return 3; }
int main (void)
{
  int n = three ();
  struct A { int a[n]; struct { int b; int c; }; union { int d; char e; }; int f; } s;
  memset (&s, -1, sizeof s);
  s.b = 1; s.c = 2; s.d = 3; s.f = 4;
  printf ("%d %d %d | %d %d %d %d %d | %d\n", s.a[0], s.a[1], s.a[2], s.b, s.c, s.d, s.e, s.f, (int) sizeof s);
  struct A *p = &s, t;
  p->b += 10; p->c++; p->e = 7; t = *p;
  printf ("%d %d %d | %d %d %d %d\n", t.a[0], t.a[2], t.b, t.c, t.d, t.e, t.f);
  int *q = &s.c; *q = 20;
  printf ("%d %d %d %d\n", p->c, (int) offsetof (struct A, c), (int) offsetof (struct A, e), (int) ((char *) q - (char *) p));
  struct B { short a[n]; struct { int b:3; unsigned e:5; int :0; int g:9; }; union { int d:7; unsigned h; }; } u;
  memset (&u, 0, sizeof u); u.a[0] = u.a[1] = u.a[2] = -1; u.b = -2; u.e = 21; u.g = -200; u.h = 0; u.d = 5; u.b++;
  printf ("%d %d %d | %d %d %d %d %u | %d\n", u.a[0], u.a[1], u.a[2], u.b, u.e, u.g, u.d, u.h, (int) sizeof u);
  struct C { char k; struct { int l; char a[n]; struct { short m; union { long o; char r[2]; }; }; }; int z; } v;
  memset (&v, 0, sizeof v); v.a[0] = v.a[2] = 9; v.k = 1; v.l = 2; v.m = 3; v.o = 0x4142; v.z = 5;
  struct C *w = &v;
  printf ("%d %d %d %d %d %d %lx %c %d | %d %d %d %d %d\n", v.k, v.l, w->a[0], w->a[1], w->a[2], w->m, w->o, w->r[0], w->z,
          (int) offsetof (struct C, m), (int) offsetof (struct C, o), (int) offsetof (struct C, r), (int) offsetof (struct C, z), (int) sizeof v);
  union D { char a[n]; struct { int x; int y[2]; }; } y;
  y.x = 6; y.y[1] = 7;
  printf ("%d %d %d\n", y.x, y.y[1], (int) sizeof y);
  for (int i = 1; i < 4; i++)
    {
      struct E { long a[i]; struct { int b[2]; const volatile struct { char c; } in; }; } e;
      memset (&e, i, sizeof e); e.a[i - 1] = -1; e.b[1] = i;
      printf ("%ld %d %d %d %d\n", e.a[i - 1], e.b[0] == i * 0x1010101, e.b[1], e.in.c, (int) sizeof e);
    }
  return 0;
}
