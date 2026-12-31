/* Our own writing: what a start code asks of the link: the program's headers in memory, where the kernel says they are; data, zeros and constants at their places; no
 * list of initializers where none was given. */
extern long put(const char *s, long n);
extern void (*const __init_array_start[])(void) __attribute__((weak, visibility("hidden")));
extern void (*const __init_array_end[])(void) __attribute__((weak, visibility("hidden")));
extern char _end[] __attribute__((visibility("hidden")));
static int data[3] = { 5, 6, 7 }, *where = &data[2];
static char zeros[5000];
static const char *const words[] = { "one", "two", "three" };
static void say(const char *what, long v) {
  char b[64]; int n = 0, k = 40; unsigned long u = v;
  while (*what) b[n++] = *what++;
  b[n++] = ' '; if (v < 0) { b[n++] = '-'; u = -u; }
  char d[24]; int m = 0; do d[m++] = '0' + u % 10; while (u /= 10);
  while (m) b[n++] = d[--m];
  b[n++] = '\n'; put(b, n); (void) k;
}
static long total(int n, ...) { __builtin_va_list l; __builtin_va_start(l, n); double t = 0; while (n--) t += __builtin_va_arg(l, double) * __builtin_va_arg(l, int); __builtin_va_end(l); return (long) (t * 1000); }
int run(long *sp) {
  long argc = *sp; char **p = (char **) sp + argc + 2; while (*p++) { }
  long *a = (long *) p, at = 0, n = 0;
  for (; *a; a += 2) { if (*a == 3) at = a[1]; if (*a == 5) n = a[1]; }
  int loads = 0, seen = 0;
  /* a segment that is loaded holds the headers themselves */
  for (long i = 0; i < n; i++) { const char *h = (const char *) at + 56 * i; long v = *(const long *) (h + 16), z = *(const long *) (h + 40); if (at < 0x400000 || at > (long) _end) break; if (*(const int *) h == 1) { loads++; if (v <= at && at < v + z) seen++; } }
  say("headers", n); say("loaded", loads); say("with the headers", seen);
  say("initializers", __init_array_end - __init_array_start);
  int s = 0; for (int i = 0; i < 5000; i++) s |= zeros[i];
  zeros[4999] = 1; *where += 10; say("zeros", s); say("data", data[2]); say("words", words[2][4]); say("total", total(3, 1.5, 2, 0.25, 3, -1.125, 7));
  return seen == 1 ? 7 : 1;
}
