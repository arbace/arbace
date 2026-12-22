/* after-tag 264: the member's element is a struct, a char array's string; its designator inside the path */
struct P { short a, b; };
struct S { int n; struct P p[]; };
static struct S s = { .p = { { 1, 2 }, { .b = 4 }, { 5 } }, .n = 3 };
static int guard1[4] = { 7, 7, 7, 7 };
struct T { long n; char t[]; };
static struct T t = { .t = "twelve bytes" }, v = { .n = 2, .t = { "braced string" } };
static int guard2[4] = { 7, 7, 7, 7 };
static struct S e = { .p = { [3] = { } } };
static int guard3[4] = { 7, 7, 7, 7 };
static int all7 (int *g) { for (int i = 0; i < 4; i++) if (g[i] != 7) return 0; return 1; }
int main (void)
{
  if (s.n != 3 || s.p[0].a != 1 || s.p[0].b != 2 || s.p[1].a || s.p[1].b != 4 || s.p[2].a != 5 || s.p[2].b) return 1;
  if (t.n || t.t[0] != 't' || t.t[11] != 's' || t.t[12] || v.n != 2 || v.t[12] != 'g' || v.t[13]) return 2;
  for (int i = 0; i < 4; i++) e.p[i].a = e.p[i].b = -1;
  for (int i = 0; i < 3; i++) s.p[i].a = s.p[i].b = -1;
  for (int i = 0; i < 13; i++) t.t[i] = v.t[i] = -1;
  return !all7 (guard1) || !all7 (guard2) || !all7 (guard3);
}
