// a pointer to noexcept function, a variable, among overloads by pointer type: the identity for the noexcept parameter, the function
// pointer conversion ([conv.fctptr]) for the other, an Exact Match both and the identity better ([over.ics.rank]/3.2.1); a pointer
// to a noexcept member function alike. By the standard: 2 2 1 | 2 1
extern "C" int printf(const char *, ...);
int g(int a) noexcept { return a + 1; }
int h(int a) { return a + 2; }
struct S { int m(int) noexcept { return 1; } int n(int) { return 2; } };
int ov(int (*)(int)) { return 1; }
int ov(int (*)(int) noexcept) { return 2; }
int mo(int (S::*)(int)) { return 1; }
int mo(int (S::*)(int) noexcept) { return 2; }
int main() {
  int (*np)(int) noexcept = g;
  int (*const cp)(int) noexcept = &g;
  int (*pp)(int) = h;
  int (S::*mp)(int) noexcept = &S::m;
  int (S::*mq)(int) = &S::n;
  printf("%d %d %d | %d %d\n", ov(np), ov(cp), ov(pp), mo(mp), mo(mq));
}
