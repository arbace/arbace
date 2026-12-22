/* K2's c2r, __builtin_alloca (doc/core/SPEC.md §15.3; queue 767): c2r_rt's scoped allocator, a block of musl's malloc after
   a 16-byte link (16-aligned, as gcc's alloca), the list's head marked at the function's entry and the blocks above it freed at
   each exit, a return's value computed first. Each shape: a block read back for the result, blocks in a loop (all live until
   the exit), the alignment, a size of 0, a void function falling off its end, an early return, a recursive function (each
   activation's blocks its own), a dispatch-tier function (a goto into a block), and a struct in a block (20070824-1's shape).
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>

struct node { struct node *next; int v; };

static int sum_copy(const int *src, int n) {
  int *b = __builtin_alloca(n * sizeof(int));
  memcpy(b, src, n * sizeof(int));
  int s = 0;
  for (int i = 0; i < n; i++) s += b[i];
  return s;
}

static int chain(int n) {
  struct node *head = 0;
  for (int i = 1; i <= n; i++) {
    struct node *x = __builtin_alloca(sizeof *x);
    x->v = i * i;
    x->next = head;
    head = x;
  }
  int s = 0;
  for (struct node *x = head; x; x = x->next) s += x->v;
  return s;
}

static int aligned(void) {
  char *p = __builtin_alloca(3);
  char *q = __builtin_alloca(0);
  char *r = __builtin_alloca(40);
  return (((unsigned long) p | (unsigned long) q | (unsigned long) r) & 15) == 0;
}

static char out[32];

static void fill(int n) {
  char *b = __builtin_alloca(n + 1);
  for (int i = 0; i < n; i++) b[i] = 'a' + i;
  b[n] = 0;
  strcpy(out, b);
}

static int early(int k) {
  int *b = __builtin_alloca(4 * sizeof(int));
  b[0] = k;
  if (k < 0) return -b[0];
  b[1] = b[0] * 10;
  return b[1];
}

static int rec(int n) {
  int *b = __builtin_alloca(sizeof(int));
  *b = n;
  if (n == 0) return 0;
  int r = rec(n - 1);
  return r + *b;
}

static int jump(int n) {
  int *b = __builtin_alloca(2 * sizeof(int));
  b[0] = 0;
  if (n > 2) goto in;
  b[0] = 100;
  {
    b[1] = n;
  in:
    b[0] += n;
  }
  return b[0];
}

int main(void) {
  int a[5] = {3, 1, 4, 1, 5};
  printf("sum %d\n", sum_copy(a, 5));
  printf("chain %d\n", chain(6));
  printf("aligned %d\n", aligned());
  fill(5);
  printf("fill %s\n", out);
  printf("early %d %d\n", early(-4), early(3));
  printf("rec %d\n", rec(10));
  printf("jump %d %d\n", jump(5), jump(1));
  return 0;
}
