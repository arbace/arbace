/* Our own writing: where System V puts what a program seldom passes: two x87 values given back, a value of 16 bytes among a variadic function's further ones, an array of no
 * elements beside a float.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: x87-hidden
 * nobj-mutant: va-half
 * nobj-mutant: no-elements
 * nobj-mutant-arm64: aggr-none
 * nobj-mutant-arm64: vec-half
 * nobj-mutant-arm64: aggr-shared
 * nobj-mutant: no-elements-far
 */
typedef __builtin_va_list list;
extern _Complex long double theirs(long double, int);
extern long sums(int, list);
_Complex long double ours(long double a, int k) { return a * k + (a + k) * 1.0il; }
long double asked(long double a) { _Complex long double c = theirs(a, 3); return __real__ c * 100 + __imag__ c; }
long passed(int n, double d, ...) { list l; long r; __builtin_va_start(l, d); r = sums(n, l); __builtin_va_end(l); return r + (long) d; }
static double within(int n, ...) { list l; double r = 0; __builtin_va_start(l, n); while (n--) r = r * 10 + __builtin_va_arg(l, double); __builtin_va_end(l); return r; }
double once(double *p) { return within(3, p[0], p[1], p[2]); }
struct tail { float f; int none[0]; };
struct floats { float f; float none[0]; };
struct two { float a, b, c; struct { int k; float g; } none[0]; };
struct split { float a; struct { float f; int k; } none[0]; };
struct inner { float a; struct { short none[0][2]; } in; };
float tail(struct tail s) { return s.f; }
struct tail give_tail(float f) { struct tail s; s.f = f; return s; }
float floats(struct floats s, struct tail t) { return s.f * 10 + t.f; }
float two(struct two s) { return s.a * 100 + s.b * 10 + s.c; }
float split(struct split s) { return s.a; }
struct far { int f; struct { int x[6]; } n[0]; };
struct near { int f; struct { int x[3]; } n[0]; };
struct wide { long f; struct { int x[6]; } n[0]; };
struct rows { float f; char n[0][13]; };
int fars(int a, struct far f, int b, struct near n, struct wide w, struct rows r) { return a + f.f * 10 + b * 100 + n.f * 1000 + (int) w.f * 10000 + (int) r.f * 100000; }
struct far give_far(int k) { struct far f; f.f = k; return f; }
float inner(struct inner s) { return s.a; }
extern float take(struct tail, struct two, struct split, struct inner);
float give(float f) { struct tail a; struct two b; struct split c; struct inner d; a.f = f; b.a = f + 1; b.b = f + 2; b.c = f + 3; c.a = f + 4; d.a = f + 5; return take(a, b, c, d); }
/* an aggregate the function called writes in: its copy, not the caller's */
struct five { long v[5]; };
extern long spoil(struct five);
long kept(const struct five *p) { struct five a = *p; long r = spoil(a); return r * 100 + a.v[0] * 10 + a.v[4]; }
long spoiled(struct five a) { long r = a.v[0] + a.v[4]; volatile long *q = a.v; q[0] = 9; q[4] = 9; return r + q[0]; }
