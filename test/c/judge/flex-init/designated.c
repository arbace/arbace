/* after-tag 264: a static struct is as large as the flexible array member its designated initializer sets (gcc 15.2, clang) */
struct X { int a; int b; int z[]; };
static struct X x = { .b = 40, .z = { 1, 2, 3 } };
static struct X after = { 9, 9, { 9, 9, 9, 9 } };
static struct X y = { .z = { 4, [2] = 6 }, .a = 7 };
static struct X w = { 1, 2, { 3, 4 } };
static struct X last = { .z = { [5] = 1 } };
static struct X end = { 9, 9, { 9, 9, 9, 9 } };
int main (void)
{
  static struct X s = { .a = 5, .z = { [1] = 8 } }, t = { .z = { 1, 2, 3, 4, 5, 6, 7, 8 }, .b = 2 }, u = { 9, 9, { 9, 9, 9, 9 } };
  if (x.b != 40 || x.a || x.z[0] != 1 || x.z[2] != 3 || after.a != 9) return 1;
  if (y.a != 7 || y.z[0] != 4 || y.z[1] || y.z[2] != 6) return 2;
  if (w.z[1] != 4) return 3;
  if (last.z[0] || last.z[5] != 1 || end.a != 9) return 4;
  if (s.a != 5 || s.z[0] || s.z[1] != 8 || t.z[0] != 1 || t.z[7] != 8 || t.b != 2 || u.a != 9) return 5;
  for (int i = 0; i < 8; i++) t.z[i] = -1;
  return u.a != 9 || u.b != 9 || u.z[3] != 9;
}
