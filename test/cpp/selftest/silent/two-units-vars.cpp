// cpp-inline-vars-1224: unit2/two-units-vars.cpp the other unit: an inline variable is made and destroyed once over both (destroyed twice before, a class's static member template too), a header's own in each, a thread-local one once a thread; g++'s output
#include "two-units-vars.hpp"
extern "C" int printf(const char *, ...);
int other(); extern int fromb;
static int here = say("a", 1);
int main() { printf("main\n"); int r = tl; printf("tl %d %d\n", r, other()); printf("%d %d\n", fromb, used()); }
