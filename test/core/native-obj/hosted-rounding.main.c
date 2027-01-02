int printf (const char *, ...);
struct pair { float a; double b; };
#define D(f) double f (void);
#define F(f) float f (void);
#define L(f) long double f (void);
#define I(f) int f (void);
#define DS D(third) D(sum) D(less) D(product) D(narrowl) D(of_long) D(of_ulong) D(by_names) D(by_steps) D(nought) D(exact_sum) D(compound) D(read_kept) D(own_static) D(part)
#define FS F(thirdf) F(narrow) F(narrowed) F(of_int) F(cast_int) F(by_const)
#define LS L(thirdl) L(suml) L(of_wide)
#define IS I(above) I(same) I(chosen) I(into) I(into_sum)
#define XS X(signs) X(plus0) X(minus0) X(from0) X(turned4) X(by_ten) X(by_eight) X(by_minus) X(twice) X(both)
#define X(f) double f (double);
DS FS LS IS XS
long exact (void); double turned (double, double), turned2 (double, double), turned3 (double, double), in_list (int), at_exit (int), picked (int); struct pair in_record (void); _Complex double cplx (void);
extern double first_value; extern float first_narrow;
static void mode (int m) { unsigned s = 0x1f80 | m << 13; unsigned short w = 0x37f | m << 10; __asm__ volatile ("ldmxcsr %0; fldcw %1" : : "m" (s), "m" (w)); }
static unsigned long long d (double x) { union { double d; unsigned long long l; } u; u.d = x; return u.l; }
static unsigned f (float x) { union { float d; unsigned l; } u; u.d = x; return u.l; }
static struct { unsigned long long r[80]; int n; } got;
static void put (unsigned long long v) { got.r[got.n++] = v; }
#undef D
#undef F
#undef L
#undef I
#undef X
#define D(x) put (d (x ()));
#define F(x) put (f (x ()));
#define L(x) { union { long double d; unsigned long long l[2]; } u; u.d = x (); put (u.l[0]); }
#define I(x) put (x ());
#define X(g) for (int k = 0; k < 4; k++) put (d (g (xs[k])));
int main (void)
{
  volatile double xs[4] = { 0.0, -0.0, 0.7, -3.3 };
  for (int m = 0; m < 4; m++) {
    got.n = 0; mode (m);
    DS FS LS IS
    put (exact ()); put (d (turned (xs[2], xs[2]))); put (d (turned2 (xs[2], xs[3]))); put (d (turned3 (xs[2], xs[3]))); put (d (in_list (0))); put (d (in_list (1))); put (d (in_list (2)));
    put (d (at_exit (3))); put (d (picked (0))); put (d (picked (1))); put (f (in_record ().a)); put (d (in_record ().b)); put (d (first_value)); put (f (first_narrow));
    { _Complex double c = cplx (); put (d (__real__ c)); put (d (__imag__ c)); }
    int n = got.n; mode (0);
    for (int i = 0; i < n; i++) printf ("%d %d %llx\n", m, i, got.r[i]);
    mode (m); got.n = 0; XS n = got.n; mode (0);
    for (int i = 0; i < n; i++) printf ("%d x%d %llx\n", m, i, got.r[i]);
  }
  return 0;
}
