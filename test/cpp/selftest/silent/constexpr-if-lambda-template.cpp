// cpp-ordinary-cures-1225: an if constexpr's condition in a lambda in a function template's body naming the template's constexpr
// local, k = sizeof(T): not captured, the closure's sizeof 1; a generic lambda too, whose condition depends on no parameter of its own
// (its sizeof left out: the definition's scan of a generic lambda captures every name its body has, k too)
extern "C" int printf(const char *, ...);
template <class T> int g(T) {
  constexpr int k = sizeof(T);
  auto d = [=] { if constexpr (k == 4) return 1; else return 2; };
  auto e = [=](auto x) { if constexpr (k == 4) return x; else return x + 1; };
  return d() * 1000 + e(3) * 100 + (int)sizeof(d) * 10;
}
int main() { printf("%d %d\n", g(1), g('c')); }
