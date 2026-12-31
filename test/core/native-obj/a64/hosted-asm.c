/* Our own writing: asm statements with operands in AArch64's vector registers (the class w).
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant-arm64: asm-narrow
 * nobj-mutant-arm64: asm-any
 */
double root(double x) { double r; __asm__("fsqrt %d0, %d1" : "=w"(r) : "w"(x)); return r; }
float rootf(float x) { __asm__ __volatile__("fsqrt %s0, %s0" : "+w"(x)); return x; }
double most(double a, double b) { __asm__("fmax %d[a], %d[a], %d[b]" : [a] "+w"(a) : [b] "w"(b)); return a; }
double tied(double a, double b, long *flags) { double r; long f; __asm__("fcmp %d3, %d0\n\tmrs %1, nzcv\n\tfadd %d0, %d0, %d3" : "=&w"(r), "=r"(f) : "0"(a), "w"(b) : "cc"); *flags = f; return r; }
long nearest(double x) { long n; __asm__("fcvtas %x0, %d1" : "=r"(n) : "w"(x)); return n; }
int whole(float x) { int n; __asm__("frintx %s1, %s1\n\tfcvtzs %w0, %s1" : "=r"(n), "+w"(x)); return n; }
long bits(double x) { long r; __asm__("fmov d5, %d1\n\tfmov %0, d5" : "=r"(r) : "w"(x) : "v5"); return r; }
double fused(double a, double b, double c, double *more) { double r, s; __asm__("fmadd %d0, %d2, %d3, %d4\n\tfnmsub %d1, %d2, %d3, %d4" : "=&w"(r), "=&w"(s) : "w"(a), "w"(b), "w"(c)); *more = s; return r; }
double kept(double x) { __asm__ __volatile__("" : "+w"(x)); return x; }
int ones(unsigned long x) { double t; __builtin_memcpy(&t, &x, 8); int n; __asm__("cnt %1.8b, %1.8b\n\taddv %b1, %1.8b\n\tfmov %w0, %s1" : "=r"(n), "+w"(t)); return n; }
struct held { float a[3]; double b; };
void member(struct held *h, int i) { __asm__("fadd %d0, %d0, %d1" : "+w"(h->b) : "w"((double) h->a[i++])); __asm__("fsqrt %s0, %s1" : "=w"(h->a[i]) : "w"(h->a[0] * 2)); }
double busy(double a, double b, double c) { double t = a * b, u = b * c; __asm__("fadd %d0, %d0, %d1" : "+w"(t) : "w"(u)); return t * u + a + b + c; }
void mixed(double x, long *at, long k, double *to) { __asm__("str %d2, %1\n\tadd %0, %0, %3\n\tstr %d2, %4" : "+r"(k), "=m"(*at) : "w"(x), "r"(k * 2), "Q"(*to) : "memory"); at[1] = k; }
/* register variables: the text names their registers itself */
double into(double y) { register double z __asm__("v3") = y; double r; __asm__("fadd %d0, d3, d3" : "=w"(r) : "w"(z)); return r; }
double out_of(double y) { register double z __asm__("v4"); __asm__("fmov d4, %d1" : "=w"(z) : "w"(y)); return z; }
double both_named(double a, double b) { register double x __asm__("d5") = a, y __asm__("d2") = b; __asm__("fsub d5, d5, d2" : "+w"(x) : "w"(y)); return x; }
float single_named(float a) { register float s __asm__("s6") = a; __asm__("fadd s6, s6, s6" : "+w"(s)); return s; }
double beside(double a, double b) { register double x __asm__("v0") = b; double r = a; __asm__("fsub %d0, %d0, d0" : "+w"(r) : "w"(x)); return r; }
double tied_named(double a) { register double x __asm__("v1") = a; register double y __asm__("v1"); __asm__("fadd d1, d1, d1" : "=w"(y) : "0"(x)); return y; }
