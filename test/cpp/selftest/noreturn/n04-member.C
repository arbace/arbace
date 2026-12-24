// [dcl.attr.noreturn]/1: a member's first declaration, the one in its class, says [[noreturn]] if any does
struct S {
  void m();
  [[noreturn]] void ok();
  __attribute__((noreturn)) void gnu();
  static void st(int);
  void c() const; [[noreturn]] void c();
  void o(int); [[noreturn]] void o(char);
  [[noreturn]] void p(); void p() const;
  void q(); void q(int);
  void r(int); void r();
  void op();
  template <class T> void t(T);
  template <class T> [[noreturn]] void u(T);
  S(); [[noreturn]] S(int); [[noreturn]] void operator()(int); void operator+(int);
  ~S();
};
[[noreturn]] void S::m() { for (;;); } // { dg-error "first declaration was not" }
[[noreturn]] void S::ok() { for (;;); }
[[noreturn]] void S::gnu() { for (;;); }
[[noreturn]] void S::st(int) { for (;;); } // { dg-error "first declaration was not" }
[[noreturn]] void S::c() { for (;;); }
[[noreturn]] void S::o(char) { for (;;); }
[[noreturn]] void S::p() { for (;;); }
[[noreturn]] void S::q(int) { for (;;); } // { dg-error "first declaration was not" }
[[noreturn]] void S::q() { for (;;); } // { dg-error "first declaration was not" }
[[noreturn]] void S::operator()(int) { for (;;); }
void S::op() { for (;;); }
__attribute__((noreturn)) void S::r() { for (;;); }
template <class T> [[noreturn]] void S::t(T) { for (;;); } // { dg-error "first declaration was not" }
template <class T> [[noreturn]] void S::u(T) { for (;;); }
template <class T> struct X { void m(); [[noreturn]] void k(); };
template <class T> [[noreturn]] void X<T>::m() { for (;;); } // { dg-error "first declaration was not" }
template <class T> [[noreturn]] void X<T>::k() { for (;;); }
