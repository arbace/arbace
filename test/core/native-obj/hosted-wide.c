/* Our own writing: numbers of 128 bits to and from floating values, which gcc leaves to libgcc.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-no-steps-arm64: its program takes minutes a step at a time
 * nobj-mutant: wide-sticky
 * nobj-mutant-arm64: wide-sticky
 */
typedef __int128 s; typedef unsigned __int128 u;
double sd(s x) { return x; } double ud(u x) { return x; } float sf(s x) { return x; } float uf(u x) { return x; } long double sl(s x) { return x; } long double ul(u x) { return x; }
s ds(double x) { return x; } u du(double x) { return x; } s fs(float x) { return x; } u fu(float x) { return x; } s ls(long double x) { return x; } u lu(long double x) { return x; }
u mixed(u a, double b, long double *c) { a += b; a *= 1.5; *c += a; return a; }
