/* A chain of arrows, one operation of the unit ((-> p a b)), taken plain (doc/core/SPEC.md §14.13; queue task 863), a program
   of bin/core-kernel cgo-sample: each run must equal ci's. Every member before the last is loaded from its struct, through its
   pointer. Plain and wrong before: the raiser read the last member at the first pointer (p->a->b as p->b). The raiser's fault
   arrow-step (the first member not loaded) breaks it (cgo-controls). A step through an array member is cgo-names.c's (the
   raiser did not raise the program before). */
#include <stdio.h>

struct E { struct E *next, *prev; unsigned indx; unsigned long bits[2]; struct { int k; struct E *in; }; };
struct I { struct E *elt1, *elt2; unsigned word; struct E **cell; };

static unsigned two(struct I *p) { return p->elt1->indx * 10 + p->elt2->indx; }
static unsigned three(struct I *p) { return p->elt1->next->indx * 10 + p->elt2->prev->next->indx; }
static void step(struct I *p) { p->elt1 = p->elt1->next; }
static unsigned long stored(struct I *p) {
  p->elt1->bits[p->word] += 5;
  p->elt2->indx++;
  p->elt2->next->k = 4;
  return p->elt1->bits[1] * 100 + p->elt2->indx;
}
/* a member of an unnamed one */
static int unnamed(struct I *p) { return p->elt1->in->k + p->elt1->k * 10; }
static unsigned call(struct I *(*f)(struct I *), struct I *p) { return f(p)->elt1->next->indx; }
static struct I *self(struct I *p) { p->word = 0; return p; }
static int loop(struct I *p) {
  int n = 0;
  while (p->elt1 && p->elt1->indx != 9) {
    n = n * 10 + p->elt1->indx;
    p->elt1 = p->elt1->next;
  }
  return n;
}

int main(void) {
  struct E a[4] = {{.indx = 1, .bits = {1, 2}}, {.indx = 2, .bits = {3, 4}}, {.indx = 3}, {.indx = 9}};
  struct I it = {&a[0], &a[1], 1, 0};
  for (int i = 0; i < 4; i++) {
    a[i].next = &a[(i + 1) % 4];
    a[i].prev = &a[(i + 3) % 4];
    a[i].in = &a[3 - i];
    a[i].k = i + 5;
  }
  printf("%u %u\n", two(&it), three(&it));
  printf("%lu %d\n", stored(&it), unnamed(&it));
  step(&it);
  printf("%u %u %d\n", two(&it), call(self, &it), loop(&it));
  return 0;
}
