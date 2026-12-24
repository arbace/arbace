// cpp-diff-6-1224: C++20's rewritten candidates of x != y, the reversed ones among them, [over.match.oper]/3.4: `3 != n` of
// `bool operator==(N, int)`, had been "no match for 'operator!='"; and the non-members past a class's own operator==, /3.2.
struct N { int v; };
bool operator==(N a, int k) { return a.v == k; }
struct Q {
  bool operator==(const Q &) const;
  bool a() { N n{3}; return 3 == n; }
  bool b() { N n{3}; return n != 3; }
  bool c() { N n{3}; return 3 != n; }
};
struct M { int v; bool operator==(int) const; };
bool d(M m) { return 3 != m; }
namespace ns { struct D { int v; }; bool operator==(D, long); }
bool e(ns::D x) { return 3 != x; }
struct Z { int v; };
bool f(Z z) { return 3 != z; } // { dg-error "" }
struct Y { int v; };
bool operator==(Y, Y);
bool g(Y y) { return 3 != y; } // { dg-error "" }
struct X { int v; };
bool operator==(X, int);
bool operator!=(X, int);
bool h(X x) { return 3 != x; } // { dg-error "" }
