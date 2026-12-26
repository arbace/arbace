/* ci-run verdict: exit 0. The bytes of an object whose flexible array member its initializer fills (GNU's): the end of that array, or its type's size
   where that is more. In a union the array begins at the start, in a structure perhaps in the padding of its tail: ci added the array's bytes to the
   type's size, 24 for `u` below, 19 for `pad`, gcc 20 and 16 (gcc.dg's fam-in-union-alone-in-struct-bos.c). sizeof counts no such array.
   Each object: its own bytes, then its array's, by the types 0 to 3. Checks itself; gcc's answers at every level. */
int printf (const char *, ...);

union { char a; int b[]; } u = { .b = { 1, 2, 3, 4, 5 } }, uplain = { .a = 1 };
union { long a; char b[]; } ulong_short = { .b = { 1, 2, 3 } }, ulong_past = { .b = "abcdefghijk" };
union { int a; char b[]; } uone_more = { .b = { 1, 2, 3, 4, 5 } };
union { char b[]; } ualone = { .b = { 1, 2, 3, 4, 5 } }, uempty;
union { char a[3]; int b[]; short c; } uthree = { .b = { 1, 2 } };
struct { int n; char b[]; } plain = { 1, { 1, 2, 3 } }, text = { 1, "ab" };
struct { long n; char c; char b[]; } pad = { 1, 2, { 1, 2, 3 } }, past = { 1, 2, { 1, 2, 3, 4, 5, 6, 7, 8, 9 } },
  far = { 1, 2, { [6] = 1 } }, one_past = { 1, 2, { [7] = 1 } }, none = { 1, 2 }, empty = { 1, 2, { } };
struct { long n; char c; short b[]; } shorts = { 1, 2, { 1, 2, 3 } }, shorts_past = { 1, 2, { 1, 2, 3, 4 } };
struct { char c; int b[]; } gap = { 1, { 1, 2, 3 } };
struct { char b[]; } alone = { { 1, 2 } };
struct { long n; char c; union { char a; char b[]; } v; } inner = { 1, 2, { .a = 3 } };

static int bad;
static void want (const char *name, long size, long whole, long array, long s, const long *g)
{
  int ok = size == s;
  for (int i = 0; i < 4; i++) ok &= g[i] == whole && g[4 + i] == array;
  if (!ok) { printf ("%s: sizeof %ld; %ld %ld %ld %ld, %ld %ld %ld %ld\n", name, s, g[0], g[1], g[2], g[3], g[4], g[5], g[6], g[7]); bad = 1; }
}
#define S(e, k) (long) __builtin_object_size (e, k)
#define WANT(x, m, size, whole, array) \
  want (#x, size, whole, array, sizeof x, (long[]) { S (&x, 0), S (&x, 1), S (&x, 2), S (&x, 3), S (x.m, 0), S (x.m, 1), S (x.m, 2), S (x.m, 3) })

int main (void)
{
  WANT (u, b, 4, 20, 20);
  WANT (uplain, b, 4, 4, 4);
  WANT (ulong_short, b, 8, 8, 8);
  WANT (ulong_past, b, 8, 12, 12);
  WANT (uone_more, b, 4, 5, 5);
  WANT (ualone, b, 0, 5, 5);
  WANT (uempty, b, 0, 0, 0);
  WANT (uthree, b, 4, 8, 8);
  WANT (plain, b, 4, 7, 3);
  WANT (text, b, 4, 7, 3);
  WANT (pad, b, 16, 16, 7);
  WANT (past, b, 16, 18, 9);
  WANT (far, b, 16, 16, 7);
  WANT (one_past, b, 16, 17, 8);
  WANT (none, b, 16, 16, 7);
  WANT (empty, b, 16, 16, 7);
  WANT (shorts, b, 16, 16, 6);
  WANT (shorts_past, b, 16, 18, 8);
  WANT (gap, b, 4, 16, 12);
  WANT (alone, b, 0, 2, 2);
  WANT (inner, v.b, 16, 16, 7);
  if (S (&u.b[3], 0) != 8 || S (&u.b[3], 1) != 8 || S (&past.b[2], 1) != 7 || S (&pad.c, 1) != 1 || S (&pad.c, 0) != 8) { printf ("elements\n"); bad = 1; }
  if (u.b[4] != 5 || uthree.b[1] != 2 || past.b[8] != 9 || pad.b[2] != 3 || ulong_past.b[10] != 'k' || one_past.b[7] != 1) { printf ("values\n"); bad = 1; }
  return bad;
}
