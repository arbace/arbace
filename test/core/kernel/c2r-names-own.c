/* C names that are the names c2r makes itself (doc/core/SPEC.md §15.24): a member _bf0 or _pad0 beside a bit-field's run or a
   gap's field, a function S_get_x beside a bit-field's accessor, two structs whose accessors are one name (S_get_set_x), a
   function, an object, a parameter and a local STR_0.. beside string literals, a vector helper's, a cleanup guard's
   (_c2r_g1), a temporary's (c2r_a1), a dispatch label's (l1, c2), a block static's (f_n). c2r's own are in its
   prefix now (c2r_bf_0, c2r_get_S_x, c2r_str_0). Control names-own: without it, refused by name. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
struct S { unsigned x : 3; unsigned set_x : 3; int _bf0; int _pad0; };
struct S_get { unsigned x : 3; unsigned y : 4; };
struct P { char a; char _pad0 __attribute__((aligned(4))); };
static int S_get_x(int v) { return v * 7; }
static int STR_0(void) { return 6; } static int STR_1 = 6;
static int f(int STR_2) { return STR_2 + STR_1; }
static int g(int S_get_y) { struct S_get s = {1, 9}; s.y++; return s.y + S_get_y; }
static int c2r_a1(int c2r_t1) { return c2r_t1 + 1; }
static int two(int a, int b) { return a * 10 + b; }
static void out(int *p) { printf("out %d\n", *p); }
static int cl(int k) { __attribute__((cleanup(out))) int _c2r_g1 = k; int _c2r_g2 = 5; { int z = 4; _c2r_g2 += z; _c2r_g1 += z; } return _c2r_g2 + _c2r_g1; }
static int cl2(int k) { int _c2r_g2 = 5, _c2r_g4 = k; { __attribute__((cleanup(out))) int z = 4; _c2r_g2 += z; _c2r_g4 += z; } return _c2r_g2 * 10 + _c2r_g4; }
static int lb(int n) { int r = 0; for (int i = 0; i < 4; i++) { for (int j = 0; j < 4; j++) { if (j == 2) goto l1; if (i == 3) goto c2; r++; } l1: r += 10; } c2: return r + n; }
typedef int v4 __attribute__((vector_size(16)));
static int vec_i32x4_add(int x) { return x + 3; }
struct VecI32x4 { int a; };
static struct { int q; } anon_ = {3};
static struct { int __anon_0; struct { int b; }; } an = {4, {5}};
static int f_n(void) { return 7; }
static int fs(void) { static int n = 1; int STR_3 = n++; return STR_3; }
static int fs_n(void) { return 8; }
/* parts of made names that join alike: a's __b__c and a__b's __c, f_a's b and f_a_b's; two `n` of one function */
struct a { struct { unsigned q : 3; } __b__c; struct { unsigned q : 5; } _r_; };
struct a__b { struct { unsigned q : 4; } __c; };
static int h(void) { static int a_b = 1; a_b++; { static int n = 5; n++; a_b += n; } { static int n = 7; n--; a_b += n; } return a_b; }
static int h_a(void) { static int b = 10; b++; return b; }
int main(void)
{
  struct S s = {1, 2, 3, 4}; s.x += 2; s.set_x++; s._bf0++; s._pad0--; printf("%d %d %d %d\n", s.x, s.set_x, s._bf0, s._pad0);
  struct P p = {1, 2}; printf("%d %d %zu\n", p.a, p._pad0, sizeof p);
  int a1 = 1, v3 = 3, q1 = 4, t1 = 5; a1 += v3++ + q1--; t1 += a1; printf("%d %d %d %d %d\n", a1, v3, q1, t1, two(q1, q1));
  int c2r_v1 = 1, c2r_q2 = 2, c2r_c_c2r_v1 = 3; c2r_v1 += two(c2r_q2, 1); c2r_c_c2r_v1 += c2r_v1; printf("%d %d %d\n", c2r_v1, c2r_q2, c2r_c_c2r_v1);
  printf("%d %d %d %d %d %d %d\n", S_get_x(2), STR_0(), f(1), g(2), c2r_a1(3), cl(1), cl2(2));
  v4 a = {1, 2, 3, 4}, b = a + a; struct VecI32x4 w = {9}; printf("%d %d %d\n", b[2], vec_i32x4_add(1), w.a);
  printf("%d %d %d %d\n", anon_.q, an.__anon_0, an.b, lb(1));
  printf("%d %d %d %d\n", fs(), fs(), f_n(), fs_n());
  struct a x = {{6}, {30}}; struct a__b y = {{14}}; x.__b__c.q++; x._r_.q++; y.__c.q++;
  printf("%d %d %d %d %d %d\n", x.__b__c.q, x._r_.q, y.__c.q, h(), h_a(), h());
  return 0;
}
