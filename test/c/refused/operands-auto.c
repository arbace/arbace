/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* What ci took in silence and gcc 15.2 refuses (c-silent-4-1223, a1dc's reading of it): a shift by a floating value and `%=`, `&=`, `<<=` with one, __auto_type
   given a bit-field, an assignment to a `const auto` object (the qualifier was dropped). Arbace's own, EPL-1.0. */
struct S { int b : 5; } s; float x; double d; int gi;
int a(void) { return 1 << 2.5f; } /* { dg-error "invalid operands to binary" } */
int b(void) { return x >> 1; } /* { dg-error "invalid operands to binary" } */
int c(void) { gi <<= 2.0; return 0; } /* { dg-error "invalid operands to binary" } */
int e(void) { d >>= 1; return 0; } /* { dg-error "invalid operands to binary" } */
int f(void) { __auto_type v = s.b; return v; } /* { dg-error "bit-field initializer" } */
int g(void) { auto v = s.b; return v; }
int h(void) { __auto_type v = (s.b); return v; } /* { dg-error "bit-field initializer" } */
int i(void) { __auto_type v = (0, s.b); return v; }
int j(void) { return x % 2; } /* { dg-error "invalid operands to binary" } */
int k(void) { return x & 1; } /* { dg-error "invalid operands to binary" } */
int l(void) { return ~x; } /* { dg-error "bit-complement" } */
int m(void) { gi %= 2.0; return 0; } /* { dg-error "invalid operands to binary" } */
int n1(void) { gi &= 1.0; return 0; } /* { dg-error "invalid operands to binary" } */
int n2(void) { gi |= x; return 0; } /* { dg-error "invalid operands to binary" } */
int n3(void) { gi ^= 2; gi <<= 1; gi %= 3; return 0; }
static const auto ck = 5; const __auto_type ck2 = 7; const auto ck3 = 1; volatile auto v1 = 3;
void o1(void) { ck = 3; } /* { dg-error "read-only" } */
void o2(void) { ck2 = 4; } /* { dg-error "read-only" } */
void o3(void) { ck3 = 5; } /* { dg-error "read-only" } */
void o4(void) { v1 = 6; }
void p1(void) { const auto p = &gi; *p = 3; }
void p2(void) { const auto p = &gi; p = 0; } /* { dg-error "read-only" } */
void p3(void) { const auto q = gi; q++; } /* { dg-error "read-only" } */
void p4(void) { const auto q = gi; auto r = q; r = 2; volatile auto w = 2; w = 3; }
void p5(void) { const auto q = 1; volatile auto w = 2; const auto p = &gi; static_assert(_Generic(&q, const int *: 1, default: 0)); static_assert(_Generic(&w, volatile int *: 1, default: 0)); static_assert(_Generic(&p, int *const *: 1, default: 0)); }
void q1(int *p) { p <<= 1; } /* { dg-error "invalid operands to binary" } */
void q2(int *p) { gi |= p; } /* { dg-error "invalid operands to binary" } */
