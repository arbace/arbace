/* -frounding-math: what the running program's rounding mode decides is left to it; a static object's first value, an exact result and what no mode changes may be known before.
   nobj-with: --hosted
   nobj-opts: -frounding-math
   nobj-mutant: rounds-known */
double third (void) { return 1.0 / 3.0; }
double sum (void) { return 0.1 + 0.2; }
double less (void) { return 0.1 - 0.7; }
double product (void) { return 0.1 * 0.3; }
float thirdf (void) { return 1.0f / 3.0f; }
long double thirdl (void) { return 1.0L / 3.0L; }
long double suml (void) { return 0.1L + 0x1p-70L; }
float narrow (void) { return 0.1; }
float narrowed (void) { return (float) 0.7L; }
double narrowl (void) { return 0.1L; }
float of_int (void) { return 16777217; }
double of_long (void) { return 9007199254740993L; }
double of_ulong (void) { return 18446744073709551615UL; }
long double of_wide (void) { return 18446744073709551615UL; }
float cast_int (void) { return (float) 123456789; }
double by_names (void) { double x = 1, y = 10; return x / y; }
double by_steps (void) { double x = 1; x /= 3; x *= 3; x -= 1; return x; }
float by_const (void) { const float a = 2, b = 3; return a / b; }
double nought (void) { return 1.0 - 1.0; }
double signs (double x) { return x - x; }
double plus0 (double x) { return x + 0.0; }
double minus0 (double x) { return x - 0.0; }
double from0 (double x) { return 0.0 - x; }
double turned (double x, double y) { return -(x - y); }
double turned2 (double x, double y) { return -x - y; }
double turned3 (double x, double y) { return -(x / y); }
double turned4 (double x) { return -x / 3; }
double by_ten (double x) { return x / 10; }
double by_eight (double x) { return x / 8; }
double by_minus (double x) { return x * -1.0; }
double twice (double x) { return (x + 0.1) - (x + 0.1); }
double both (double x) { return (x * 0.1) + (x * 0.1); }
int above (void) { return 1.0 / 3.0 > 0.3333333333333333; }
int same (void) { return 0.1 + 0.2 == 0.3; }
int chosen (void) { if (0.1f + 0.2f > 0.3f) return 1; return 2; }
int into (void) { return (int) (0.1 * 30); }
int into_sum (void) { return (int) (0.9999999999999999 + 0.0000000000000001); }
long exact (void) { return (long) (0.5 + 0.25 * 6); }
double exact_sum (void) { return 0.5 + 0.25; }
double compound (void) { return 3 * 0.1 + 1; }
double in_list (int i) { double a[3] = { 1.0 / 3, 0.1 + 0.7, 2.0 / 7 }; return a[i]; }
struct pair { float a; double b; } in_record (void) { struct pair p = { 0.1 * 3, 1.0 / 7 }; return p; }
static const double kept = 1.0 / 3; double read_kept (void) { return kept; }
double first_value = 2.0 / 3; float first_narrow = 0.1 + 0.2;
double own_static (void) { static double s = 1.0 / 9; return s; }
double at_exit (int n) { double t = 0; for (int i = 0; i < n; i++) t += 1.0 / 3.0; return t; }
double picked (int c) { return c ? 1.0 / 3 : 0.1 + 0.2; }
_Complex double cplx (void) { return (1.0 + 2.0i) * 0.1; }
double part (void) { return __real__ ((1.0 + 2.0i) * (0.1 + 0.3i)); }
