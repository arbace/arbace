// a call of a function declared with GNU's error attribute: g++'s and clang's error at -O0 (the GCC manual's "Common Function
// Attributes": "the call is not removed by dead code elimination or other optimizations")
#include <stdio.h>
extern "C" int f() __attribute__((error("f must not be called")));
extern "C" int f() { return 1; }
int main() { printf("%d\n", f()); return 0; }
