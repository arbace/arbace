/* The harness of a unit's probed types (tools/abiprobe/probe.py writes the tables behind this text): gcc's functions C_* and the Rust ones R_* on
   the same bytes. A line `FAIL PART TYPE: ...` a difference; the last line counts. Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long ul; typedef unsigned char uc;
enum { F_l, F_r, F_w, F_k, F_b, F_h, F_g, F_q, F_n, F_z, F_v, F_cv, F_s, F_cs, F_cp, F_u, F_cu, F_t, F_ct, F_e, F_ce,
  F_sa, F_csa, F_sb, F_csb, F_y, F_cy, F_rp, F_N };
static const char *const what[F_N] = { "layout", "members read", "members written", "copy", "built", "built of one member", "a local changed", "chosen", "given back", "a local of one member",
  "by value", "by value, called", "by value behind six", "by value behind six, called", "by value through a pointer", "returned", "returned, called", "passed and returned", "passed and returned, called", "enum", "enum, called",
  "by value behind seven", "by value behind seven, called", "by value on the stack", "by value on the stack, called", "written over by its callee", "written over by its callee, the caller's own", "returned with more in its registers" };
struct probe { int n; const char *name; ul size; int is_enum, by, nl, nv; const uc *mask; void *f[F_N][2]; };
struct narrow { const char *name; void *n[2], *o[2], *g[2]; };
struct fixed { const char *name; void *c[2], *k, *f[2]; };
#define BIG (1 << 21)
static uc A[2][2 * BIG] __attribute__((aligned(4096))), S[2 * BIG] __attribute__((aligned(4096))), M[BIG];
static ul o1[1 << 16], o2[1 << 16], v[1 << 16];
static long fails, calls, refused, old_gcc, gone; static int parts[5], later;
static sigjmp_buf back;
static void hit(int s) { siglongjmp(back, s); }
static ul seed = 88172645463325252ul;
static ul rnd(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return seed; }
static void fail(int part, const char *t, int f, const char *how, ul at, ul c, ul r) {
  fails++; parts[part]++;
  if (parts[part] <= 400) printf("FAIL %d %s: %s: %s at %lu: %lx, Rust's %lx\n", part, t, what[f], how, at, c, r);
}
static void mask(const struct probe *p) { const uc *m = p->mask; ul at = 0; for (;;) { ul n = m[0] | m[1] << 8; if (!n) break; memset(M + at, m[2], n); at += n; m += 3; } }
/* The bytes C and R of a type's object: the members' agree; padding agrees, is zero or is the source's (F takes one, at S: C may copy an object
   whole or by its members), never what was there before (0xaa) unless gcc leaves it too. */
