// c-byval-1222: a class aligned above what its by-value argument has in C (32, 16, and 17 bytes of no alignment beside one of 8):
// members and addresses of parameters, this, a copy's, a result's and a lambda's capture; status 0 when all are as they should be
typedef unsigned long ul; typedef __builtin_va_list va_list;
static int fails, n;
__attribute__((noinline)) static void check(ul got, ul want) { n++; if (got != want && !fails) fails = n; }
#define A(p, al) check((ul) (p) & ((al) - 1), 0)
struct alignas(32) T { ul x; char c[40]; ul self() const { A(this, 32); return x; } };
struct P { ul a[3]; };
struct alignas(16) S { ul a[4]; };
struct alignas(32) NT { ul x; NT(ul v) : x(v) { A(this, 32); } NT(const NT &o) : x(o.x + 1) { A(this, 32); } ~NT() { x = 0; } };
#define T_(t, v) do { A(&(t), 32); check((t).x, v); check((t).c[7], (v) + 1); } while (0)
__attribute__((noinline)) static T mk(ul x) { T t = {}; t.x = x; t.c[7] = x + 1; return t; }
__attribute__((noinline)) static void f(int a, T t, __int128 w, T u, char b) { check(a, 1); T_(t, 11); check(w >> 64, 77); T_(u, 21); check(b, 2); t.x = 5; check(t.self(), 5); }
__attribute__((noinline)) static void g(char a, P p, S s, char b) { A(&p, 8); check(p.a[2], 3); A(&s, 16); check(s.a[3], 4); check(b, 2); }
struct B17 { char c[17]; };
__attribute__((noinline)) static void g2(char a, B17 t, P p, char b) { A(&t, 8); A(&p, 8); check(t.c[16], 6); check(p.a[2], 3); check(b, 2); }
__attribute__((noinline)) static void h(int a, NT t) { A(&t, 32); check(t.x, 8); }
__attribute__((noinline)) static T back(int a, T t) { t.x += a; return t; }
__attribute__((noinline)) static void va(int k, ...) { va_list ap; __builtin_va_start(ap, k); check(__builtin_va_arg(ap, int), 21); check(__builtin_va_arg(ap, int), 22); check(__builtin_va_arg(ap, long), 23); __builtin_va_end(ap); }
struct C { ul k; T t; ul lam(T v) { T q = t; ul kk = k; auto l = [q, kk](T u) { T_(q, 11); T_(u, 21); return kk; }; return l(v); } void m(T u) { T_(u, 21); T_(t, 11); } };
int main() {
  for (int i = 0; i < 4; i++) { volatile char *p = (char *) __builtin_alloca(16); p[0] = 1;
    T t = mk(11), u = mk(21); f(1, t, (__int128) 77 << 64, u, 2); check(t.x, 11);
    P q = { { 1, 2, 3 } }; S s = { { 1, 2, 3, 4 } }; g(1, q, s, 2); B17 y = {}; y.c[16] = 6; g2(1, y, q, 2);
    NT nt(7); h(1, nt); T r = back(1, back(2, t)); check(r.x, 14); A(&r, 32); check(back(1, t).self(), 12);
    va(1, 21, 22, 23L); C c = { 9, t }; check(c.lam(u), 9); c.m(u); T arr[2] = { t, u }; f(1, arr[0], (__int128) 77 << 64, arr[1], 2); }
  return fails;
}
