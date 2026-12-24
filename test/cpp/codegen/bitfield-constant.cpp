// a constant object of a class with bit-fields is constant-initialized: each field's low bits at its bit offset, an
// unnamed one's zero, a negative value's two's complement (D's fifth byte 0xc5); B the layout of const-conv's
#include <cstdio>
struct B { unsigned a : 4; unsigned long b : 5; unsigned c : 31; unsigned long e : 32; long f : 40; unsigned full : 32; };
constexpr B b = {7, 7, 7, 7, 7, 7};
struct D { int x; unsigned a : 3; int : 2; int b : 3; char ch; };
constexpr D d = {1, 5, -2, 'z'};
const B *pb() { return &b; }
const D *pd() { return &d; }
int main() { std::printf("%ld %d %d %d\n", (long)pb()->f, pd()->a, pd()->b, pd()->ch); }
