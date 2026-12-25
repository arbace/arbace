/* Variadic arguments aligned at 16 bytes or more, called natively (c-va-align-1224, doc/core/BACKEND-PILOT.md §21): each at the
   next multiple of its alignment, the area's start at a multiple of the greatest (ci's vaPlace and frameBase), a C program built
   without musl (CI_NO_MUSL=1 bin/ci nodes) into native-va-align.nodes, raised into native-va-align.core; its output through write(2),
   gcc 15.2's too (native-va-align.out). Long double and unsigned __int128 (their limbs), structs of 16, 32 and 64 bytes'
   alignment, after 1, 2, 3 and 8 longs, from a caller's frame of another alignment each time (deep), and one read twice (va_copy). */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
struct A { _Alignas(16) long a; long b; };
struct B { _Alignas(32) long a; char c[40]; };
struct C { _Alignas(64) int a; };
struct T { long a, b, c; };

#define AREA(ap) (*(unsigned long *)((char *)(ap) + 8)) /* its overflow_arg_area: past the argument just read, of 64 bytes */
static unsigned long mis;
static unsigned long take(const char *f, __builtin_va_list ap) {
  unsigned long h = 7;
  for (; *f; f++) switch (*f) {
    case 'l': h = h * 31 + __builtin_va_arg(ap, long); break;
    case 'd': h = h * 31 + (long)(__builtin_va_arg(ap, double) * 8); break;
    case 'X': h = h * 31 + (long)(__builtin_va_arg(ap, long double) * 8); break;
    case 'q': { unsigned __int128 q = __builtin_va_arg(ap, unsigned __int128); h = (h * 31 + (unsigned long)(q >> 64)) * 31 + (unsigned long)q; break; }
    case 'A': { struct A s = __builtin_va_arg(ap, struct A); h = (h * 31 + s.a) * 31 + s.b; break; }
    case 'B': { struct B s = __builtin_va_arg(ap, struct B); mis += (AREA(ap) - 64) % 32; h = (h * 31 + s.a) * 31 + s.c[39]; break; }
    case 'C': { struct C s = __builtin_va_arg(ap, struct C); mis += (AREA(ap) - 64) % 64; h = h * 31 + s.a; break; }
    case 'T': { struct T s = __builtin_va_arg(ap, struct T); h = h * 31 + s.a + s.b * 3 + s.c * 5; break; }
  }
  return h;
}
static __attribute__((noinline)) unsigned long f(const char *t, ...) {
  __builtin_va_list ap, aq;
  __builtin_va_start(ap, t); __builtin_va_copy(aq, ap);
  unsigned long h = take(t, ap) * 131 + take(t, aq);
  __builtin_va_end(aq); __builtin_va_end(ap);
  return h;
}
static __attribute__((noinline)) unsigned long one(const char *t, ...) { /* its frame alone, no va_list handed on */
  __builtin_va_list ap; __builtin_va_start(ap, t);
  long a = __builtin_va_arg(ap, long); long double x = __builtin_va_arg(ap, long double);
  long b = __builtin_va_arg(ap, long); struct C c = __builtin_va_arg(ap, struct C); long d = __builtin_va_arg(ap, long);
  __builtin_va_end(ap);
  return (((a * 10 + (long)x) * 10 + b) * 10 + c.a) * 10 + d;
}
static __attribute__((noinline)) unsigned long deep(int n, struct T pad) { /* the frames of the callers at every multiple of 16 */
  struct A a = {11, 12}; struct B b = {21, {[39] = 22}}; struct C c = {5};
  unsigned long h = f("lAlBlCl", (long)n, a, 2L, b, 3L, c, 4L) + f("llllllllXlq", 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 2.5L, 9L, ((unsigned __int128)3 << 64) + n)
                  + f("lldCdT", 1L, 2L, 1.5, c, 2.5, pad) + one("", 1L, 2.0L, 3L, c, (long)n);
  if (n) { char s[24]; s[n % 24] = n; pad.c += s[n % 24]; h = h * 31 + deep(n - 1, pad); }
  return h;
}
int main(void) {
  struct A a = {1, 2}; struct B b = {3, {[39] = 4}}; struct C c = {5}; struct T t = {6, 7, 8};
  say("A", f("lAl", 1L, a, 9L));
  say("B", f("lBl", 1L, b, 9L));
  say("C", f("llCl", 1L, 2L, c, 9L));
  say("X", f("lXlXl", 1L, 2.5L, 3L, 4.5L, 9L));
  say("q", f("lllqlq", 1L, 2L, 3L, (unsigned __int128)7 << 70, 4L, (unsigned __int128)5));
  say("T", f("lTAdB", 1L, t, a, 0.5, b));
  say("one", one("", 1L, 2.0L, 3L, c, 6L));
  say("deep", deep(12, t));
  say("mis", mis);
  return (int)(deep(3, t) & 0x3f);
}
