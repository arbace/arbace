/* c-complex-1222: the order in which an operation's operands are evaluated, one of them complex: gcc 15.2's, left to right, a
   compound assignment's right operand before the left one is read. C leaves the order open (C23 6.5.1); ci keeps gcc's -O0 order for
   every operator (doc/c/SPEC.md §13.3). A real left operand was evaluated after a complex right one, and a complex object read after
   the right operand's call had changed it.
   A row's value is the operation's, or the order: 1 a real operand's call, 2 a complex one's.
   Status 0 when ci agrees with gcc 15.2 (x86-64, -O0 and -O2, 2026-12-22), else the first check that failed. */
#include <stdio.h>
#include <string.h>

typedef _Complex double cd;
typedef _Complex float cf;
typedef _Complex long double cl;
typedef _Complex int ci;

static int fails, n;
static const char *num(char *b, double x) { if (x != x) return "nan"; sprintf(b, "%.17g", x); return b; }
static void check(const char *s, double re, double im, const char *want) {
  char a[40], b[40], got[90];
  sprintf(got, "%s %s", num(a, re), num(b, im));
  n++;
  if (strcmp(got, want)) { printf("%d %s: %s, gcc %s\n", n, s, got, want); if (!fails) fails = n; }
}
#define C(x, want) do { __typeof__(x) v_ = (x); check(#x, (double) __real__ v_, (double) __imag__ v_, want); } while (0)
#define Z(re, im) __builtin_complex((double) (re), (double) (im))

static int seq;
static double rf(double x) { seq = seq * 10 + 1; return x; }
static int nf(int x) { seq = seq * 10 + 1; return x; }
static long double lf(long double x) { seq = seq * 10 + 1; return x; }
static cd zf(cd x) { seq = seq * 10 + 2; return x; }
static cf ff(cf x) { seq = seq * 10 + 2; return x; }
static cl wf(cl x) { seq = seq * 10 + 2; return x; }
static ci kf(ci x) { seq = seq * 10 + 2; return x; }
#define O(e) ({ seq = 0; __typeof__(e) o_ = (e); (void) o_; seq; })
/* objects the right operand's call changes */
static double G; static long double GL; static int GN; static cd GZ; static ci GK; static cl GW;
static cd *GP, GA[2]; static struct { cd z; double d; } GS;
static void set(void) { G = 100; GL = 100; GN = 100; GZ = 100; GK = 100; GW = 100; GA[0] = 100; GS.z = 100; GS.d = 100; GP++; }
static void reset(void) { G = 2; GL = 2; GN = 2; GZ = 1 + 2i; GK = 1 + 2i; GW = 1 + 2i; GA[0] = 1 + 2i; GS.z = 1 + 2i; GS.d = 2; }
static cd sz(cd x) { set(); return x; }
static double sr(double x) { set(); return x; }
static long double sl(long double x) { set(); return x; }
static ci sk(ci x) { set(); return x; }
static cl sw(cl x) { set(); return x; }
#define R(e) ({ reset(); (e); })

