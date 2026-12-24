// cpp-words-2-1224 (ab0c's third reading): one function template declared, then defined under other parameters' names, __restrict
// below the top: one template, compiled (2599351717 had refused it as another function beside it, T's text against U's);
// values by hand
extern "C" int printf(const char *, ...);
template <class T> void sm(int n, T *__restrict *__restrict u);
template <class U> void sm(int n, U *__restrict *__restrict u) { for (int i = 0; i < n; i++) u[0][i] *= 2; }
int main() { double a[2] = {1.5, 2}, *pa[1] = {a}; sm(2, pa); printf("%g %g\n", a[0], a[1]); }
