/* Our own writing (knative-1226): variadic definitions of a program with no floating registers.
 * nobj-opts: -mno-sse
 * nobj-mutant: va-first
 * nobj-mutant: va-stack
 * nobj-mutant: va-save
 */
typedef __builtin_va_list va_list; typedef unsigned long ul;
#define va_start(l, x) __builtin_va_start(l, x)
#define va_arg(l, t) __builtin_va_arg(l, t)
#define va_end(l) __builtin_va_end(l)
#define va_copy(d, s) __builtin_va_copy(d, s)
int vsnprintf(char *, ul, const char *, va_list);
struct pair { ul a, b; }; struct big { ul a[3]; };
long sum(int n, ...) { va_list l; va_start(l, n); long s = 0; while (n--) s = s * 3 + va_arg(l, int); va_end(l); return s; }
long wide(const char *kinds, ...) {
  va_list l; long s = 0; va_start(l, kinds);
  for (; *kinds; kinds++) switch (*kinds) {
    case 'c': s = s * 5 + (char) va_arg(l, int); break; case 'u': s = s * 5 + va_arg(l, unsigned); break; case 'l': s = s * 5 + va_arg(l, long); break;
    case 'p': s = s * 5 + *va_arg(l, int *); break; case '2': { struct pair p = va_arg(l, struct pair); s = s * 5 + p.a - 2 * p.b; break; }
    case '3': { struct big p = va_arg(l, struct big); s = s * 5 + p.a[0] + p.a[1] - 2 * p.a[2]; break; } }
  va_end(l); return s; }
int put(char *to, ul n, const char *f, ...) { va_list l; va_start(l, f); int r = vsnprintf(to, n, f, l); va_end(l); return r; }
/* seven named: the further ones on the stack alone, after the named one there */
long seven(int a, int b, int c, int d, int e, int f, int g, ...) { va_list l; va_start(l, g); long x = va_arg(l, long), y = va_arg(l, int); va_end(l); return a + b + c + d + e + f + 100 * g + 1000 * x + 7 * y; }
static __attribute__((__noinline__)) long rest(va_list *l) { return va_arg(*l, long) * 2 + va_arg(*l, int); }
long twice(int n, ...) { va_list l, m; va_start(l, n); long a = va_arg(l, long); va_copy(m, l); a += rest(&l); a = a * 10 + va_arg(l, int); a = a * 10 + va_arg(m, long); va_end(m); va_end(l); return a; }
struct big back(ul k, ...) { va_list l; va_start(l, k); struct big r = { { k, va_arg(l, ul), va_arg(l, ul) } }; va_end(l); return r; }
