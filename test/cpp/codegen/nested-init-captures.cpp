// An init-capture named in a lambda nested in the one that has it: captured there as a variable is, never the inner closure's own field.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
void nc1() { auto f = [x = 5, y = 7] { return [&] { return x * 10 + y; }(); }; auto g = [x = 5, y = 7] { return [=] { return y; }(); }; auto h = [x = 5, y = 7](auto k) { return [=](auto j) { return y * 100 + x * 10 + j; }(k); }; P(f(), g(), h(1), 0); }
void nc2() { auto f = [x = 5, y = 7] { return [y] { return y; }(); }; auto g = [x = 5, y = 7]() mutable { [&y] { y++; }(); return y; };  P(f(), g(), 0, 0); }
void nc4() { auto f = [x = 5, y = 7] { int z = 9; return [&] { return z * 100 + x * 10 + y; }(); }; auto g = [x = 5] { int z = 9; return [=] { return z * 10 + x; }(); }; P(g(), 0, 0, 0); }
void nc5() { auto g = [x = 5] { int z = 9; return [=] { return z * 10 + x; }(); }; auto h = [x = 5] { int z = 9; return [&] { z++; x; return z * 10 + x; }(); }; P(g(), h(), 0, 0); }
int main() { nc1(); nc2(); nc4(); nc5(); }
