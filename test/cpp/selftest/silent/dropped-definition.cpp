// cpp-macro-heads-1225: k.g() had been left to the linker, "undefined reference", its definition in the header dropped without a word
#include "dropped-definition.hpp"
extern "C" int printf(const char *, ...);
int main() { A<int>::M<char>::K<long> k; printf("%d\n", k.g()); }
