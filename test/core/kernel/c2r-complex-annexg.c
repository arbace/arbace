/* Item 481's fix round (the non-author review's F4, its probes rv481-cx.c and rv481-cx2.c): _Complex of floating parts as
   gcc 15.2 and ci compute them (doc/c/SPEC.md §11.2; ci's cx-mul and cx-div, c2r's cx-annexg): a real operand by compound
   assignment, explicit casts, r - z, G.5.2.2's boxed zero's sign beside a NaN divisor part (la/lb pn: F1's NaN rule too),
   long double quotients near x87's ends (Smith's ratio past the least normal, a small dividend part scaled), and
   constant folds of long double complex values. Controls cx-neg (the boxed zero's sign lost), cx-rmin80 (the ratio's
   bound 2^-63: rmin80), cx-small (no second scaling: small-0, small-ab, small-ba), cx-fold-ld (a folded part through its
   double: lfold, lquo, lthird). gcc 15.2 at -O0 prints the probe's lines as ci (the queue's data/rv481-order; at -O2
   three differ in their last digit: gcc folds those quotients at compile time); rmin80, small-0, small-ab and small-ba are
   ci's, not yet run on gcc. A double's or a float's NaN prints without its sign (show, showf; the second fix round, the
   re-check's finding 4): Rust promises no sign for a NaN f64 or f32 arithmetic makes, and LLVM folds `inf * 0` positive at
   rustc -O where x86's is negative (z*(cx)2's fff8...); a long double's NaN, c2r_rt's software, keeps its sign.
   c2r-run: equal */
#include <stdio.h>

static void show(const char *what, double _Complex z) {
  unsigned long long r, i; double re = __real__ z, im = __imag__ z;
  __builtin_memcpy(&r, &re, 8); __builtin_memcpy(&i, &im, 8);
  if (re != re) r &= ~(1ULL << 63);          /* a double's NaN unsigned: its sign LLVM's at rustc -O (the head) */
  if (im != im) i &= ~(1ULL << 63);
  printf("%-10s %016llx %016llx\n", what, r, i);
}
static void showl(const char *what, long double _Complex z) {
  long double re = __real__ z, im = __imag__ z;
  unsigned long long a[2] = { 0, 0 }, b[2] = { 0, 0 };
  __builtin_memcpy(a, &re, 10); __builtin_memcpy(b, &im, 10);
  printf("%-10s %04x:%016llx %04x:%016llx\n", what, (unsigned)(a[1] & 0xffff), a[0], (unsigned)(b[1] & 0xffff), b[0]);
}
static void showf(const char *what, float _Complex z) {
  unsigned r, i; float re = __real__ z, im = __imag__ z;
  __builtin_memcpy(&r, &re, 4); __builtin_memcpy(&i, &im, 4);
  if (re != re) r &= ~(1U << 31);
  if (im != im) i &= ~(1U << 31);
  printf("%-10s %08x %08x\n", what, r, i);
}