int main(void) {
  cd q = 1.5 + 2.5i, arr[3] = { 1 + 1i, 2 + 2i, 3 + 3i };
  C(O(rf(2) * zf(q)), "12 0");
  C(O(rf(2) + zf(q)), "12 0");
  C(O(rf(2) - zf(q)), "12 0");
  C(O(rf(2) / zf(q)), "12 0");
  C(O(zf(q) * rf(2)), "21 0");
  C(O(zf(q) - rf(2)), "21 0");
  C(O(rf(2) * rf(3) * zf(q)), "112 0");
  C(O(rf(2) * zf(q) * rf(3)), "121 0");
  C(O(nf(2) * zf(q)), "12 0");
  C(O(nf(2) - ff(q)), "12 0");
  C(O(rf(2) * ff(q)), "12 0");
  C(O(lf(2) / wf(q)), "12 0");
  C(O(lf(2) * zf(q)), "12 0");
  C(O(nf(2) * kf(3 + 4i)), "12 0");
  C(O(nf(70) / kf(3 + 4i)), "12 0");
  C(O(rf(2) + kf(3 + 4i)), "12 0");
  C(O(rf(2) == zf(q)), "12 0");
  C(O(nf(2) != kf(3 + 4i)), "12 0");
  /* an object the right operand's call changes: read first, but a variable of the operation's own type as the left operand of */
  /* + (a real one too), or of * == != with two complex operands, which gcc swaps (tree_swap_operands_p: a variable last) */
  C(R(GA[0] * sz(q)), "-3.5 5.5");
  C(R(GA[0] + sz(q)), "2.5 4.5");
  C(R(GA[0] == sz(1 + 2i)), "1 0");
  C(R(GA[0] / sz(q)), "0.76470588235294124 0.058823529411764691");
  C(R(GS.z * sz(q)), "-3.5 5.5");
  C(R((GZ) + sz(q)), "101.5 2.5");
  C(R(GS.d + sz(q)), "3.5 2.5");
  C(R(G + sz(q)), "101.5 2.5");
  C(R(GN + sz(q)), "3.5 2.5");
  C(R(GN + sk(3 + 4i)), "5 4");
  C(R(GZ + sw(q)), "2.5 4.5");
  C(R(GZ * sw(q)), "-3.5 5.5");
  C(R(G + sw(q)), "3.5 2.5");
  C(R(GZ + sz(q)), "101.5 2.5");
  C(R(GK - sk(3 + 4i)), "-2 -2");
  C(R(GZ + (cd) sr(2)), "102 0");
  C(R(sz(q) * sz(q) + GZ), "96 7.5");
  C(R(GZ * GZ * sz(q)), "-14.5 -1.5");
  C(R(GZ != sw(1 + 2i)), "0 0");
  C(R(G * sz(q)), "3 5");
  C(R(G - sz(q)), "0.5 -2.5");
  C(R(G / sz(q)), "0.35294117647058826 -0.58823529411764708");
  C(R(GL + sw(q)), "101.5 2.5");
  C(R(GN * sz(q)), "3 5");
  C(R(GN * sk(3 + 4i)), "6 8");
  C(R(GN - sk(3 + 4i)), "-1 -4");
  C(R(G == sz(2)), "1 0");
  C(R(GN == sk(2)), "1 0");
  C(R(GZ * sr(2)), "2 4");
  C(R(GZ + sr(2)), "3 2");
  C(R(GZ * sz(q)), "150 250");
  C(R(GZ - sz(q)), "-0.5 -0.5");
  C(R(GZ / sz(q)), "0.76470588235294124 0.058823529411764691");
  C(R(GK * sk(3 + 4i)), "300 400");
  C(R(GK + sk(3 + 4i)), "103 4");
  C(R(GK / sk(3 + 4i)), "0 0");
  C(R(GW * sw(q)), "150 250");
  C(R(GZ == sz(1 + 2i)), "0 0");
  C(R(GK != sk(1 + 2i)), "1 0");
  /* and the right operand's object read after the left one's call */
  C(R(sz(q) * G), "150 250");
  C(R(sz(q) - GZ), "-98.5 2.5");
  C(R(sk(3 + 4i) * GK), "300 400");
  /* a compound assignment: the right operand, then the left one's value */
  C(R(G *= sz(q)), "150 0");
  C(R(G -= sz(q)), "98.5 0");
  C(R(GN += sz(q)), "101 0");
  C(R(GN *= sk(3 + 4i)), "300 0");
  C(R(GL /= sw(q)), "17.647058823529413 0");
  C(R(GZ *= sr(2)), "200 0");
  C(R(GZ *= sz(q)), "150 250");
  C(R(GZ -= sz(q)), "98.5 -2.5");
  C(R(GZ /= sz(q)), "17.647058823529413 -29.411764705882355");
  C(R(GK *= sk(3 + 4i)), "300 400");
  C(R(GK += sr(2)), "102 0");
  C(R(GW *= sw(q)), "150 250");
  C(R(GW *= sl(2)), "200 0");
  C(R(GL *= sl(3)), "300 0");
  C(({ GP = arr; reset(); *GP *= sz(q); arr[1]; }), "-2 8");
  C(arr[0], "1 1");
  printf("%d checks, first failed %d\n", n, fails);
  return fails;
}
