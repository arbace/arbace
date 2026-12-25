// cpp-words-2-1224 (the dropped words' algf): GNU's aligned(N) on a function is carried (LLVM's align N, gcc's attribute in gen.c), and a
// function pointer converted to an integer refused by name in a unit that aligns a function, the core's run placing none at N (ab0c's j3)
extern "C" int printf(const char *, ...); typedef unsigned long ul; typedef decltype(nullptr) np;
__attribute__((aligned(256))) int f() { return 1; } int g() __attribute__((aligned(128))); int g() { return 2; } [[gnu::aligned(512)]] int h() { return 3; } struct S { __attribute__((aligned(256))) int m() { return 4; } }; template <class T> __attribute__((aligned(256))) int t(T) { return 5; }
int main() { S s; printf("%lu %lu %lu %lu %d\n", (ul)&f % 256, (ul)&g % 128, (ul)&h % 512, (ul)(int (*)(int))&t<int> % 256, s.m()); }
