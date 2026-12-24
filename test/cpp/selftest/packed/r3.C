struct __attribute__((packed)) B { char c; int v[2]; int i; volatile int vi; int sum() const { int s = 0; for (int x : v) s += x; return s; } };
struct P2 { int x, y; };
struct __attribute__((packed)) S { char c; int a[2]; int i; volatile int vi; P2 ap[2]; int m[2][2]; };
void take(int &);
int f1(const B &b) { int s = 0; for (int x : b.v) s += x; return s; }
int f2(const B &b) { int s = 0; for (auto &x : b.v) s += x; return s; }
int f3(const B &b) { auto &r = b.v; return r[0]; }
int f4(const B &b) { auto &[x, y] = b.v; return x; }
int f5(S &s) { const auto &r = s.a; return r[0]; }
int f6(S &s) { const auto &[x, y] = s.a; return x; }
int f7(const S &a) { auto l = [&r = a.i] { return r; }; return l(); }
int f8(S &s) { const int &r = s.vi; return r; }  // { dg-error "discards qualifiers" }
int f9(S &s) { int &r = *(s.a + 1); return r; }
int f10(S &s) { P2 &r = *(s.ap + 1); return r.x; }
int f11(S &s) { int &r = (s.ap + 1)->x; return r; }
int f12(S &s) { int &r = *(*(s.m + 1) + 1); return r; }
void f13(S &s) { take(*(s.a + 1)); }
int f14(S &s) { int &r = s.a[1]; return r; }  // { dg-error "cannot bind packed field" }
int f15(S &s) { int &r = 1[s.a]; return r; }  // { dg-error "cannot bind packed field" }
int f16(S &s) { int &r = *s.a; return r; }
void f17(S &s) { for (int x : s.a) (void)x; }  // { dg-error "cannot bind packed field" }
int f18(S &s) { auto l = [&r = s.i] { return r; }; return l(); }  // { dg-error "cannot bind packed field" }
// cpp-packed-ref-1224: a99929's findings 1-3 at 9f94d99b6c (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, its g7.cpp's
// run): a const array of a packed class binds a temporary, `*(s.a + 1)` and `(s.ap + 1)->x` a pointer's object, and a volatile packed
// field a const reference not at all; each line g++ refuses marked with its words
