/* K3-S7's road to the boot (doc/core/SPEC.md §15.20): what the files the boot runs through need of c2r, each a shape c2r refused
   or changed before: GNU's cleanup attribute on every way out of a scope, in a loop, before a return's
   value is lost, in a statement expression and in a scope that ends before its block; a designated initializer whose values
   have effects; an asm operand that is a constant under a register's constraint; an object aligned over its type; an inline function whose
   asm takes a parameter as an immediate, which no wrapper of it can call. Judged by
   core-kernel c2r-objects-judge against gcc's object of this file, linked with object-path.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-mutant: cleanup */
/* c2r-mutant: cleanup-scope */
/* c2r-mutant: cleanup-exit */
/* c2r-mutant: asm-const */
/* c2r-mutant: over-align */
/* c2r-mutant: imm-wrapper */
/* c2r-mutant: own-part */
/* c2r-mutant: weak-own */
/* c2r-mutant: names-suffix */
extern void trace(int);
static int told(int v) { trace(v); return v; }

/* boxes in one another: an open one is a number, which it is, and it's closed where its scope ends, by whatever way */
static int depth[2];
static inline int opened(int which) { depth[which]++; trace(11 + which); return which + 1; }
static inline void closed(int *box) { if (*box) { depth[*box - 1]--; trace(20 + *box); } }
static int seen(void) { return depth[0] * 10 + depth[1]; }

/* a local named as c2r names a guard (_c2r_g2; §15.24): with the old map of names the guard hides it, and rustc refuses its reads */
int guard_names(int k) { int _c2r_g2 = 5, _c2r_g1 = k; int a __attribute__((__cleanup__(closed))) = opened(0); { int b __attribute__((__cleanup__(closed))) = opened(1); _c2r_g2 += seen(); _c2r_g1 += _c2r_g2; } return _c2r_g2 * 100 + _c2r_g1; }

int walk(int n) {
  int a __attribute__((__cleanup__(closed))) = opened(0);
  int sum = 0, i;
  for (i = 0; i < n; i++) {
    int b __attribute__((__cleanup__(closed))) = opened(1);
    if (i == 1) continue;
    if (i == 4) return sum * 100 + seen();
    sum += i + seen();
    if (i == 3 && n == 4) break;
  }
  { int c __attribute__((__cleanup__(closed))) = opened(1); trace(seen()); }
  trace(seen());
  return sum;
}
int held_once(void) {
  int v = ({ int a __attribute__((__cleanup__(closed))) = opened(0); seen(); });
  ({ int b __attribute__((__cleanup__(closed))) = opened(1); trace(seen()); });
  for (int d __attribute__((__cleanup__(closed))) = opened(1), *step = &d, n = 0; n < 4; n += *step) trace(seen() + 100 + n);
  return v * 100 + seen();
}

/* the dispatch tier's: labels jumped to forward and backward, in a guard's scope and out of it */
int turns(int n) {
  int left = n, k = 0;
  if (n == 2) goto again;
  k--;
again:
  {
    int a __attribute__((__cleanup__(closed))) = opened(0);
    if (left > 2) { left--; goto again; }
    int b __attribute__((__cleanup__(closed))) = opened(1);
retry:
    trace(seen() + 200);
    if (k++ < n) goto retry;
    if (left == 1) goto out;
    if (n == 7) return seen();
    left--;
    { int c __attribute__((__cleanup__(closed))) = opened(0); if (k > 9) k = 0; }
    if (left > 0) goto again;
  }
  trace(seen() + 300);
out:
  return left * 1000 + seen();
}

/* an inline function two calls away from any of external linkage */
static inline int far2(int v) { return v * 3; }
static inline int far1(int v) { return far2(v) + 1; }
int far(int v) { return far1(v); }

struct desc { unsigned short size; const void *at; int more[2]; };
int desc_sum(int k) {
  struct desc d = { .at = (told(3), &depth), .size = (unsigned short)told(k * 8 - 1), .more[1] = told(5) };
  return d.size + (d.at == &depth) + d.more[0] + d.more[1];
}

enum { LEAF = 3 };
int leaf_sum(int v) {
  int r;
  told(v);
  asm("leal (%1,%2), %0" : "=r" (r) : "r" (LEAF * 8), "r" (v) : "cc");
  asm("addl %1, %0" : "+r" (r) : "r" (LEAF) : "cc");
  return r;
}

#define LINE (1UL << 6)
static char page[LINE * 4] __attribute__((__aligned__(LINE * 2)));
int counted __attribute__((__aligned__(64))) = 5;
static int low(const void *p, unsigned long n) { return (int)((unsigned long)p & (n - 1)); }
int aligned_low(int i) {
  static short last __attribute__((__aligned__(32)));
  int own[2] __attribute__((__aligned__(32))) = { i, 7 };
  page[i] = 9;
  last += own[1];
  own[0] += page[i] + counted++;
  return low(page, 128) + low(&counted, 64) + low(own, 32) + low(&last, 32) + own[0] * 10 + last;
}

/* an element's address from the instruction's own: the array and the element are both the text's, no register's */
static inline __attribute__((__always_inline__)) int *element(const void *of, int n) {
  int *at;
  asm("leaq %c1+4*%c2(%%rip), %0" : "=r" (at) : "i" (of), "i" (n));
  return at;
}
static inline __attribute__((__always_inline__)) int plus_imm(int v, unsigned short k) {
  asm("addl %1, %0" : "+r" (v) : "i" (k) : "cc");
  return v;
}
extern __attribute__((__visibility__("hidden"))) void trace_end(void);
static int table[3] = { 4, 5, 6 }, lone = 8;
int near_sum(int i) {
  int *t = element(table, 1), *c = element((const void *)(unsigned long)&lone, 0);
  t[-1]++;
  return t[i - 1] + (c == &lone) + *c + (element(trace_end, 0) == (void *)trace_end) + plus_imm(i, LEAF << 4) + plus_imm(i, 7)
    + plus_imm(1, 7) + table[0];
}

/* weak functions used in their own unit: one that the other unit replaces, by a call, an address and a table's; one it does not */
int __attribute__((weak)) arch_setup(int v) { return v; }
int __attribute__((weak)) arch_name(int v) { return v + 100; }
static int (*const steps[])(int) = { arch_setup, arch_name };
int started(int v) {
  int (*volatile f)(int) = arch_setup;
  return arch_setup(v) * 1000 + f(v) * 100 + steps[0](v) + arch_name(v) + steps[1](v);
}
