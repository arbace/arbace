/* ci-run verdict: exit 0. Anonymous mappings side by side (native-windows-1223): crt gives them from one reservation, joins neighbours
   that agree in protection and sharing, and fills the holes munmap leaves, as Linux does. What a program can see must stay: each
   mapping's own bytes, zeros in a hole mapped again, a fault in a hole and in a page without access, sharing kept through madvise,
   a mapping split and joined by mprotect, mremap's copy. It asks no address: gcc's run on Linux passes too. */
#define _GNU_SOURCE
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
enum { P = 4096, N = 64 };
static sigjmp_buf j;
static void h(int s) { (void)s; siglongjmp(j, 1); }
static int faults(volatile char *p, int w) { if (sigsetjmp(j, 1)) return 1; if (w) *p = 1; else (void)*p; return 0; }
static char *map(size_t n, int prot, int share) { char *p = mmap(0, n, prot, share | MAP_ANONYMOUS, -1, 0); return p == MAP_FAILED ? 0 : p; }
static int all(const char *p, size_t n, int c) { for (size_t i = 0; i < n; i++) if (p[i] != (char)c) return 0; return 1; }
#define CHECK(x) { n++; if (!(x)) { printf("%d: %s\n", n, #x); return n; } }
int main(void) {
  int n = 0; char *a[N];
  signal(SIGSEGV, h);
  for (int i = 0; i < N; i++) { size_t k = (i % 5 + 1) * P; a[i] = map(k, 3, MAP_PRIVATE); CHECK(a[i] && all(a[i], k, 0)); memset(a[i], i + 1, k); }
  for (int i = 0; i < N; i++) CHECK(all(a[i], (i % 5 + 1) * P, i + 1));
  for (int i = 1; i < N; i += 2) CHECK(!munmap(a[i], (i % 5 + 1) * P));
  for (int i = 1; i < N; i += 2) CHECK(faults(a[i], 0) && faults(a[i] + P - 1, 1));
  for (int i = 0; i < N; i += 2) CHECK(all(a[i], (i % 5 + 1) * P, i + 1));
  for (int i = 1; i < N; i += 2) { size_t k = ((i + 2) % 5 + 1) * P; a[i] = map(k, 3, MAP_PRIVATE); CHECK(a[i] && all(a[i], k, 0)); memset(a[i], -i, k); }
  for (int i = 0; i < N; i += 2) CHECK(all(a[i], (i % 5 + 1) * P, i + 1));
  for (int i = 1; i < N; i += 2) CHECK(all(a[i], ((i + 2) % 5 + 1) * P, -i));
  /* a part of one mapping: its middle page without access, read-only, then as before */
  char *p = map(5 * P, 3, MAP_PRIVATE); memset(p, 9, 5 * P);
  CHECK(!mprotect(p + 2 * P, P, PROT_NONE)); CHECK(faults(p + 2 * P, 0)); CHECK(!faults(p + 2 * P - 1, 1)); CHECK(!faults(p + 3 * P, 1));
  p[2 * P - 1] = p[3 * P] = 9;
  CHECK(!mprotect(p + 2 * P, P, PROT_READ)); CHECK(faults(p + 2 * P, 1)); CHECK(!faults(p + 2 * P, 0));
  CHECK(!mprotect(p + 2 * P, P, 3)); CHECK(all(p, 5 * P, 9)); memset(p + P, 8, 3 * P); CHECK(all(p + P, 3 * P, 8));
  /* made without access, opened in parts (musl's malloc does so) */
  char *g = map(4 * P, PROT_NONE, MAP_PRIVATE); CHECK(faults(g, 0)); CHECK(!mprotect(g, 2 * P, 3)); memset(g, 7, 2 * P); CHECK(faults(g + 2 * P, 1));
  CHECK(!mprotect(g + 2 * P, 2 * P, 3)); CHECK(all(g, 2 * P, 7) && all(g + 2 * P, 2 * P, 0));
  /* a private and a shared one beside each other: MADV_DONTNEED drops the first's bytes alone */
  char *q = map(2 * P, 3, MAP_PRIVATE), *s = map(2 * P, 3, MAP_SHARED); memset(q, 5, 2 * P); memset(s, 6, 2 * P);
  CHECK(!madvise(q, 2 * P, MADV_DONTNEED) && !madvise(s, 2 * P, MADV_DONTNEED)); CHECK(all(q, 2 * P, 0)); CHECK(all(s, 2 * P, 6));
  /* two shared ones side by side stay two: an mremap over both is EFAULT on Linux */
  char *s1 = map(P, 3, MAP_SHARED), *s2 = map(P, 3, MAP_SHARED), *lo = s1 < s2 ? s1 : s2;
  if (s1 - s2 == P || s2 - s1 == P) CHECK(mremap(lo, 2 * P, 3 * P, MREMAP_MAYMOVE) == MAP_FAILED);
  /* grown: a private one (a shared one's object keeps its size on Linux: SIGBUS past it) */
  memset(q, 6, 2 * P); char *r = mremap(q, 2 * P, 6 * P, MREMAP_MAYMOVE); CHECK(r != MAP_FAILED && all(r, 2 * P, 6) && all(r + 2 * P, 4 * P, 0));
  /* a hole mapped by its address, and one too small for what is asked */
  char *t = map(3 * P, 3, MAP_PRIVATE); memset(t, 4, 3 * P); CHECK(!munmap(t + P, P));
  CHECK(mmap(t + P, P, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == t + P); CHECK(all(t + P, P, 0) && all(t, P, 4) && all(t + 2 * P, P, 4));
  CHECK(!munmap(t + P, P)); char *u = map(2 * P, 3, MAP_PRIVATE); memset(u, 3, 2 * P); CHECK(all(t, P, 4) && all(t + 2 * P, P, 4) && all(u, 2 * P, 3));
  /* past what one reservation holds, and one mapped by itself */
  for (int i = 0; i < 12; i++) { size_t k = 40u << 20; char *b = map(k, 3, MAP_PRIVATE); CHECK(b && !b[0] && !b[k - 1]); b[0] = b[k - 1] = 1; if (i & 1) CHECK(!munmap(b, k)); }
  char *big = map(100u << 20, 3, MAP_PRIVATE); CHECK(big && !big[(100u << 20) - 1]); CHECK(!munmap(big, 100u << 20)); CHECK(faults(big, 0));
  CHECK(all(p, P, 9) && all(r, 2 * P, 6) && all(s, 2 * P, 6));
  puts("ok");
  return 0;
}
