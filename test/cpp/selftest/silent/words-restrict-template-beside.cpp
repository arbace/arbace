// cpp-words-2-1224 (the mutant of words-restrict-template-alone): beside the template a function of its name, refused by name
extern "C" int printf(const char *, ...);
template <class T> void smooth(int n, T *__restrict *__restrict u, const T *__restrict v) { for (int i = 0; i < n; i++) u[0][i] += v[i]; }
void smooth(int n, double **u, const double *v) { u[0][0] = 99; }
int main() { double a[2] = {1, 2}, c[2] = {5, 6}, *pa[1] = {a}; smooth(2, pa, c); printf("%g %g\n", a[0], a[1]); }
