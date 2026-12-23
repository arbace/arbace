// Two threads, each on its own member of one structure: C's own right, but two `&mut` of the whole would be Rust's two borrows of one
// object. A program that starts a thread has no reference (SPEC.md §15.7.2).
// c2r-ref: add.p - declined a program that starts threads
// c2r-ref: sum.p - declined a program that starts threads
#include <pthread.h>
#include <stdio.h>
struct pair { int a, b; };
static struct pair both;
static void add(struct pair *p, int second) { for (int i = 1; i <= 100; i++) if (second) p->b += i; else p->a += i; }
static int sum(const struct pair *p) { return p->a * 10 + p->b; }
static void *body(void *arg) { add(&both, 1); return arg; }
int main(void) {
  pthread_t t;
  if (pthread_create(&t, 0, body, 0)) return 1;
  add(&both, 0);
  if (pthread_join(t, 0)) return 2;
  printf("%d\n", sum(&both));
  return 0;
}
