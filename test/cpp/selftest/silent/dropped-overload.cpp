// cpp-headers-8-1224: q.c(1) had called c(double), 1 for 2, the header's better overload dropped without a word
#include "dropped-overload.hpp"
extern "C" int printf(const char *, ...);
int main() { Q q; printf("%d\n", q.c(1)); }
