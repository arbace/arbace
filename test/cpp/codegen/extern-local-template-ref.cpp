extern "C" int printf(const char *, ...);
// an instantiated function template's block-scope extern reference, the namespace's: g++ 15.2 prints 3
int z0 = 3; int &z = z0;
template <class T> T f() { extern int &z; return T(z); }
int main() { printf("%d\n", f<int>()); }