int main(void) {
  volatile double vinf = __builtin_inf(), vnz = -0.0, vnan = __builtin_nan("");
  volatile long double linf = __builtin_infl(), lnz = -0.0L, lnan = __builtin_nanl("");
  double _Complex z;
  /* compound assignment with a real operand */
  __real__ z = vinf; __imag__ z = 1.0;
  z *= 2.0;
  show("z*=2.0", z);
  __real__ z = vinf; __imag__ z = 1.0;
  z *= 2;
  show("z*=2", z);
  __real__ z = vinf; __imag__ z = 1.0;
  z /= 2.0;
  show("z/=2.0", z);
  __real__ z = 3.0; __imag__ z = vnz;
  z += 1.0;
  show("z+=1", z);
  __real__ z = 3.0; __imag__ z = vnz;
  z -= 1.0;
  show("z-=1", z);
  long double _Complex lz;
  __real__ lz = linf; __imag__ lz = 1.0L;
  lz *= 2.0L;
  showl("lz*=2", lz);
  __real__ lz = 3.0L; __imag__ lz = lnz;
  lz += 1.0L;
  showl("lz+=1", lz);
  float _Complex fz;
  __real__ fz = (float)vinf; __imag__ fz = 1.0f;
  fz *= 2.0f;
  showf("fz*=2", fz);
  /* r - z: the imaginary part negated */
  double _Complex p;
  __real__ p = 3.0; __imag__ p = 0.0;
  show("1-p", 1.0 - p);
  __real__ lz = 3.0L; __imag__ lz = 0.0L;
  showl("1-lz", 1.0L - lz);
  /* explicitly complex: Annex G's product */
  __real__ z = vinf; __imag__ z = 1.0;
  show("z*(cx)2", z * (double _Complex)2.0);
  /* r / z: r + 0i's quotient */
  __real__ z = vinf; __imag__ z = vinf;
  show("1/z", 1.0 / z);
  __real__ lz = linf; __imag__ lz = linf;
  showl("1/lz", 1.0L / lz);
  /* an infinite divisor beside a negative NaN or -0: the sign of the boxed zero (G.5.2.2) */
  double _Complex a, b;
  __real__ a = 0.0; __imag__ a = -1.0; __real__ b = -vinf; __imag__ b = -vnan;
  show("a/b nn", a / b);
  __real__ b = -vinf; __imag__ b = vnan;
  show("a/b pn", a / b);
  long double _Complex la, lb;
  __real__ la = 0.0L; __imag__ la = -1.0L; __real__ lb = -linf; __imag__ lb = -lnan;
  showl("la/lb nn", la / lb);
  __real__ lb = -linf; __imag__ lb = lnan;
  showl("la/lb pn", la / lb);
  /* long double quotients near x87's ends */
  volatile long double t1 = 1e-4940L, t2 = 3e-4945L, d1 = 1e-30L;
  __real__ la = t1; __imag__ la = t2; __real__ lb = d1; __imag__ lb = d1;
  showl("tiny/eps", la / lb);
  __real__ la = 1.0L; __imag__ la = 2.0L; __real__ lb = 1e25L; __imag__ lb = 1.0L;
  showl("ratio-25", la / lb);
  __real__ la = 3.0L; __imag__ la = 7.0L; __real__ lb = 1.0L; __imag__ lb = 3e-30L;
  showl("ratio-30", la / lb);
  __real__ la = 1e-4935L; __imag__ la = 3e-10L; __real__ lb = 0.3L; __imag__ lb = 0.7L;
  showl("small-a", la / lb);
  __real__ la = 3e-10L; __imag__ la = 1e-4935L; __real__ lb = 0.7L; __imag__ lb = 0.3L;
  showl("small-b", la / lb);
  __real__ la = 3e-4945L; __imag__ la = 1.0L; __real__ lb = 2e-25L; __imag__ lb = 1e-25L;
  showl("eps-sub", la / lb);
  __real__ la = 1e4930L; __imag__ la = 1e4930L; __real__ lb = 1e4931L; __imag__ lb = 3e4931L;
  showl("big", la / lb);
  /* Smith's ratio d / c in (2^-16382, 2^-63): its first formula, b * (d / c), not d * (b / c) */
  __real__ la = 0.0L; __imag__ la = 1.1L; __real__ lb = 3.0L; __imag__ lb = 1e-30L;
  showl("rmin80", la / lb);
  /* a dividend part below the least normal (0 or subnormal), the divisor not below 2^-63: every part scaled by 2^63
     (Baudin and Smith's second test), no intermediate rounded to the subnormal grid */
  __real__ la = 0.0L; __imag__ la = 3e-4944L; __real__ lb = 1.0L; __imag__ lb = 0.3L;
  showl("small-0", la / lb);
  __real__ la = 1e-4945L; __imag__ la = 2e-4936L; __real__ lb = 0.7L; __imag__ lb = 0.3L;
  showl("small-ab", la / lb);
  __real__ la = 3e-4941L; __imag__ la = 1e-4940L; __real__ lb = 1.0L; __imag__ lb = 0.01L;
  showl("small-ba", la / lb);
  /* float: in double */
  float _Complex fa, fb;
  __real__ fa = 1e30f; __imag__ fa = 3e30f; __real__ fb = 1e-30f; __imag__ fb = 2e-30f;
  showf("f big/sm", fa / fb);
  /* ++ of a complex long double with an imaginary -0 */
  __real__ lz = 1.0L; __imag__ lz = lnz;
  lz++;
  showl("lz++", lz);
  /* constant folds of long double complex values (MPC's, each part correctly rounded) */
  showl("lfold", (1.1L + 2.2Li) * (3.3L + 4.7Li));
  showl("lquo", (1.1L + 2.2Li) / (3.3L + 4.7Li));
  showl("lthird", (1.0L + 1.0Li) / 3.0L);
  showf("ffold", (1.1f + 2.2fi) * (3.3f + 4.7fi));
  showf("fquo", (1.1f + 2.2fi) / (3.3f + 4.7fi));
  show("dquo3", (1.0 + 2.0i) / (3.0 + 0.0i));
  return 0;
}
