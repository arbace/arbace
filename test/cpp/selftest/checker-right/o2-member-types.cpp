// a specialization that a member function's or a friend's type names is instantiated where it must be complete, not at the declaration ([temp.inst]/2)
namespace n1 {
template <class T> struct Box { T a[3]; }; struct X { int v; X *begin(Box<X> &b) { return b.a; } }; Box<X> b; int run() { b.a[0].v = 1; return 0; }
}
namespace n2 {
template <class T> struct Box { T a[3]; }; struct X { int v; friend X *begin(Box<X> *b) { return b->a; } friend int two(X (*)(Box<X>)) { return 2; } friend int three(Box<X>) { return 3; } }; Box<X> b; int run() { b.a[0].v = 1; return 0; }
}
namespace n3 {
template <class T> struct Box { T a[3]; int n; }; struct X { int v; X(const Box<X> &b, int); X() {} void m(Box<X>); Box<X> r(); operator Box<X>(); static int s(Box<X> &b) { return b.n + b.a[1].v; } friend Box<X> f(Box<X>); template <class T> int t(Box<X> &b, T) { return b.a[0].v; } }; Box<X> b; int run() { X x; x.t(b, 1); x.m(b); return X::s(b); }
}
namespace n4 {
template <class T> struct Box { T a[3]; }; struct X { int v; int m(Box<X> b) { return b.a[1].v; } Box<X> r(const Box<X> b) { return b; } static Box<X> s() { return {}; } struct In { int k(Box<X> b) { return b.a[0].v; } Box<In> *q; }; }; Box<X> b; int run() { X x; X::In i; b.a[0].v = i.k(b); return x.m(x.r(X::s())); }
}
namespace n5 {
template <class T> struct Box { T a[3]; int n; }; struct X { int v; Box<X> *q; Box<X> &r; const Box<X> *const c = nullptr; Box<X> *arr[2]; Box<X> *(*fp)(Box<X>); }; struct N { Box<N> *next; int k() { return next->a[0].k() + next->n; } }; Box<X> *b; int run() { N n{}; n.next = nullptr; return b ? b->n : 0; }
}
int main() { return 0; }
