// cpp-ordinary-cures-1225: an if constexpr's condition naming a constexpr array's element in a [=] lambda (a subscript of the array
// no odr-use of it, [basic.def.odr]/4-5) and a constexpr local in a lambda within a lambda: nothing captured, each closure's sizeof 1
extern "C" int printf(const char *, ...);
int main() {
  constexpr int a[] = {1, 2, 3}; constexpr int k = 3;
  auto d = [=] { if constexpr (a[1] == 2) return 5; else return 0; };
  auto o = [=] { auto i = [&] { if constexpr (k == 3 && a[2] == 3) return 6; else return 0; }; return i() * 10 + (int)sizeof(i); };
  printf("%d %zu %d %zu\n", d(), sizeof(d), o(), sizeof(o));
}
