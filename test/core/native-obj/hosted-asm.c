/* Our own writing: asm statements with operands in the registers of floats: a vector register, and the two on top of the x87 stack.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: asm-swapped
 * nobj-mutant: asm-left
 * nobj-mutant: float-named
 */
double root(double x) { double r; __asm__("sqrtsd %1, %0" : "=x"(r) : "x"(x)); return r; }
float rootf(float x) { __asm__ __volatile__("sqrtss %0, %0" : "+x"(x)); return x; }
double most(double a, double b) { __asm__("maxsd %[b], %[a]" : [a] "+x"(a) : [b] "xm"(b)); return a; }
double tied(double a, double b, int *flags) { double r; long f; __asm__("ucomisd %3, %0\n\tpushfq\n\tpopq %1\n\taddsd %3, %0" : "=&x"(r), "=r"(f) : "0"(a), "x"(b) : "cc"); *flags = f & 0x45; return r; }
long bits(double x) { long r; __asm__("movq %1, %%xmm0\n\tmovq %%xmm0, %0" : "=r"(r) : "x"(x) : "xmm0"); return r; }
long whole(long double x) { long r; __asm__("fistpll %0" : "=m"(r) : "t"(x) : "st"); return r; }
long double turned(long double x, long double y) { long double r; __asm__("fpatan" : "=t"(r) : "0"(x), "u"(y) : "st(1)"); return r; }
long double left(long double x, long double y) { unsigned short s; do __asm__("fprem; fnstsw %%ax" : "+t"(x), "=a"(s) : "u"(y)); while (s & 0x400); return x; }
double both(double x, double *cosine) { double s, c; __asm__("fsincos" : "=t"(c), "=u"(s) : "0"(x)); *cosine = c; return s; }
struct held { float a[3]; double b; };
void member(struct held *h, int i) { __asm__("addsd %1, %0" : "+x"(h->b) : "x"((double) h->a[i++])); __asm__("sqrtss %1, %0" : "=x"(h->a[i]) : "x"(h->a[0] * 2)); }
double busy(double a, double b, double c) { double t = a * b, u = b * c; __asm__("addsd %1, %0" : "+x"(t) : "x"(u)); return t * u + a + b + c; }
/* variables with a register of their own, which the text calls by its name */
double named_in(double y, double r) { register double z __asm__("xmm3") = y; __asm__("addsd %%xmm3, %0" : "+x"(r) : "x"(z)); return r; }
double named_out(double a, double b) { register double r __asm__("xmm4"); double s; __asm__("movapd %2, %%xmm4\n\tsubsd %3, %%xmm4\n\tmovapd %%xmm4, %1" : "=&x"(r), "=&x"(s) : "x"(a), "x"(b)); return r * 16 + s; }
float named_both(float a, float b) { register float x __asm__("xmm1") = a, y __asm__("xmm0") = b, z __asm__("xmm9"); __asm__("movaps %%xmm1, %%xmm9\n\tdivss %%xmm0, %%xmm9" : "=x"(z) : "x"(x), "x"(y)); return z; }
