struct V { int x; V(int i) : x(i) {} virtual int g() const { return x; } }; struct S1 { char c; [[gnu::packed]] V v; S1(int i) : c(1), v(i) {} };
int f1() { S1 s(7); const V &r = s.v; return r.x; }  // { dg-error "cannot bind packed field" }
struct M { int x; M(int i) : x(i) {} M(const M &o) : x(o.x + 100) {} }; struct MM { char q; M m; MM(int i) : q(0), m(i) {} }; struct S2 { char c; [[gnu::packed]] MM d; S2(int i) : c(1), d(i) {} };
int f2() { S2 s(7); const MM &r = s.d; return r.m.x; }  // { dg-error "cannot bind packed field" }
struct NC { int x; NC(int i) : x(i) {} NC(const NC &) = delete; }; struct S3 { char c; [[gnu::packed]] NC n; S3(int i) : c(1), n(i) {} };
int f3() { S3 s(7); const NC &r = s.n; return r.x; }  // { dg-error "cannot bind packed field" }
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x + 1) {} ~NT() {} }; struct A { char c; [[gnu::packed]] NT n; A(int i) : c(1), n(i) {} };
int f4() { A a(7); NT x = a.n; return x.x; }  // { dg-error "cannot bind packed field" }
struct B { char c; [[gnu::packed]] NT n; B(int i) : c(1), n(i) {} }; int f5() { B b(7); B b2 = b; return b2.c; }  // { dg-error "cannot bind packed field" }
// cpp-packed-ref-1224: main's five shapes (cpr/.tmp/from-main-shapes/f-p1 to f-p5, the attribute on the field): g++ 15.2 at its
// pin refuses each, "cannot bind packed field 's.S::v' to 'const V&'" and the like, f-p5's in B's implicit copy constructor at
// the class's line (here the copy's line too); clang++ 23 takes them all
