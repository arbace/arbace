// cpp-macro-heads-1225: a definition the header lost asks for nothing until it is used
#include "dropped-definition.hpp"
extern "C" int printf(const char *, ...);
int main() { A<int>::M<char>::K<long> k; printf("%d\n", k.h()); }
