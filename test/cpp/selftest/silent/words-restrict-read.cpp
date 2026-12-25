// cpp-words-2-1224 (ab0c's r1): __restrict below the top of a declaration's type merely read -- parameters, a typedef, a member,
// the types not told apart -- compiled as before (main builds it; 12bca87c7f had refused it); values by hand, the program queued
// for g++
extern "C" int printf(const char *, ...);
void add(int n, double *__restrict *__restrict u, double *__restrict const *v) { for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) u[i][j] += v[i][j]; }
typedef char *__restrict *RP; int g(RP p) { return **p; }
struct M { double *__restrict *rows; }; long conv(const char *__restrict s, char *__restrict *__restrict e) { *e = (char *)s + 1; return *s - '0'; }
int main() { double a[2] = {1, 2}, b[2] = {3, 4}; double *u[2] = {a, b}, *v[2] = {b, a}; add(2, u, v); char c[] = "7x"; char *e; long k = conv(c, &e); printf("%g %g %ld %d\n", a[0], b[1], k, (int)(e - c)); }
