/* CR4b's varargs definitions (doc/core/SPEC.md §14.4, §14.10; queue task 803), a program of bin/core-kernel cgo-sample: each
   run must equal ci's. Every function here is variadic, or takes a va_list, or calls one: the ladder's M (a variadic
   definition) before 803, plain after (its frame ci.Enter's with the arguments past its parameters, so the VA area and every
   address are ci's; va_start the frame's VA stored in the va_list, va_arg ci.VaArgAt's slot, va_copy an assignment, va_end
   nothing). va_arg of every promoted kind, a struct and a long double; va_start again for a second pass; a copy; a va_list
   passed to the program's own function and to musl's vprintf and vsnprintf; va_arg twice in one call's arguments (ci's
   order, right to left); a variadic definition calling another, called through a pointer, recursive, one that never calls
   va_start, and one whose local's address is printed (the VA area below its frame, ci's). */
#include <stdarg.h>
#include <stdio.h>

struct pair { int a; double b; };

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
    case 'Q': s = s * 3 + (long long) (va_arg(ap, unsigned long long) >> 4); break;
    case 'd': s = s * 3 + (long long) (va_arg(ap, double) * 4.0); break;
    case 'L': s = s * 3 + (long long) (va_arg(ap, long double) * 8.0L); break;
    case 'P': { struct pair p = va_arg(ap, struct pair); s = s * 3 + p.a + (long long) (p.b * 2); break; }
    case 's': { const char *p = va_arg(ap, const char *); s = s * 3 + p[0] + p[1]; break; }
    case 'p': { int *p = va_arg(ap, int *); *p += 1; s = s * 3 + *p; break; }
    }
  }
  va_end(ap);
  return s;
}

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
  s2 = vsum(n, ap);
  va_end(ap);
  return s1 + s2 * 10;
}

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

static int order(int n, ...) {
  va_list ap;
  int r;
  va_start(ap, n);
  r = printf("order %d %d\n", va_arg(ap, int), va_arg(ap, int));
  va_end(ap);
  return r + n;
}

/* va_lists that are no lone local: a file-scope one read by another function, an element of an array and a member of a
   struct (Go values, read and advanced in place); one started and ended only (Go: written, never read) */
static va_list gap;
struct lists { int tag; va_list g; va_list h[2]; };

static int from_gap(void) { return va_arg(gap, int) * 10; }

static int places(int n, ...) {
  va_list aps[3], only;
  struct lists l;
  int s;
  va_start(only, n);
  va_end(only);
  va_start(gap, n);
  s = from_gap();
  s += va_arg(gap, int);
  va_end(gap);
  va_start(aps[1], n);
  s = s * 100 + va_arg(aps[1], int);
  va_end(aps[1]);
  va_start(l.g, n);
  va_start(l.h[1], n);
  s = s * 100 + va_arg(l.g, int) + va_arg(l.h[1], int) * 2;
  va_end(l.h[1]);
  va_end(l.g);
  return s;
}

/* a switch whose last case ends in break before a preprocessing directive (vprintf-1's #undef): no fallthrough into default */
static int pick(int k, ...) {
  va_list ap;
  int r = -1;
  va_start(ap, k);
  switch (k) {
  case 0: r = va_arg(ap, int); break;
#define PICK_ONE 1
  case PICK_ONE: r = va_arg(ap, int) * 2; break;
#undef PICK_ONE
  default: r = 99;
  }
  va_end(ap);
  return r;
}

/* never reads its arguments past n */
static int ignore(int n, ...) { return n * 2; }

/* recursive: each level reads one argument and passes the rest on as fixed arguments */
static int down(int n, ...) {
  va_list ap;
  int a, b, c;
  va_start(ap, n);
  a = va_arg(ap, int); b = va_arg(ap, int); c = va_arg(ap, int);
  va_end(ap);
  return n <= 0 ? a : a + down(n - 1, b, c, a + 1);
}

/* calls another variadic definition, and prints a local's address: below the VA area of its own arguments, as ci's */
static int outer(int n, ...) {
  va_list ap;
  int local = n, s;
  va_start(ap, n);
  s = va_arg(ap, int) + ignore(n, 1.5, "x") + twice(2, n, local);
  printf("outer %p %d\n", (void *)&local, s);
  va_end(ap);
  return s;
}

int main(void) {
  char c = -5; unsigned char uc = 250; short sh = -300; unsigned short us = 65000; _Bool b = 1; float f = 2.25f;
  int x = 41;
  long double ld = 1.125L;
  struct pair pr = { 6, 3.5 };
  int (*fp)(int, ...) = twice;
  long long k = kinds("iulmQdLPsp", -7, 4000000000u, -5000000000L, 18000000000000000000ul,
                      0xfedcba9876543210ull, 2.5, ld, pr, "hi", &x);
  printf("kinds %lld %d\n", k, x);
  k = kinds("iiiiid", c, uc, sh, us, b, f);
  printf("promoted %lld\n", k);
  printf("twice %d %d\n", twice(4, 1, 2, 3, c), fp(3, 7, 8, 9));
  printf("sums %.2f\n", sums(3, 1.5, f, 0.25));
  printf("say %d\n", say("%d %s %c\n", sh, "str", uc));
  printf("ret %d\n", order(7, 10, 20));
  printf("ignore %d down %d\n", ignore(4), down(5, 1, 2, 3));
  printf("outer %d\n", outer(3, 11));
  printf("places %d pick %d %d %d\n", places(1, 4, 5), pick(0, 7), pick(1, 7), pick(2, 7));
  return 0;
}
