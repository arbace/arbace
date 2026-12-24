// an inline variable of the global namespace with a dynamic initialization: its guard _ZGV1g, its name unmangled
#include <cstdio>
int f() { return 42; }
inline int g = f();
int main() { std::printf("%d\n", g); }
