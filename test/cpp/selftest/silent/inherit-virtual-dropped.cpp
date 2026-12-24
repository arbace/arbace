// cpp-inherit-virtual-1224: main's dropped.cpp (the queue's 27d8d5ab08): an inherited constructor called as a base's, its dropped
// arguments a non-trivial class and a trivial one, no visible effect (g++ does not evaluate them, clang++ evaluates and drops them)
extern "C" int printf(const char *, ...);
struct Q { int v; Q(int x) : v(x) {} Q(const Q &o) : v(o.v) {} ~Q() {} };
struct BQ { int s; BQ() : s(-1) {} BQ(Q q, int n) : s(q.v + n) {} };
struct VQ : virtual BQ { using BQ::BQ; };
struct EQ : VQ { EQ(int n) : VQ(Q(n), n) { printf("EQ "); } };
struct T { int a, b; };
struct BT { int s; BT() : s(-1) {} BT(T t, int n) : s(t.a + t.b + n) {} };
struct VT : virtual BT { using BT::BT; };
struct ET : VT { ET(int n) : VT(T{n, n}, n) { printf("ET "); } };
int main() { { EQ e(5); printf("| %d\n", e.s); } { ET e(5); printf("| %d\n", e.s); } VT v(T{1, 2}, 3); printf("%d\n", v.s); }
