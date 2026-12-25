// cpp-words-1224: decltype((x)) of a member under [*this], and of a capture of a generic lambda or one with an explicit object parameter
extern "C" int printf(const char *, ...);
int ov(int &) { return 1; } int ov(const int &) { return 3; } int ov(volatile int &) { return 2; } int ov(const volatile int &) { return 4; }
#define OD(e) ov(static_cast<decltype((e)) &>(const_cast<int &>(e)))
struct K { int m; struct N { int q; void f(K &k) const { auto a = [*this]() mutable { return OD(q) * 10 + ov(q); }; auto b = [this] { return OD(q); }; printf("%d %d|", a(), b()); auto c = [* this](auto) { return OD(q); }; printf("%d|", c(1)); } void g(K &k) { auto a = [*this]() mutable { auto b = [*this] { return OD(q); }; auto c = [this] { return OD(q); }; return b() * 10 + c(); }; auto d = [*this] { auto b = [*this]() mutable { return OD(q) * 10 + ov(q); }; return b(); }; printf("%d %d|", a(), d()); } };
  void v() volatile { auto a = [this] { return OD(m); }; printf("%d\n", a()); } };
int main() { K k{1}; const K::N c{2}; c.f(k); K::N n{3}; n.g(k); k.v(); int i = 5;
  auto l1 = [j = i](auto a) { return ov(static_cast<decltype((j))>(const_cast<int &>(j))); }; auto l2 = [j = i](auto a) mutable { return ov(static_cast<decltype((j))>(j)); }; auto l3 = [i](this auto self, int a) { return ov(static_cast<decltype((i))>(const_cast<int &>(i))); }; auto l4 = [i](this const auto &self, int a) { return ov(static_cast<decltype((i))>(const_cast<int &>(i))); };
  printf("%d %d %d %d\n", l1(1), l2(1), l3(1), l4(1)); }
