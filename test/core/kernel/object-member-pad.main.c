/* object-member-pad.c's harness */
#include <stdio.h>
#include <string.h>
struct pair { char c; int i; };
struct key { char c; int i; short s; };
struct late { char kind; union { struct { int id; long until; } a; long x[2]; } u; };
struct hold { struct pair p; long z; };
__attribute__((noipa)) void see(const void *p, unsigned long n) { for (unsigned long i = 0; i < n; i++) printf("%02x", ((const unsigned char *) p)[i]); printf("\n"); }
/* (registers and the stack hold 0x5a, but what the value itself says; the padding of a structure in a register is zero) */
__attribute__((noipa)) static void dirty(void) { volatile unsigned char b[2048]; int i; for (i = 0; i < 2048; i++) b[i] = 0x5a; }
__attribute__((noipa)) struct pair made(int i) { struct pair p; memset(&p, 0, sizeof p); p.c = 1; p.i = i; return p; }
__attribute__((noipa)) struct key madek(int i) { struct key p; memset(&p, 0, sizeof p); p.c = 1; p.i = i; p.s = 9; return p; }
void read_member(struct pair *), called_member(int), element(struct pair *, int), whole_kept(struct key *), whole_called(int), two_deep(struct pair *, struct hold *),
    with_union(struct late *), either(struct pair *, int), unseen(struct pair *, int), literal(struct pair *), again(struct pair *, int), asked(int), head(int);
long by_asm(struct pair *);
#define P(e) do { dirty(); printf("%s ", #e); e; } while (0)
int main(void) {
  struct pair q; struct key k; struct late l; struct hold h;
  memset(&q, 0, sizeof q); q.c = 1; q.i = 5; memset(&k, 0, sizeof k); k.c = 1; k.i = 2; k.s = 3; memset(&h, 0, sizeof h); h.p.c = 7; h.p.i = 8; h.z = 9;
  memset(&l, 0, sizeof l); l.kind = 1; l.u.x[0] = 0x1122334455667788; l.u.x[1] = -2;
  P(read_member(&q)); P(called_member(5)); P(element(&q, 6)); P(whole_kept(&k)); P(whole_called(4)); P(two_deep(&q, &h)); P(with_union(&l)); P(either(&q, 0)); P(either(&q, 1));
  P(unseen(&q, 2)); P(literal(&q)); P(again(&q, 2)); P(asked(3)); P(head(1)); P(head(2)); dirty(); printf("%lx\n", by_asm(&q));
  return 0;
}
