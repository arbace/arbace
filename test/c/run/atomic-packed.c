/* ci-run verdict: exit 0. The atomic builtins on objects at less than their size's alignment: a packed structure's members, a type
   of alignment 1, a structure of chars. gcc 15.2 looks at the size alone (c-common.cc, atomic_size_supported_p): 1, 2, 4 and 8 bytes are the
   machine's instruction at the address as it stands, the generic forms' too, and no libatomic is called. The object keeps clear of a
   cache line's end, where a locked instruction would be slow and a plain load torn. */
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
struct P { char c; int i; long l; short s; char t; unsigned u; void *p; float f; char e; };
#pragma pack(pop)
typedef int A1 __attribute__((aligned(1)));
struct C4 { char a[4]; };
struct H2 { short a, b; };
static struct P g __attribute__((aligned(64)));
static char raw[64] __attribute__((aligned(64)));
static int bad;
#define CK(x) do { if (!(x)) { bad++; printf("line %d: %s\n", __LINE__, #x); } } while (0)

static void *work(void *a) {
  for (int k = 0; k < 2000; k++) {
    int e, n;
    __atomic_load(&g.i, &e, __ATOMIC_ACQUIRE);
    do n = e + 1; while (!__atomic_compare_exchange(&g.i, &e, &n, 0, __ATOMIC_SEQ_CST, __ATOMIC_ACQUIRE));
    __atomic_fetch_add(&g.l, 3, __ATOMIC_SEQ_CST);
    __sync_fetch_and_add(&g.s, 1);
    __atomic_add_fetch(&g.u, 2, __ATOMIC_RELEASE);
  }
  return 0;
}

int main(void) {
  struct P b;
  memset(&g, 0x11, sizeof g);
  int i = -5, ri = 0;
  long l = 1L << 40, rl;
  short s = -3, rs;
  __atomic_store(&g.i, &i, __ATOMIC_SEQ_CST);
  __atomic_load(&g.i, &ri, __ATOMIC_SEQ_CST);
  CK(ri == -5 && g.c == 0x11 && (g.l & 0xff) == 0x11);
  __atomic_exchange(&g.l, &l, &rl, __ATOMIC_SEQ_CST);
  CK(rl == 0x1111111111111111 && g.l == 1L << 40 && g.i == -5 && g.s == 0x1111);
  __atomic_exchange(&g.s, &s, &rs, __ATOMIC_ACQ_REL);
  CK(rs == 0x1111 && g.s == -3 && g.t == 0x11);
  ri = 7, i = 9;
  CK(!__atomic_compare_exchange(&g.i, &ri, &i, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST) && ri == -5 && g.i == -5);
  CK(__atomic_compare_exchange(&g.i, &ri, &i, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST) && ri == -5 && g.i == 9);
  float f = 1.5f, rf;
  __atomic_exchange(&g.f, &f, &rf, __ATOMIC_SEQ_CST);
  CK(g.f == 1.5f && g.e == 0x11);
  void *p = &g, *rp;
  __atomic_store(&g.p, &p, __ATOMIC_SEQ_CST);
  __atomic_load(&g.p, &rp, __ATOMIC_SEQ_CST);
  CK(rp == &g);

  /* an operand of the generic forms may lie anywhere too */
  memcpy(&b, &g, sizeof b);
  int n = 77;
  __atomic_exchange(&n, &b.i, &b.u, __ATOMIC_SEQ_CST);
  CK(n == 9 && b.u == 77);
  A1 *a = (A1 *)(raw + 3);
  i = 0x01020304;
  __atomic_store(a, &i, __ATOMIC_SEQ_CST);
  CK(raw[3] == 4 && raw[6] == 1 && raw[2] == 0 && raw[7] == 0);
  struct C4 c = {"wxyz"}, rc;
  __atomic_exchange((struct C4 *)(raw + 3), &c, &rc, __ATOMIC_SEQ_CST);
  CK(!memcmp(raw + 3, "wxyz", 4) && rc.a[0] == 4);
  struct H2 h = {5, 6}, rh;
  __atomic_store((struct H2 *)(raw + 9), &h, __ATOMIC_SEQ_CST);
  __atomic_load((struct H2 *)(raw + 9), &rh, __ATOMIC_SEQ_CST);
  CK(rh.a == 5 && rh.b == 6 && raw[9] == 5 && raw[11] == 6);

  g.i = 0, g.l = 0, g.s = 0, g.u = 0;
  pthread_t t[3];
  for (int k = 0; k < 3; k++) pthread_create(&t[k], 0, work, 0);
  for (int k = 0; k < 3; k++) pthread_join(t[k], 0);
  CK(g.i == 6000 && g.l == 18000 && g.s == 6000 && g.u == 12000);
  return bad != 0;
}
