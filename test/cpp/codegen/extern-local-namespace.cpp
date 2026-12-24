extern "C" int printf(const char *, ...);
// a block-scope extern declaration in a namespace's function names that namespace's variable, not the global one: g++ 15.2
// prints 2 5
int z = 1;
namespace n { int z = 2; int f() { extern int z; return z; } int h() { extern int &q; return q; } int w = 5; int &q = w; }
int main() { printf("%d %d\n", n::f(), n::h()); }
