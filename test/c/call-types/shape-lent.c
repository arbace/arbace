typedef float v4 __attribute__((vector_size(16)));
struct L { long double x; }; struct A { _Alignas(16) int a; }; union V { v4 v; float f[4]; };
struct L c_l(int k, short j) { struct L r; r.x = k + j / 4.0L; return r; }
struct A c_a(int k) { struct A r; r.a = k * 3; return r; }
union V c_v(double x) { union V r; for (int i = 0; i < 4; i++) r.f[i] = x + i; return r; }
struct L (*g_l(void))(int, short) { return c_l; }
struct A (*g_a(void))(int) { return c_a; }
union V (*g_v(void))(double) { return c_v; }
