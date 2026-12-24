// cpp-headers-8-1224: the header of dropped-overload, its lost overload not asked for: no refusal; a closure made by a macro in the header
#include "dropped-overload.hpp"
extern "C" int printf(const char *, ...);
int main() { Q q; printf("%d %d\n", q.d(3), lm()); }
