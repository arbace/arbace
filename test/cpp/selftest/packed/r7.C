struct Q { int i; int j = 2; void set(int v) { i = v; } int get() const { return i; } }; struct D : Q { int k = 3; }; struct N { int i; N(int v) : i(v) {} N(const N &o) : i(o.i + 100) {} }; struct S { char c; Q q __attribute__((packed)); D d __attribute__((packed)); Q a[2] __attribute__((packed)); }; struct T { char c; N n __attribute__((packed)); T(int v) : n(v) {} };
void f(S &s, const S &cs, volatile S &vs, S *ps, bool y) {
  Q &a = (Q &)s.d;  // { dg-error "cannot bind packed field" }
  const Q &b = (const Q &)s.d;
  Q &c = static_cast<Q &>(s.d);  // { dg-error "cannot bind packed field" }
  Q &d = (Q &)s.q;
  Q &&e = (Q &&)s.d;
  Q &g = (Q &)cs.q;
  volatile Q &h = static_cast<volatile Q &>(vs.q);
  volatile Q &i = vs.q;  // { dg-error "cannot bind packed field" }
  Q &j = s.a[1];  // { dg-error "cannot bind packed field" }
  Q &k = static_cast<Q &>(s.a[1]);
  Q &l = y ? s.q : s.a[0];  // { dg-error "cannot bind packed field" }
  Q &m = y ? static_cast<Q &>(s.q) : s.a[0];  // { dg-error "cannot bind packed field" }
  Q &n = y ? static_cast<Q &>(s.q) : static_cast<Q &>(s.a[0]);
  int &o = static_cast<Q &>(ps->q).i;
  int &q = ps->q.i;  // { dg-error "cannot bind packed field" }
  Q &r = *&ps->q;
  Q &t = const_cast<Q &>(cs.q);
  Q &u = reinterpret_cast<Q &>(s.d);
  const volatile Q &v = vs.q;  // { dg-error "cannot bind packed field" }
  D &w = static_cast<D &>(static_cast<Q &>(s.d));  // { dg-error "cannot bind packed field" }
  Q &x = (s.q);  // { dg-error "cannot bind packed field" }
  Q &z = (Q &)(s.d);  // { dg-error "cannot bind packed field" }
}
// cpp-packed-ref-1224: a99929's k4.C at aeddb546c3 (cpr/.tmp/from-main-reading/), each line g++ 15.2 at its pin refuses marked:
// a C-style cast of a class to an lvalue reference to its base binds as static_cast's does, reinterpret_cast takes the field, and
// a ?: of two packed lvalues of one type is packed
