/* queue 887's third round (item 310): a postfix ++ or -- of a complex value yields the value before the step (C17
   6.5.2.4p2; GNU's complex integer types likewise), and the step adds 1 or -1 to the real part. ci's builder saved a
   postfix's old value by its node, and a complex value's node is its place's address (node kind :m), read after the
   store: every complex postfix's value was the new one (`_Complex int i = 1i, a = i++;` gave __real__ a 1). Found by
   887's c2r-complex-incdec.c, whose Rust printed C's answer.
   Self-checking: status 0 when ci agrees with gcc 15.2's values (x86-64; ci-cplx-postfix's and c2r-complex-incdec.c's
   first form recorded by gcc at -O0 and -O2 on the main host, 2026-12-21; the rest worked out by 6.5.2.4's rule), 1..N
   the first check that failed, its line printed. */
#include <stdio.h>

typedef _Complex unsigned char cuc;
typedef _Complex signed char csc;
typedef _Complex int ci;
typedef _Complex long long cll;
typedef _Complex double cd;
typedef _Complex float cf;

static int fails, n;
static void eq(const char *s, long long re, long long im, long long wre, long long wim) {
  n++;
  if (re != wre || im != wim) {
    printf("%d %s: %lld %lld, gcc %lld %lld\n", n, s, re, im, wre, wim);
    if (!fails) fails = n;
  }
}
static void feq(const char *s, double re, double im, double wre, double wim) {
  n++;
  if (re != wre || im != wim) {
    printf("%d %s: %g %g, gcc %g %g\n", n, s, re, im, wre, wim);
    if (!fails) fails = n;
  }
}
#define CHK(s, x, wre, wim) do { __typeof__(x) v_ = (x); eq(s, __real__ v_, __imag__ v_, wre, wim); } while (0)
#define FCHK(s, x, wre, wim) do { __typeof__(x) v_ = (x); feq(s, __real__ v_, __imag__ v_, wre, wim); } while (0)

static ci id(ci x) { return x; }
static cd did(cd x) { return x; }

struct S { int k; ci c; cd d; };

static void ints(void) {
  /* ci-cplx-postfix.c's cases (gcc: "0 1 / 2 2") */
  ci i = 0 + 1i;
  ci a = i++;
  CHK("int a = i++", a, 0, 1);
  CHK("int i after i++", i, 1, 1);
  i = 2 + 1i;
  ci c = i--;
  CHK("int c = i--", c, 2, 1);
  CHK("int i after i--", i, 1, 1);
  /* c2r-complex-incdec.c's first form (gcc: "int 0 2 2 1 1", "int 2 0 0 1") */
  ci j = 0 + 1i;
  ci ja = j++;
  ci jb = ++j;
  CHK("int ja = j++", ja, 0, 1);
  CHK("int jb = ++j", jb, 2, 1);
  ci jc = j--;
  ci jd = --j;
  CHK("int jc = j--", jc, 2, 1);
  CHK("int jd = --j", jd, 0, 1);
  CHK("int j", j, 0, 1);
  /* the value used where it stands: an argument, __real__ of it, a sum */
  ci k = 5 + 2i;
  CHK("int id(k++)", id(k++), 5, 2);
  CHK("int k after id(k++)", k, 6, 2);
  n++;
  { int r = __real__ (k--); if (r != 6) { printf("%d int __real__ (k--): %d, gcc 6\n", n, r); if (!fails) fails = n; } }
  CHK("int k after __real__ (k--)", k, 5, 2);
  CHK("int k++ + 0", (ci) (k++ + (ci) 0), 5, 2);
  CHK("int k after k++ + 0", k, 6, 2);
  /* in a loop: the sum of the old values 0, 1, 2 */
  ci t = 0;
  long long sum = 0;
  for (int m = 0; m < 3; m++) sum += __real__ (t++);
  CHK("int t after three t++", t, 3, 0);
  CHK("int sum of t++", (ci) sum, 3, 0);
  /* long long */
  cll l = -1 + 9i;
  cll lv = l++;
  CHK("llong lv = l++", lv, -1, 9);
  CHK("llong l", l, 0, 9);
}

static void narrow(void) {
  cuc u = 255 + 7i;
  cuc v = u++;
  CHK("uchar v = u++", v, 255, 7);
  CHK("uchar u after u++ (wrapped)", u, 0, 7);
  cuc w = 0 + 3i;
  cuc x = w--;
  CHK("uchar x = w--", x, 0, 3);
  CHK("uchar w after w-- (wrapped)", w, 255, 3);
  csc s = -128 + 5i;
  csc y = s--;
  CHK("schar y = s--", y, -128, 5);
  CHK("schar s after s-- (wrapped)", s, 127, 5);
}

static void through_pointers(void) {
  ci arr[3] = { 10 + 1i, 20 + 2i, 30 + 3i };
  ci *p = arr;
  ci e0 = (*p)++;
  CHK("(*p)++", e0, 10, 1);
  CHK("arr[0] after (*p)++", arr[0], 11, 1);
  ci e1 = p[1]--;
  CHK("p[1]--", e1, 20, 2);
  CHK("arr[1] after p[1]--", arr[1], 19, 2);
  /* the pointer stepped once, the complex once */
  ci e2 = (*p++)++;
  CHK("(*p++)++", e2, 11, 1);
  CHK("arr[0] after (*p++)++", arr[0], 12, 1);
  CHK("*p after (*p++)++", *p, 19, 2);
  struct S st = { 7, 3 + 4i, 0.5 - 1i };
  struct S *sp = &st;
  ci m = sp->c++;
  CHK("sp->c++", m, 3, 4);
  CHK("st.c after sp->c++", st.c, 4, 4);
  cd dm = st.d--;
  FCHK("st.d--", dm, 0.5, -1);
  FCHK("st.d after st.d--", st.d, -0.5, -1);
}

static void floating(void) {
  cd z = 2.5 + 0.5i;
  cd y = z--;
  FCHK("double y = z--", y, 2.5, 0.5);
  FCHK("double z after z--", z, 1.5, 0.5);
  FCHK("double did(z++)", did(z++), 1.5, 0.5);
  FCHK("double z after did(z++)", z, 2.5, 0.5);
  cf f = -1.0f + 4i;
  cf g = f++;
  FCHK("float g = f++", g, -1, 4);
  FCHK("float f after f++", f, 0, 4);
  cd dz[1] = { 0.25 + 1i };
  cd *dp = dz;
  cd dv = (*dp)--;
  FCHK("double (*dp)--", dv, 0.25, 1);
  FCHK("double dz[0] after (*dp)--", dz[0], -0.75, 1);
  long double _Complex q = 1.0L;
  __imag__ q = 2.0L;
  long double _Complex qv = q++;
  FCHK("long double qv = q++", qv, 1, 2);
  FCHK("long double q after q++", q, 2, 2);
}

int main(void) {
  ints();
  narrow();
  through_pointers();
  floating();
  printf("%d checks, %d failed first\n", n, fails);
  return fails;
}
