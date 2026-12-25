// cpp-owed-4-1225: what follows a long double in a constant object, a number, an address, another long double
extern "C" int printf(const char *, ...); int g; struct S { long double d; int *p; }; constexpr S mk(int *p) { return S{1.5L, p}; }
struct K { int a; long double d; int b; char c; long double e; short f; }; K k{1, 2.5L, 3, 'x', 4.5L, 5}; const K kk{6, 7.5L, 8, 'y', 9.5L, 10}; struct A { long double d[2]; int z; }; A ar[2] = {{{1.0L, 2.0L}, 3}, {{4.0L, 5.0L}, 6}};
extern const S s; int r = s.p == &g; const S s = mk(&g); S q = {2.5L, &g};
int main() { static K l{11, 12.5L, 13, 'z', 14.5L, 15}; printf("%d %d %d %d\n", r, s.p == &g, q.p == &g, (int)(s.d * 2 + q.d * 2)); const K *ps[] = {&k, &kk, &l}; for (const K *p : ps) printf("%d %d %d %c %d %d\n", p->a, (int)(p->d * 2), p->b, p->c, (int)(p->e * 2), p->f); printf("%d %d %d %d\n", ar[0].z, ar[1].z, (int)ar[1].d[0], (int)ar[1].d[1]); }
