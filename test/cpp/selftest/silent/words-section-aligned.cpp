// cpp-words-2-1224 (ab0c's r2): section on functions and a variable, aligned(64) on a function called and on a variable, in a
// unit that names no section's bounds and takes no aligned function's address: compiled as before (12bca87c7f had refused it);
// values by hand, queued for g++
extern "C" int printf(const char *, ...);
extern "C" { __attribute__((section(".text.hot"))) int hot(int x) { return x + 1; } } __attribute__((aligned(64))) int loop(int n) { int s = 0; for (int i = 0; i < n; i++) s += i; return s; } __attribute__((section(".data.cacheline_aligned"), aligned(64))) int counter = 4;
struct S { [[gnu::section(".text.unlikely")]] static int f() { return 3; } }; int main() { printf("%d %d %d %d\n", hot(1), loop(4), counter, S::f()); }
