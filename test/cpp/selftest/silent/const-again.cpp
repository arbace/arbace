// cpp-span-assign-1224: a constant the code generator folds itself reads a const variable by its initializer analyzed again, which
// names a template's specialization, makes a closure or calls a builtin: libstdc++'s floating_to_chars.cc, a crash before
extern "C" int printf(const char *, ...);
template<class T> struct size { static constexpr int d = sizeof(T); };
template<class T> constexpr int var = sizeof(T);
template<class T> constexpr int fn(T x) { return x + 1; }
template<class T> concept Four = sizeof(T) == 4;
int nn = 3;
int branch(int x) { const bool b = size<int>::d == 4 && x > 2; const bool c = size<int>::d == 5 || Four<char>; if (b) return 1; return c ? 2 : 3; }
template<class T> int inst(T x) { const int k = size<T>::d * x; if (k > 11) return 6; switch (k) { case 4: return 5; case 8: return 7; } return k ? 8 : 9; }
int sw() { const int k = size<int>::d + 1; int r = 0; switch (k) { case 4: r = 1; break; case 5: r = 2; case 6: r += 10; break; default: r = 9; } return r; }
int clos() { const int k = [](int x) { return x + size<int>::d; }(3); const int m = __builtin_abs(-var<char>) + fn(2); int r = 0; if (k == 7) r += 1; if (m) r += 2; return r + (m ? k : 0); }
int stat() { const int a = var<int> * 2; static const int t[] = { a + 1, size<short>::d + a }; static const double q = a / 16.0; return t[0] * 100 + t[1] + (q == 0.5); }
int lam() { const int c = size<int>::d; auto m = [=](int x) { const int k = c * x; return k ? size<char>::d : 0; }; return m(1) + m(0); }
const int y = 0;
int hide() { const int y = 1; const int b = y; static int t[] = { b + 1 }; if (b) return t[0]; return -1; }
int main() { printf("%d %d %d %d %d %d %d %d %d %d\n", branch(nn), branch(1), inst(nn), inst(1), inst((short)4), sw(), clos(), stat(), lam(), hide()); }
