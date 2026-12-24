// The registers of a class whose implicit or defaulted move is deleted through a member or base, its copy trivial: clang++'s definitions (.defs;
// cpp-implicit-move-1224, a58e's): ours passed it by address.
extern "C" int printf(const char *, ...);
struct Dm { int v; Dm() = default; Dm(const Dm &) = default; Dm(Dm &&) = delete; };
struct A { Dm m; }; struct B : Dm { }; struct C { Dm m[2]; }; struct W { Dm m; W() = default; W(const W &) = default; W(W &&) = default; }; struct N { A a; long k; };
extern "C" int t1(A a) { return a.m.v; } extern "C" int t2(B a) { return a.v; } extern "C" int t3(C a) { return a.m[1].v; } extern "C" int t4(W a) { return a.m.v; }
extern "C" int t5(Dm a) { return a.v; } extern "C" int t6(N n) { return n.a.m.v + (int)n.k; } extern "C" A t7(A a) { return a; }
int main() { A a; a.m.v = 1; B b; b.v = 2; C c; c.m[1].v = 3; W w; w.m.v = 4; Dm d; d.v = 5; N n; n.a.m.v = 6; n.k = 10; printf("%d %d %d %d %d %d %d\n", t1(a), t2(b), t3(c), t4(w), t5(d), t6(n), t7(a).m.v); }
