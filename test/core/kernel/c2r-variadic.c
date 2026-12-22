/* K2's c2r, variadics (arbace.kernel.c2r; doc/core/SPEC.md §15.3; rust-front's G6 and G15, §15.5): a variadic definition
   `unsafe extern "C" fn f(.., c2r_va: ...)`, a va_list a core::ffi::VaList; va_arg of every promoted kind (int, unsigned,
   long, unsigned long, long long, unsigned long long, double, pointers) `ap.next_arg::<T>()`; va_start again for a second
   pass and va_copy (each a clone), va_end nothing; a va_list passed to the program's own function and to musl's vprintf and
   vsnprintf (its clone; ci passes the tag's address since after-tag 276, and musl's v* functions read a va_copy of it, so the
   caller's list is unmoved there, item 423); the program's own variadic definitions called
   with arguments C promotes (char, unsigned char, short, unsigned short, _Bool, float: the casts rustc requires, E0617);
   va_arg in a call's arguments, read in ci's order. Arbace's own, EPL-1.0.
   Item 423: every function translated and run as ci runs it, pinned (c2r-sample refused none of it silently):
   c2r-run: equal */
#include <stdarg.h>
#include <stdio.h>

/* every kind a promoted argument has, read in turn by a format of letters */
static long long kinds(const char *fmt, ...) {
  va_list ap;
  long long s = 0;
  va_start(ap, fmt);
  for (; *fmt; fmt++) {
    switch (*fmt) {
    case 'i': s = s * 3 + va_arg(ap, int); break;
    case 'u': s = s * 3 + va_arg(ap, unsigned); break;
    case 'l': s = s * 3 + va_arg(ap, long); break;
    case 'm': s = s * 3 + (long long) va_arg(ap, unsigned long); break;
    case 'q': s = s * 3 + va_arg(ap, long long); break;
    case 'Q': s = s * 3 + (long long) (va_arg(ap, unsigned long long) >> 4); break;
    case 'd': s = s * 3 + (long long) (va_arg(ap, double) * 4.0); break;
    case 's': { const char *p = va_arg(ap, const char *); s = s * 3 + p[0] + p[1]; break; }
    case 'p': { int *p = va_arg(ap, int *); *p += 1; s = s * 3 + *p; break; }
    }
  }
  va_end(ap);
  return s;
}

/* two passes over the same arguments: va_start again after va_end, and a copy read beside the original */
static int twice(int n, ...) {
  va_list ap, aq;
  int a = 0, b = 0, i;
  va_start(ap, n);
  va_copy(aq, ap);
  for (i = 0; i < n; i++) a += va_arg(ap, int) * (i + 1);
  for (i = 0; i < n; i++) b += va_arg(aq, int);
  va_end(aq);
  va_end(ap);
  va_start(ap, n);
  for (i = 0; i < n; i++) b = b * 2 + va_arg(ap, int);
  va_end(ap);
  return a * 1000 + b;
}

/* a va_list as a parameter, advanced there (c2r passes its clone). Item 423: C's va_list is x86-64's array (after-tag 276), so
   the callee advances the caller's list, as gcc's and ci's do, and the caller's is indeterminate after the call (C17 7.16p3):
   the caller restarts it before passing it again (it passed it twice unrestarted while ci's va_list was a pointer copied) */
static double vsum(int n, va_list ap) {
  double s = 0;
  while (n-- > 0) s += va_arg(ap, double);
  return s;
}

static double sums(int n, ...) {
  va_list ap;
  double s1, s2;
  va_start(ap, n);
  s1 = vsum(n, ap);
  va_end(ap);
  va_start(ap, n);
  s2 = vsum(n, ap);
  va_end(ap);
  return s1 + s2 * 10;
}

/* musl's vprintf and vsnprintf of the definition's list, then of a copy taken after one va_arg */
static int say(const char *fmt, ...) {
  va_list ap, aq;
  char buf[64];
  int n, m;
  va_start(ap, fmt);
  n = vsnprintf(buf, sizeof buf, fmt, ap);
  printf("[%s] %d\n", buf, n);
  m = vprintf(fmt, ap);
  va_copy(aq, ap);
  va_arg(aq, int);
  m += vprintf("%s|\n", aq);
  va_end(aq);
  va_end(ap);
  return n + m;
}

/* va_arg twice in one call's arguments: ci evaluates them right to left */
static int order(int n, ...) {
  va_list ap;
  int r;
  va_start(ap, n);
  r = printf("order %d %d\n", va_arg(ap, int), va_arg(ap, int));
  va_end(ap);
  return r + n;
}

int main(void) {
  char c = -5; unsigned char uc = 250; short sh = -300; unsigned short us = 65000; _Bool b = 1; float f = 2.25f;
  int x = 41;
  long long k = kinds("iulmqQdsp", -7, 4000000000u, -5000000000L, 18000000000000000000ul, -9000000000000000000LL,
                      0xfedcba9876543210ull, 2.5, "hi", &x);
  printf("kinds %lld %d\n", k, x);
  k = kinds("iiiiid", c, uc, sh, us, b, f);
  printf("promoted %lld\n", k);
  printf("twice %d\n", twice(4, 1, 2, 3, c));
  printf("sums %.2f\n", sums(3, 1.5, f, 0.25));
  printf("say %d\n", say("%d %s %c\n", sh, "str", uc));
  printf("ret %d\n", order(7, 10, 20));
  return 0;
}