static void same(int part, const struct probe *p, int f, const uc *c, const uc *r) {
  int from = f == F_k || f == F_g || f == F_q;
  for (ul i = 0; i < p->size; i++) {
    uc d = c[i] ^ r[i];
    if (d & M[i]) { fail(part, p->name, f, "a member's byte", i, c[i], r[i]); return; }
    if (d & ~M[i] && r[i] & ~M[i] && !(from && !((r[i] ^ S[i]) & ~M[i]))) { fail(part, p->name, f, "padding", i, c[i], r[i]); return; }
  }
  for (ul i = 0; i < p->size; i++) if ((uc)~M[i] && (c[i] & ~M[i]) == (0xaa & ~M[i])) { old_gcc++; break; }
}
static void values(int round, int n) { for (int i = 0; i < n; i++) v[i] = round == 0 ? ~0ul : round == 1 ? 0 : round == 2 ? 1 : round == 3 ? 0x8080808080808080ul : rnd(); }
/* An object of p at S, and one behind it: bytes at random, its members as gcc writes them (a _Bool is 0 or 1) */
static void source(const struct probe *p) {
  for (ul i = 0; i < 2 * p->size; i++) S[i] = rnd() | 1;
  if (p->f[F_w][0]) { ((void (*)(void *, ul *))p->f[F_w][0])(S, v); ((void (*)(void *, ul *))p->f[F_w][0])(S + p->size, v + 1); }
}
/* old bytes where the next frames stand */
__attribute__((noinline)) static void dirty(int by) { volatile uc b[4096]; for (int i = 0; i < 4096; i += by) b[i] = 0xaa; }
static int both(const struct probe *p, int f) {
  if (!p->f[f][0]) return 0;
  if (!p->f[f][1]) { refused += !later; return 0; }
  calls++; return 1;
}
#ifdef __aarch64__
/* A structure of up to 16 bytes in its registers, what it does not hold there at random: as an argument, from the register gcc takes it, and as a result. */
ul loose_pair[2]; void loose_result2(void);
__asm__(".text\nloose_result2: adrp x9, loose_pair\n add x9, x9, :lo12:loose_pair\n ldp x0, x1, [x9]\n ret\n");
static int members_apart(const struct probe *p, const uc *a) { for (ul i = 0; i < p->size; i++) if ((a[i] ^ S[i]) & M[i]) return i + 1; return 0; }
static int raw(const struct probe *p) {
  long (*g[2])(long, ul, ul, ul, ul, ul) = { p->f[F_v][0], p->f[F_v][1] }; int even = -1, bad;
  if (p->size > 16) return 0;
  if (g[0]) for (int l = 0; l < 2; l++) {  /* 0 gcc's, which says where it begins; 1 the Rust one */
    if (!g[l]) return 0;
    for (int e = 0; e < 2; e++) {
      ul r[2] = { rnd(), rnd() }, o = (ul)A[0]; long x; memcpy(r, S, p->size); memset(A[0], 0xaa, 16);
      if (l && e != even) continue;
      x = e ? g[l](5, rnd(), r[0], p->size > 8 ? r[1] : 7, p->size > 8 ? 7 : o, o) : p->size > 8 ? g[l](5, r[0], r[1], 7, o, o) : g[l](5, r[0], 7, o, o, o);
      bad = x != 162 ? -1 : members_apart(p, A[0]);
      if (!l && !bad) { even = e; break; }
      if (l) { calls++; if (bad) { fail(2, p->name, F_v, "more in its registers than it holds", bad > 0 ? bad - 1 : 0, bad > 0 ? S[bad - 1] : 162, bad > 0 ? A[0][bad - 1] : x); return 1; } }
    }
    if (even < 0) { fail(2, p->name, F_v, "gcc's own from no register asked", 0, 0, 0); return 1; }
  }
  for (int l = 0; l < 2; l++) if (p->f[F_rp][l]) {
    loose_pair[0] = rnd(); loose_pair[1] = rnd(); memcpy(loose_pair, S, p->size); memset(A[0], 0xaa, 16); calls++;
    ((void (*)(void *, void *))p->f[F_rp][l])(A[0], loose_result2);
    if ((bad = members_apart(p, A[0]))) { fail(2, p->name, F_rp, l ? "the Rust caller" : "gcc's own", bad - 1, S[bad - 1], A[0][bad - 1]); return 1; }
  }
  return 0;
}
#endif
static void one(const struct probe *p) {
  int s; static int f; const char *t = p->name;
  if ((s = sigsetjmp(back, 1))) { fail(f <= F_w ? 1 : f <= F_z ? 3 : f <= F_ct || f >= F_sa ? 2 : 4, t, f, s == SIGSEGV ? "a segmentation fault" : "a signal", 0, 0, s); return; }
  later = 0;
  if (p->size > BIG / 2 || p->nl > 65000 || p->nv > 65000) { gone++; return; }
  if (p->is_enum) {
    if (both(p, f = F_l)) {
      ((void (*)(ul *))p->f[f][0])(o1); ((void (*)(ul *))p->f[f][1])(o2);
      for (int i = 0; i < p->nl; i++) if (o1[i] != o2[i]) { fail(4, t, f, i < 3 ? "size, alignment or sign" : "a constant", i, o1[i], o2[i]); break; }
    }
    if (p->f[F_e][1] && both(p, f = F_ce)) {
      ul m = p->size >= 8 ? ~0ul : (1ul << 8 * p->size) - 1; int neg = o1[2];
      for (int i = 0; i < 24; i++) for (int a = 0; a < 2; a++) {
        ul x = i < 4 ? m >> i : i < 8 ? (m >> 1) + i - 6 : i < 12 ? i - 8 : rnd(), want = (a ? x : 0ul) & m;
        if (neg && want & (m >> 1) + 1) want |= ~m;
        ul c = ((ul (*)(long, long, long))p->f[f][0])(a, x, 0), r = ((ul (*)(long, long, long))p->f[f][1])(a, x, 0);
        if (c != want) { fail(4, t, f, "gcc calls Rust", i, want, c); return; }
        if (r != want) { fail(4, t, f, "Rust calls gcc", i, want, r); return; }
      }
    }
    return;
  }
  mask(p);
  if (both(p, f = F_l)) {
    ((void (*)(void *, ul *))p->f[f][0])(S, o1); ((void (*)(void *, ul *))p->f[f][1])(S, o2);
    for (int i = 0; i < p->nl; i++) if (o1[i] != o2[i]) { fail(1, t, f, i < 3 ? "size or alignment" : i & 1 ? "an offset" : "a member's size", i, o1[i], o2[i]); break; }
    if (o1[0] != p->size) fail(1, t, f, "gcc's two sizes", 0, p->size, o1[0]);
  }
  for (int round = 0; round < 8; round++) {
    later = round;
    values(round, p->nv + 1);
    if (both(p, f = F_w)) for (int z = 0; z < 2; z++) {
      memset(A[0], z ? 0xaa : 0, p->size); memset(A[1], z ? 0xaa : 0, p->size);
      ((void (*)(void *, ul *))p->f[f][0])(A[0], v); ((void (*)(void *, ul *))p->f[f][1])(A[1], v);
      for (ul i = 0; i < p->size; i++) if (A[0][i] != A[1][i]) { fail(1, t, f, "a byte", i, A[0][i], A[1][i]); return; }
    }
    source(p);
    if (both(p, f = F_r)) {
      ((void (*)(void *, ul *))p->f[f][0])(S, o1); ((void (*)(void *, ul *))p->f[f][1])(S, o2);
      for (int i = 0; i < p->nv; i++) if (o1[i] != o2[i]) { fail(1, t, f, "a member", i, o1[i], o2[i]); return; }
    }
    if (both(p, f = F_k)) {
      memset(A[0], 0xaa, p->size); memset(A[1], 0xaa, p->size);
      ((void (*)(void *, void *))p->f[f][0])(A[0], S); ((void (*)(void *, void *))p->f[f][1])(A[1], S); same(3, p, f, A[0], A[1]);
    }
    for (f = F_b; f <= F_z; f++) if (both(p, f)) {
      memset(A[0], 0xaa, p->size); memset(A[1], 0xaa, p->size);
      ((void (*)(void *, ul *, void *))p->f[f][0])(A[0], v, S); ((void (*)(void *, ul *, void *))p->f[f][1])(A[1], v, S); same(3, p, f, A[0], A[1]);
    }
    /* by value: 0 gcc calls Rust, 1 Rust calls gcc */
    for (int w = 0; w < 2; w++) {
      static const int pair[][2] = { { F_cv, F_v }, { F_cs, F_s }, { F_cp, F_v }, { F_cu, F_u }, { F_ct, F_t },
        { F_csa, F_sa }, { F_csb, F_sb }, { F_cy, F_y } };
      for (int k = 0; k < 8; k++) {
        void *c = p->f[f = pair[k][0]][w], *g = p->f[pair[k][1]][!w];
        if (!p->f[f][0]) continue;
        if (!c || !g) { refused += !later; continue; }
        calls++; memset(A[0], 0xaa, p->size); dirty(1);
        if (k < 3 || k > 4 && k < 7) {
          long x = k == 2 ? ((long (*)(void *, void *, void *))c)(g, S, A[0]) : ((long (*)(void *, void *))c)(S, A[0]);
          if (x != 162) { fail(2, t, f, w ? "Rust calls gcc, a scalar beside it" : "gcc calls Rust, a scalar beside it", 0, 162, x); return; }
        } else ((void (*)(void *, void *))c)(A[0], S);
        /* (a larger one goes through memory, its padding with it: the source's or zero, nothing else's) */
        if (p->size > 16) for (ul i = 0; i < p->size; i++) if ((A[0][i] ^ S[i]) & ~M[i] && A[0][i] & ~M[i]) { fail(3, t, f, w ? "padding given, Rust calls gcc" : "padding given, gcc calls Rust", i, S[i], A[0][i]); break; }
        for (ul i = 0; i < p->size; i++) if ((A[0][i] ^ S[i]) & M[i]) { fail(2, t, f, w ? "Rust calls gcc" : "gcc calls Rust", i, S[i], A[0][i]); return; }
      }
    }
#ifdef __aarch64__
    f = F_v; if (raw(p)) return;
#endif
  }
}
static const struct probe probes[]; static const struct narrow narrows[]; static const struct fixed fixeds[];
#ifdef __aarch64__
static void *const stacked[12];
#endif
/* a result whose register holds more than its type: what the type does not hold is no answer */
ul loose; void loose_result(void);
#ifdef __aarch64__
__asm__(".text\nloose_result: adrp x9, loose\n ldr x0, [x9, :lo12:loose]\n ret\n");
#else
__asm__(".text\nloose_result: movq loose(%rip), %rax\n ret\n");
#endif
static void slim(const struct narrow *p) {
  int s; const char *t = p->name;
  if ((s = sigsetjmp(back, 1))) { fail(4, t, F_e, "a signal", 0, 0, s); return; }
  if (!p->n[1] || !p->o[1] || !p->g[1]) { refused++; return; }
  for (int i = 0; i < 40; i++) {
    long x = i < 3 ? i - 1 : i < 20 ? 1l << (i - 3) : (long)rnd(), y = i & 1 ? ~x : 0; calls++;
    for (int a = 0; a < 2; a++) {
      long c = ((long (*)(long, long, long))p->o[0])(a, x, y), r = ((long (*)(long, long, long))p->o[1])(a, x, y);
      if (c != r) { fail(4, t, F_ce, "over the border", i, c, r); return; }
    }
#ifdef __aarch64__
    /* a narrow argument whose register holds more: the callee may assume nothing of the bits above it (a _Bool is 0 or 1 in its byte) */
    { ul k = !strcmp(t, "_Bool") ? 0xff : strstr(t, "short") ? 0xffff : strstr(t, "int") ? 0xffffffff : 0xff, u = (rnd() & ~k) | (!strcmp(t, "_Bool") ? i & 1 : (ul)x & k), w = rnd();
      for (int q = 0; q < 3; q++) {
        long (*g)(long, ul, ul) = p->n[1], (*m)(long, long, long, long, long, long, long, long, ul, long) = 0; long r;
        for (int j = 0; q == 2 && narrows[j].name; j++) if (!strcmp(narrows[j].name, t)) m = stacked[2 * j + 1];
        if (q == 2 && !m) { refused += !i; break; }
        r = q == 2 ? m(1, 2, 3, 4, 5, 6, 7, 8, u, 1) : q ? g(1, u, w) : g(0, !strcmp(t, "_Bool") ? w & ~0xfful : w, u);
        if ((r ^ (long)u) & k) { fail(4, t, F_ce, q == 2 ? "more in its place on the stack" : "an argument with more in its register", i, u & k, r & k); return; } } }
#endif
    loose = i & 1 ? rnd() << 32 | (ul)x : rnd() & ~0xfful;
    if (!strcmp(t, "_Bool")) loose = (rnd() & ~0xfful) | (i & 1);
    long c = ((long (*)(void *))p->g[0])(loose_result), r = ((long (*)(void *))p->g[1])(loose_result);
    if (c != r) { fail(4, t, F_ce, "a result with more in its register", i, c, r); return; }
  }
}
/* arguments that are no structure of the unit's: C's own call says what is wanted */
static void set(const struct fixed *p) {
  int s; const char *t = p->name; static const char *const how[2] = { "gcc calls Rust", "Rust calls gcc" };
  if ((s = sigsetjmp(back, 1))) { fail(2, t, F_v, "a signal", 0, 0, s); return; }
  for (int w = 0; w < 2; w++) {
    if (!p->c[w] || !p->f[!w]) { refused++; printf("left %s: %s\n", t, how[w]); continue; }
    long want = ((long (*)(void))p->k)(), got = (dirty(1), ((long (*)(void))p->c[w])()); calls++;
    if (want != got) fail(2, t, F_v, how[w], 0, want, got);
  }
}
static int run(int c, char **a) {
  static char st[1 << 16]; stack_t ss = { .ss_sp = st, .ss_size = sizeof st }; sigaltstack(&ss, 0);
  int types = 0; struct sigaction sa = { .sa_handler = hit, .sa_flags = SA_ONSTACK }; sigaction(SIGSEGV, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGILL, &sa, 0); sigaction(SIGFPE, &sa, 0); sigaction(SIGTRAP, &sa, 0);
  for (const struct probe *p = probes; p->n; p++) { if (c > 1 && strcmp(a[1], p->name)) continue; types++; one(p); fflush(stdout); }
  if (c < 2) for (const struct narrow *p = narrows; p->name; p++) slim(p);
  if (c < 2) for (const struct fixed *p = fixeds; p->name; p++) set(p);
  printf("%ld differences (layout %d, by value %d, padding %d, enums and narrow types %d) over %d types, %ld calls; %ld probes refused by c2r; %ld types too large; gcc leaves old bytes in padding %ld times\n",
    fails, parts[1], parts[2], parts[3], parts[4], types, calls, refused, gone, old_gcc);
  return !calls ? 2 : fails != 0;
}
