extern "C" int printf(const char *, ...);
// block-scope extern rvalue and const references, the namespace's: g++ 15.2 prints 7
int z0 = 3; int &&z = static_cast<int &&>(z0);
int f() { extern int &&z; extern const int &k; return z + k; }
const int &k = 4;
int main() { printf("%d\n", f()); }
