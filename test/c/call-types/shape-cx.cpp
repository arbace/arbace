#include <cstdio>
extern "C" {
struct f3 { float x, y, z; }; struct df { double d; float f; }; struct c9 { char c[9]; }; struct intf { int i; float f; }; struct big { long a; double b; int c; }; struct s16 { long a; double b; }; struct one { float f; }; struct sh { short s; char c; }; struct nest { struct one o; struct intf q; }; union num { int i; float f; }; union wide { long l; double d; char c[12]; };
f3 c_f3(f3, int); df c_df(char, df, float); c9 c_c9(c9); intf c_intf(intf, intf); big c_big(int, big); s16 c_s16(s16, s16, s16, s16); one c_one(one); sh c_sh(sh); nest c_nest(nest); num c_num(num, int); wide c_wide(wide); void c_drives(void);
f3 x_f3(f3 a, int k) { return c_f3(a, k + 1); }
c9 x_c9(c9 a) { return c_c9(c_c9(a)); }
big x_big(int k, big a) { a.b = -a.b; return c_big(k * 2, a); }
s16 x_s16(s16 a, s16 b, s16 c, s16 d) { return c_s16(d, c, b, a); }
nest x_nest(nest n) { n.q.i *= 2; return n; }
num x_num(num u, int f) { return c_num(c_num(u, f), f); }
}
int main() {
  f3 a = c_f3({1, 2, 3}, 4); std::printf("%g %g %g\n", a.x, a.y, a.z);
  df b = c_df(3, {1.5, 2.5f}, .25f); std::printf("%g %g\n", b.d, b.f);
  c9 c = c_c9({{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', '\x7f'}}); std::printf("%.8s %d\n", c.c, c.c[8]);
  intf d = c_intf({1, 1.5f}, {2, 4}); std::printf("%d %g\n", d.i, d.f);
  big e = c_big(7, {1, 2.5, 3}); std::printf("%ld %g %d\n", e.a, e.b, e.c);
  s16 f = c_s16({1, 1}, {2, 2}, {3, 3}, {4, 4}); std::printf("%ld %g\n", f.a, f.b);
  std::printf("%g\n", c_one({5}).f);
  sh g = c_sh({-32768, 127}); std::printf("%d %d\n", g.s, g.c);
  nest h = c_nest({{1}, {2, 3}}); std::printf("%g %d %g\n", h.o.f, h.q.i, h.q.f);
  num u; u.i = 14; std::printf("%d ", c_num(u, 0).i); u.f = 2.5f; std::printf("%g\n", c_num(u, 1).f);
  wide w = {}; w.c[0] = 'Q'; std::printf("%c\n", c_wide(w).c[11]);
  c_drives();
}
