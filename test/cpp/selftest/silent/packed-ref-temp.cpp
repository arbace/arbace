// cpp-packed-ref-1224: a const reference or an rvalue reference bound to a packed field binds a temporary of its value, as g++ 15.2
// makes it (need_temporary_p; -O0 and -O2 alike, the queue's 6ae1a43b83: `2 3 10 5 12`, `14 7`, `9`); clang++ 23 binds the field
// itself (`10 11 12 13 14`, `7 8`, `9`). The code generator refuses the packed layout by name (packed-ref-temp.refused); sema's temporaries
// are in place for the day it is lifted, and this row then shows them
#include <cstdio>
struct __attribute__((packed)) S { char c; int i; double d; int a[2]; };
struct V { int v; V(int x) : v(x) {} };
void byc(const int &r, S &s) { s.i = 7; std::printf("%d ", r); }
void byr(int &&r, S &s) { s.i = 8; std::printf("%d ", r); }
int main() {
  S s{1, 2, 3.0, {4, 5}};
  const int &r1 = s.i; s.i = 10; std::printf("%d ", r1);
  const double &r2 = s.d; s.d = 11.0; std::printf("%g ", r2);
  int &&r3 = static_cast<int &&>(s.i); s.i = 12; std::printf("%d ", r3);
  const int &r4 = s.a[1]; s.a[1] = 13; std::printf("%d ", r4);
  const int &r5 = true ? s.i : s.a[0]; s.i = 14; std::printf("%d\n", r5);
  byc(s.i, s); byr(static_cast<int &&>(s.i), s); std::printf("\n");
  const char &r6 = s.c; s.c = 9; std::printf("%d\n", r6);
  return 0;
}
