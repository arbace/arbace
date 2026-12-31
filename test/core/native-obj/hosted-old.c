/* Our own writing: definitions of the old style, whose floats arrive as doubles, and objects of complex types with an initializer.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: float-old
 * nobj-mutant-arm64: float-old
 */
struct pair { int a, b; };
struct mixed { double d; long l; };
struct many { long v[4]; };
double four(a, b, c, d) int a; float b; double c; float *d; { *d = b * 2; d = &b; return a + *d + c; }
int parts(p, m, n, c) struct pair p; struct mixed m; struct many n; signed char c; { return p.a * 1000 + p.b * 100 + (int) m.d * 10 + m.l + n.v[3] + c; }
float ninth(a, b, c, d, e, f, g, h, i, s, j) float a, b, c, d, e, f, g, h, i, j; short s; { j += i * 100; return a + b + c + d + e + f + g + h + j * s; }
struct pair swapped(p) struct pair p; { struct pair q; q.a = p.b; q.b = p.a; return q; }
_Complex double one = 1.0 + 2.0i;
struct holder { int k; _Complex double z; } held = { 1, 2.0 - 1.0i };
_Complex float three[3] = { 1.5f, 2.5if, 1.1f - 2.2if };
static const _Complex double minus = -3.0i; const _Complex double *where = &minus;
_Complex long double wide = 1.0L + 2.0il;
_Complex int whole = 3 + 4i;
_Complex double *local(void) { static _Complex double z = 0.1 + 0.2i * 3; z += 1; return &z; }
