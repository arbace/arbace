/* A small static function that gives a double, or a float, by a return out of a loop, written into its caller (--place-small): its value is kept in a slot of
   the float kind of its own, past the function's others and counted in the caller's frame. Numbered by the integer slots alone it lay past the frame's end.
   Our own writing.
   nobj-with: --hosted --regs off --place-small=60
   nobj-opts: -O1 -fno-inline
   nobj-ours: -finline
   nobj-absent: goes_[a-z]*$
   nobj-mutant: once-float */
#define TOLL { for (int i = a; i < b; i++) if (i * c > d) return x * 2.5 + i; return x - 1.0; }
static double goes_4(int a, int b, int c, int d, double x) TOLL
static double goes_5(int a, int b, int c, int d, int e, double x) { c += e; TOLL }
static double goes_6(int a, int b, int c, int d, int e, int f, double x) { c += e - f; TOLL }
static double goes_7(int a, int b, int c, int d, int e, int f, int g, double x) { c += e - f + g; TOLL }
static float goes_duty(int a, int b, int c, int d, float x) { for (int i = a; i < b; i++) if (i * c > d) return x * 0.1f; return x + 0.7f; }
#define SUM(call) (x * y + (y * 3 - (x * 7 + (y / 5 - (x + 11 + call)))))
double lodge_two(int a, int b, int c, int d, double x, double y) {
  long l1 = a * 3L, l2 = b * 5L, l3 = c * 7L, l4 = d * 11L;
  double r = goes_4(a, b, c, d, x) - goes_4(b, a, d, c, y);
  return r * 1000 + (l1 ^ l2 ^ l3 ^ l4);
}
double lodge_4(int a, int b, int c, int d, double x, double y) { return SUM(goes_4(a, b, c, d, x)); }
double lodge_5(int a, int b, int c, int d, double x, double y) { return SUM(goes_5(a, b, c, d, 6, x)); }
double lodge_6(int a, int b, int c, int d, double x, double y) { return SUM(goes_6(a, b, c, d, a, b, x)); }
double lodge_7(int a, int b, int c, int d, double x, double y) { return SUM(goes_7(a, b, c, d, a, b, c, x)); }
float lodge_duty(int a, int b, int c, int d, float x) { return goes_duty(a, b, c, d, x) + goes_duty(c, d, b, a, x); }
