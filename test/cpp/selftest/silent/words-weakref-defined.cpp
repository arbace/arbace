// cpp-words-2-1224 (ab0c's w3): weakref("t1") beside t1's definition calls it (12bca87c7f: LLVM's invalid redefinition of
// function 't1'); queued for g++
extern "C" int printf(const char *, ...); extern "C" int t1() { return 5; } static int w2() __attribute__((weakref("t1"))); int main() { printf("%d %d\n", w2(), t1()); }
