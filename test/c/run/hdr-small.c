/* ci-run verdict: exit 0. <stddef.h>, <stdbool.h>, <stdalign.h>, <stdnoreturn.h>, <iso646.h>, <stdarg.h> and <stdckdint.h>
   (C23 7.21, 7.19, 7.15, 7.24, 7.11, 7.16, 7.20): each name they give, its value, size and alignment; <stdalign.h> gives none in
   C23. gcc 15.2.0 with its own headers, -O0 and -O2: 0. */
#include <stddef.h>
#include <stdbool.h>
#include <stdalign.h>
#include <stdnoreturn.h>
#include <iso646.h>
#include <stdarg.h>
#include <stdckdint.h>
#if !defined __bool_true_false_are_defined || __bool_true_false_are_defined != 1 || defined __alignas_is_defined || defined __alignof_is_defined
#error the macros of stdbool.h and stdalign.h
#endif
#if __STDC_VERSION_STDDEF_H__ != 202311L || __STDC_VERSION_STDARG_H__ != 202311L || __STDC_VERSION_STDCKDINT_H__ != 202311L
#error the headers' versions
#endif
#if !defined NULL || !defined offsetof || !defined unreachable || !defined va_start || !defined va_arg || !defined va_end || !defined va_copy
#error a macro is missing
#endif
struct os { char a; long b; struct { short c[3]; } d; };
noreturn void never(void);
static int sum(int n, ...) {
  va_list a, b; va_start(a, n); va_copy(b, a); int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(a, int);
  double d = 0; for (int i = 0; i < n; i++) d += va_arg(b, int);
  long double l = va_arg(a, long double); char *p = va_arg(a, char *);
  va_end(a); va_end(b); return s == d && l == 1.25L && *p == 'q' ? s : -1;
}
static int cpp23(...) { va_list a; va_start(a); int r = va_arg(a, int); va_end(a); return r; }
static int never_other(int x) { if (x) return x; unreachable(); }
int main(void) {
  if (sizeof(size_t) != 8 || sizeof(ptrdiff_t) != 8 || (ptrdiff_t) -1 > 0 || (size_t) -1 < 0 || sizeof(wchar_t) != 4 || (wchar_t) -1 > 0) return 1;
  if (sizeof(max_align_t) != 32 || alignof(max_align_t) != 16 || sizeof(nullptr_t) != 8 || NULL != nullptr) return 2;
  if (offsetof(struct os, b) != 8 || offsetof(struct os, d.c[2]) != 20) return 3;
  bool t = true, f = false; if (!t || f || sizeof t != 1 || sizeof true != 1) return 4;
  alignas(64) char c; if ((unsigned long) &c % 64 || alignof(long double) != 16) return 5;
  if (not t or f and t or (compl 5) != -6 or (6 bitand 3) != 2 or (6 bitor 3) != 7 or (6 xor 3) != 5 or t not_eq true) return 6;
  int x = 7; x and_eq 6; x or_eq 9; x xor_eq 2; if (x != 13) return 7;
  if (sum(3, 4, 5, 6, 1.25L, "q") != 15 || cpp23(9) != 9 || never_other(3) != 3 || sizeof(va_list) != 24) return 8;
  int r; unsigned char u; long long q; unsigned un;
  if (ckd_add(&r, 2147483647, 1) != true || r != -2147483647 - 1 || ckd_add(&q, 2147483647, 1) || q != 2147483648) return 9;
  if (!ckd_sub(&un, 3, 5) || un != -2u || ckd_sub(&r, 3u, 5u) || r != -2 || !ckd_mul(&u, 16, 16) || u != 0 || ckd_mul(&u, 15, 17) || u != 255) return 10;
  return sizeof ckd_add(&r, 1, 1) == sizeof(bool) ? 0 : 11;
}
