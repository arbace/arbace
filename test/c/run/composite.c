/* ci-run verdict: exit 0. (c-composite-1224) The composite type where only a run shows it (C23 6.2.7): arrays of variable length behind two
   pointers, an object of a composite structure, its members where both structures have them, and a block's own `struct b;`. gcc 15.2's values. */
int memcmp (const void *, const void *, __SIZE_TYPE__);
struct s { char a; char (*x)[]; int b : 5; struct s *next; } s = { 1 };
int f (void);
int main (void)
{
  int n = 3, one = 1;
  char (*p0)[n] = 0, (*q0)[4] = 0, (*r0)[] = 0, (**p)[n] = &p0, (**q)[4] = &q0, (**r)[] = &r0;
  if (sizeof (**(one ? p : q)) != 4 || sizeof (**(one ? q : p)) != 4) return 1;
  if (sizeof (**(one ? r : p)) != 3 || sizeof (**(one ? p : r)) != 3) return 2;
  char (*k0[n])[4], (*l0[3])[], (*m0[2])[], (*(*k)[n])[4] = &k0, (*(*l)[])[] = &l0, (*(*m)[2])[] = &m0;
  k0[0] = 0; l0[0] = 0; m0[0] = 0;
  if (sizeof (**(*(one ? l : k))) != 4 || sizeof (*(one ? l : k)) != 24 || sizeof (*(one ? k : m)) != 16) return 3;
  struct s { char a; char (*x)[6]; int b : 5; struct s *next; } t = { 2, 0, -3, &t };
  typeof (*(one ? &s : &t)) u = { 'u', 0, 9, &t }, *w = &u;
  s.next = &t; s.x = (void *) "global";
  if (u.a != 'u' || w->b != 9 || u.next->b != -3 || sizeof (*w->x) != 6 || sizeof u != 32) return 4;
  if ((one ? &t : &s)->a != 2 || memcmp (*(one ? &s : &t)->x, "global", 6) || (one ? s : t).next->b != -3) return 5;
  struct b { char x[100]; };
  { struct b; struct b *z; struct b { char x[7]; }; if (sizeof *z != 7) return 6; }
  return f ();
}

/* A constexpr structure copied from another, or an element of one, keeps its members' values (c23-constexpr-1.c's enumerators), and a const
   redeclaration of a constexpr object leaves it one. */
struct a { int x; int y; }; struct b { struct a p; int z; }; union u { int i; struct b b; };
constexpr struct a a0 = { 3, 4 };
constexpr struct a a1 = a0;
constexpr struct b b0 = { a1, 7 };
constexpr struct b b1 = { { 1, 2 }, 5 };
constexpr union u u0 = { .b = b0 };
constexpr union u u1 = { .b = { a0 } };
enum { E1 = a1.y, E2 = b0.p.y, E3 = b0.z, E4 = u0.b.p.x, E5 = u1.b.p.y, E6 = u1.b.z, E7 = b1.p.y };
static_assert (E1 == 4 && E2 == 4 && E3 == 7 && E4 == 3 && E5 == 4 && E6 == 0 && E7 == 2);
extern const struct a a0;
int f (void) { constexpr struct a a1 = { 8, 9 }; struct w { int k : b0.p.x; }; enum { F = b0.p.y, G = a1.x, H = a0.x }; static_assert (F == 4 && G == 8 && H == 3); return 0; }
