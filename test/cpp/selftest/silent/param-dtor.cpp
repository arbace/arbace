// cpp-this-param-1224: the destructor of a by-value parameter that a braced list makes, its class from a header
#include "param-dtor.hpp"
int main(){ int r = f({4}); printf("%d\n", r); K k; printf("%d\n", k.m({5}, 1)); int (*p)(Nd2) = g; printf("%d\n", p({6})); printf("%d\n", h<int>({7})); Nd4 z[1] = {{{8}}}; printf("%d\n", z[0].q.c); }
int f(Nd b) { return b.c; } int g(Nd2 b) { return b.c; } int K::m(Nd1 a, int) { return a.c; }
