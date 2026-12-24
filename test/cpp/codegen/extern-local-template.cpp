extern "C" int printf(const char *, ...);
// an instantiated function template's block-scope extern declaration, the namespace's variable: g++ 15.2 prints 3
int z = 3;
template <class T> T f() { extern int z; return T(z); }
int main() { printf("%d\n", f<int>()); }
