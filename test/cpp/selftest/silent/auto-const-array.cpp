// cpp-native-ordinary-1225: `const auto &r = a` and `const auto *p = &a` of an `int a[2]` have const elements, [basic.type.qualifier]/3 with
// [dcl.type.auto.deduct]: k(r) had chosen k(int *) without a word, the array type itself const and its elements not. volatile likewise.
extern "C" int printf(const char *, ...);
int k(const int *) { return 1; }
int k(int *) { return 2; }
int k(volatile int *) { return 3; }
int k(const volatile int *) { return 4; }
struct S { int a[2]; int g() const { const auto &r = a; auto &s = a; return k(r) * 10 + k(s); } };
int main() {
  int q[2] = {1, 2}, m[2][3] = {}, i = 1;
  const auto &r = q; volatile auto &v = q; const volatile auto &w = q; const auto *p = &q; volatile auto *vp = &i;
  printf("%d %d %d %d %d %d\n", k(r), k(&r[0]), k(v), k(w), k(*p), k(vp));
  const auto &[x, y] = q; const auto &mr = m;
  for (const auto &e : m) printf("%d ", k(e));
  S s{};
  printf("%d %d %d\n", k(&x), k(mr[1]), s.g());
}
