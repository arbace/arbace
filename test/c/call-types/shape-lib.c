struct f3 { float x, y, z; }; struct df { double d; float f; }; struct c9 { char c[9]; }; struct intf { int i; float f; }; struct big { long a; double b; int c; }; struct s16 { long a; double b; }; struct one { float f; }; struct sh { short s; char c; }; struct nest { struct one o; struct intf q; }; union num { int i; float f; }; union wide { long l; double d; char c[12]; };
struct f3 c_f3(struct f3 a, int k) { a.x += k; a.y *= 2; a.z = -a.z; return a; }
struct df c_df(char p, struct df a, float q) { a.d += p; a.f += q; return a; }
struct c9 c_c9(struct c9 a) { for (int i = 0; i < 9; i++) a.c[i]++; return a; }
struct intf c_intf(struct intf a, struct intf b) { struct intf r = {a.i + b.i, a.f * b.f}; return r; }
struct big c_big(int k, struct big a) { a.a += k; a.b += k; a.c += k; return a; }
struct s16 c_s16(struct s16 a, struct s16 b, struct s16 c, struct s16 d) { struct s16 r = {a.a + b.a * 10 + c.a * 100 + d.a * 1000, a.b + b.b + c.b + d.b}; return r; }
struct one c_one(struct one a) { a.f /= 2; return a; }
struct sh c_sh(struct sh a) { struct sh r = {(short)(a.s - 1), (char)(a.c + 1)}; return r; }
struct nest c_nest(struct nest n) { n.o.f += n.q.f; n.q.i--; return n; }
union num c_num(union num u, int is_float) { if (is_float) u.f *= 3; else u.i *= 3; return u; }
union wide c_wide(union wide w) { w.c[11] = w.c[0]; return w; }
struct f3 x_f3(struct f3, int); struct c9 x_c9(struct c9); struct big x_big(int, struct big); struct s16 x_s16(struct s16, struct s16, struct s16, struct s16); struct nest x_nest(struct nest); union num x_num(union num, int);
int printf(const char *, ...);
void c_drives(void) {
  struct f3 a = x_f3((struct f3){1, 2, 3}, 4); printf("%g %g %g\n", a.x, a.y, a.z);
  struct c9 b = x_c9((struct c9){"abcdefgh"}); b.c[8] = 0; printf("%s\n", b.c);
  struct big c = x_big(5, (struct big){1, 2.5, 3}); printf("%ld %g %d\n", c.a, c.b, c.c);
  struct s16 d = x_s16((struct s16){1, .5}, (struct s16){2, .25}, (struct s16){3, 1}, (struct s16){4, 2}); printf("%ld %g\n", d.a, d.b);
  struct nest e = x_nest((struct nest){{1.5f}, {7, 2.5f}}); printf("%g %d %g\n", e.o.f, e.q.i, e.q.f);
  union num u = {.i = 5}; printf("%d ", x_num(u, 0).i); u.f = 1.5f; printf("%g\n", x_num(u, 1).f);
}
