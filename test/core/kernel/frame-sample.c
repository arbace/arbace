/* What reaches a function's frame without a flat.frame operation of its own (doc/core/SPEC.md §34.9): built and judged as
   pass-sample.c is. Every function named kept_* keeps its frame's size through the passes, every gone_* loses it: `passes
   check` reads the names. live() holds values in its own frame across each call and prints them after it: a callee that writes
   over them is seen. */
long __syscall3(long, long, long, long);

static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}

struct t { long a, b, c; };
struct arr { long n, v[5]; };
struct pair { int x, y; };

/* the makers stay calls: a label */
static struct t mk(long x) { struct t r; if (x > 1000) goto out; r.a = x * 3; r.b = x * 5; r.c = x * 7; out: return r; }
static struct arr mkarr(long x) { struct arr r; r.n = 5; for (int i = 0; i < 5; i++) r.v[i] = x * i; return r; }
static long use(struct t s) { return s.a * 100 + s.b * 10 + s.c; }
static long sum(const long *p, long n) { long s = 0; for (long i = 0; i < n; i++) s = s * 3 + p[i]; return s; }

/* a call's result (:sret): the callee writes it into the caller's frame; read, passed on by value, returned, dropped, called
   through a pointer, its address passed on */
static long kept_get(long x) { return mk(x).c; }
static long kept_pass(long x) { return use(mk(x)); }
static struct t kept_wrap(long x) { return mk(x * 10); }
static void kept_drop(long x) { mk(x); }
static long kept_through(struct t (*f)(long), long x) { return f(x).b; }
static long kept_address(long x) { struct pair p; p.x = x; p.y = 1; return sum(mkarr(x).v - 2, 7) + p.x; }
/* read before its first byte: the place beside it */
static long kept_before(long x) { struct pair p; p.x = x; p.y = 1; p.x += p.y; return mkarr(x).v[-2] + p.x; }
/* beside a call's result, a place before it still made a slot, the frame kept for the result */
static long kept_beside(long x) { struct pair p; p.x = x; p.y = x + 1; long c = mk(x).a; p.x += p.y; return c * 100 + p.x; }
/* the crop gives a call's result a temporary of its own; another gives it a named value's place: `passes run --result-at
   kept_named` points this call's at p, which is read after it */
static long kept_named(long x) { struct t p; p.a = x; mk(x); return p.a; }

/* the variadic area lies past the frame, found from its size */
static long kept_va(int n, ...) {
  struct pair p; p.x = n; p.y = 1;
  __builtin_va_list ap; __builtin_va_start(ap, n);
  long s = 0; for (int i = 0; i < n; i++) s = s * 10 + __builtin_va_arg(ap, long) + p.y;
  __builtin_va_end(ap);
  return s + p.x;
}
/* a parameter passed by value lies in the callee's frame: the call writes it */
static long kept_param(struct t s) { struct pair p; p.x = s.a; p.y = s.b; s.c += p.x; return s.c + p.y; }
/* an object passed by value is copied out of the caller's frame */
static long kept_byvalue(long x) { struct t s; s.a = x; s.b = 2; s.c = 3; return use(s) + s.a; }
/* memory of the stack: below the frame, its end where the frame is */
static long kept_alloca(long x) { struct pair p; p.x = x; long *q = __builtin_alloca(4 * sizeof(long)); q[p.x & 3] = 9; p.y = q[x & 3]; return p.x * 10 + p.y; }
static long kept_vla(int n) { struct pair p; p.x = n; long s = 0; for (int i = 1; i < 4; i++) { long v[n + i]; v[i] = i; s += v[i] * p.x; } p.y = 3; return s + p.y; }
/* a nested function's names are the outer frame's */
static long kept_nested(long x) { struct pair p; p.x = x; p.y = 1; void in(int d) { if (d > 100) return; p.y += p.x * d; } in(2); in(3); return p.y; }
/* nothing names it */
static long gone_pair(long x) { struct pair p; p.x = x; p.y = 4; for (int i = 0; i < 3; i++) p.y += p.x * i; return p.x * 100 + p.y; }

static long live(int which, long x) {
  long v[6] = {10, 20, 30, 40, 50, 60}, r = 0;
  switch (which) {
    case 0: r = kept_get(x); break;
    case 1: r = kept_pass(x); break;
    case 2: r = use(kept_wrap(x)); break;
    case 3: kept_drop(x); break;
    case 4: r = kept_through(mk, x); break;
    case 5: r = kept_address(x); break;
    case 6: r = kept_beside(x); break;
    case 7: r = kept_named(x); break;
    case 8: r = kept_va(3, x, x + 1, x + 2); break;
    case 9: { struct t s = mk(x); r = kept_param(s) + s.c; break; }
    case 10: r = kept_byvalue(x); break;
    case 11: r = kept_alloca(x); break;
    case 12: r = kept_vla(x); break;
    case 13: r = kept_nested(x); break;
    case 14: r = kept_before(x); break;
    default: r = gone_pair(x);
  }
  for (int i = 0; i < 6; i++) r = r * 31 + v[(i + x) % 6];
  return r;
}

int main(int argc, char **argv) {
  static const char *const names[] = {"get", "pass", "wrap", "drop", "through", "address", "beside", "named", "va", "param", "byvalue", "alloca", "vla", "nested", "before", "gone"};
  for (int i = 0; i < 16; i++) say(names[i], live(i, argc + 5));
  return 0;
}
