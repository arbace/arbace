// cpp-words-2-1224 (ab0c's j1): two overloads under __restrict below the top whose parameter lists differ without it, compiled
// (cf1e2e309f had refused them); g++'s and clang++'s output
extern "C" int printf(const char *, ...);
void add(int n, double *__restrict *__restrict u) { for (int i = 0; i < n; i++) u[0][i] += 1; } void add(int n, float *__restrict *__restrict u) { for (int i = 0; i < n; i++) u[0][i] += 2; }
int main() { double a[2] = {1, 2}, *pa[1] = {a}; float b[2] = {1, 2}, *pb[1] = {b}; add(2, pa); add(2, pb); printf("%g %g\n", a[1], b[1]); }
