// cpp-words-2-1224 (ab0c's j2): one function template of its name with __restrict below the top, compiled (cf1e2e309f had refused
// it); g++'s and clang++'s output
extern "C" int printf(const char *, ...);
template <class T> void smooth(int n, T *__restrict *__restrict u, const T *__restrict v) { for (int i = 0; i < n; i++) u[0][i] += v[i]; }
int main() { double a[2] = {1, 2}, c[2] = {5, 6}, *pa[1] = {a}; smooth(2, pa, c); printf("%g %g\n", a[0], a[1]); }
