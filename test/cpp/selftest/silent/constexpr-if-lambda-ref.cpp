// cpp-ordinary-cures-1225: an if constexpr's condition in a [&] lambda naming a constexpr local of the enclosing function: no odr-use,
// not captured, its constant read; the closure's sizeof 1
extern "C" int printf(const char *, ...);
int main() {
  constexpr int k = 3;
  auto d = [&] { if constexpr (k == 3) return 5; else return 0; };
  auto e = [&] { if constexpr (k != 3) return 5; else return 7; };
  printf("%d %zu %d %zu\n", d(), sizeof(d), e(), sizeof(e));
}
