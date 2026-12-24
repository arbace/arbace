// GNU's error attribute on an explicit specialization's declaration, then its definition (a9a3's C1, e7-spec.cpp): a call of
// g<int> refused, g++ 15.2's and clang++ 23's "call to 'g<int>' declared with attribute error" (the queue's f.txt); before, taken
#include <stdio.h>
template <class T> int g(T) { return 1; }
template <> int g<int>(int) __attribute__((error("no g<int>")));
template <> int g<int>(int) { return 2; }
int main() { printf("%d\n", g(1.0)); printf("%d\n", g(1)); return 0; }
