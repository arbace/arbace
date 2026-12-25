// cpp-vector-order-1225: a destructor that may throw, its own, a member's, a base's and a template's: what it throws is caught, noexcept says so. From selftest/silent.
extern "C" int printf(const char *, ...);
struct Thd { bool on; ~Thd() noexcept(false) { if (on) throw 5; } }; struct Q { ~Q() {} };
struct H1 { Thd t; ~H1() {} }; struct H2 { Thd t; }; struct H3 : Thd { Q q; H3(bool b) : Thd{b} {} ~H3() {} }; struct H4 { Thd t[2]; }; struct H5 { Thd t; ~H5() noexcept(true && noexcept(Q().~Q())); }; H5::~H5() noexcept(true && noexcept(Q().~Q())) { t.on = false; }
template <class T> struct H6 { T t; ~H6(); }; template <class T> H6<T>::~H6() {} struct V { virtual ~V() noexcept(false) {} }; struct H7 : V { Thd t; H7(bool b) : t{b} {} ~H7() override {} };
template <class T, class... A> void go(const char *n, A... a) { try { T t{a...}; } catch (int i) { printf("%s%d ", n, i); } }
int main() { try { H1 h{{true}}; } catch (int i) { printf("a%d ", i); } try { H2 h{{true}}; } catch (int i) { printf("b%d ", i); } go<H3>("c", true); try { H4 h{{{false}, {true}}}; } catch (int i) { printf("d%d ", i); } { H5 h{{true}}; }
  try { H6<Thd> h{{true}}; } catch (int i) { printf("e%d ", i); } try { V *v = new H7(true); delete v; } catch (int i) { printf("f%d ", i); } printf("%d%d%d%d%d%d\n", noexcept(H1{{false}}), noexcept(H2{{false}}), noexcept(H3(false)), noexcept(H4{}), noexcept(H6<Thd>{{false}}), noexcept(Q())); }
