/* Initializer lists that are right beside those test/c/refused/init-list-types.c has (c-static-init-1223): a structure, a union or a
   vector whole, a braces' elided one after it, a member of a constexpr one, a complex for a double, a pointer for a _Bool. And the
   order of the static ones: u is const, a value gcc copies at compile time, and ci copied u before u had its bytes (ww, wf, uv, then
   the objects of whole (): 0 in silence, by the link map's order). gcc 15.2's output; status 0. Arbace's own, EPL-1.0. */
extern int printf (const char *, ...);
struct T { int x, y, z; }; struct U { struct T t; int k; }; struct A { int a[3]; }; struct P { const char *s; struct T t; }; union V { struct T t; double d; };
struct F { _Bool b; float f; int *p; }; typedef int v4 __attribute__ ((vector_size (16))); struct Q { v4 v; int k; };
static const struct T u = { 7, 8, 9 }; static int ar[2];
constexpr struct T ct = { 4, 5, 6 };
static struct U v = { u, 4 }, w = { (struct T) { 1, 2, 3 }, 5 }, ww[2] = { { u, 1 }, { 1, 2, 3, 4 } }, wf[2] = { u, 1, u, 2 };
static struct F f = { ar, 3, ar + 1 }; static union V uv = { u };
static struct U cw[2] = { { u, 1 }, { 1, 2, 3, 4 } };  
static const struct T a = u; static const struct T b = a; static const double k = 2.5; static double kk = k; static const int i = 3, j = i;
static int whole (void) { static const struct T lu = { 1, 2, 3 }; static struct U lw[2] = { { lu, 1 }, { u, 2 } };
  return cw[0].t.y != 8 ? 1 : uv.t.y != 8 ? 2 : v.t.y != 8 ? 3 : a.y != 8 ? 4 : b.y != 8 ? 5 : kk != 2.5 ? 6 : j != 3 ? 7 : lw[0].t.y != 2 ? 8 : lw[1].t.y != 8 ? 9 : 0; }
int main (void) {
  struct T a = u; struct T b = { a.x, a.y, a.z }; struct U c = { a, 6 }; struct U d[2] = { a, 1, a, 2 }; struct T e[2] = { a, 1, 2, 3 };
  struct T g = { ct.x }; struct A h = { 1, 2 }; struct P p = { "s", a }; union V q = { a }; struct U r = { .t = a, .t.y = 1, .k = a.x };
  struct F ff = { "s", a.x, &a.x }; double dd[2] = { a.x, 'c' }; v4 vv = { 1, 2, 3, 4 }; struct Q qq = { vv, 5 }; int l = { a.x };
  struct T n = ({ struct T t = a; t; }); struct T o[2] = { ({ a; }), a.x ? a : b }; struct T cc = { (a, a.y), a.x ? 1 : 2 };
  _Complex double z = 2; double y[1] = { z }; struct { _Complex float z; int k; } zz = { z, 3 }; char s[2][3] = { "ab", { 'c' } }; const char *sp[] = { "x", 0 };
  printf ("%d %d %d %d %d %d %d %d %d\n", v.t.z, v.k, w.t.y, w.k, ww[0].t.y, ww[1].k, wf[1].t.x, wf[1].k, uv.t.y);
  printf ("%d %d %d %d %d %d\n", b.z, c.t.y, d[1].t.z, e[1].z, g.x, h.a[2]);
  printf ("%d %d %d %d %d %g %d %d\n", p.t.y, q.t.z, r.t.y, r.t.z, r.k, dd[1], qq.v[2], qq.k);
  printf ("%d %d %d %d %d %g %g %d %s %s %d %d %d %d\n", n.x, o[0].y, o[1].z, cc.x, cc.y, y[0], (double) __real__ zz.z, zz.k, s[0], s[1], f.b, ff.b, *ff.p, l);
  return whole ();
}
