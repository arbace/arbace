// cpp-ordinary-cures-1225: an if constexpr's condition in a [=] lambda naming a constexpr local of the enclosing function: no odr-use,
// so not captured ([basic.def.odr]/5, [expr.prim.lambda.capture]/7), read as its constant, the closure's sizeof 1; had been refused,
// "not a constant: this outside a member's evaluation". Controls: k odr-used by &k is captured, and a variable m the branch reads
extern "C" int printf(const char *, ...);
int main() {
  constexpr int k = 3; int m = 4;
  auto d = [=] { if constexpr (k == 3) return 5; else return 0; };
  auto e = [=] { if constexpr (k == 3) { const int *p = &k; return *p; } else return 0; };
  auto f = [=] { if constexpr (k != 3) return 0; else return m; };
  printf("%d %zu %d %zu %d %zu\n", d(), sizeof(d), e(), sizeof(e), f(), sizeof(f));
}
