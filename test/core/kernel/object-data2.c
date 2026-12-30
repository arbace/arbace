/* K3-S7's road to the boot (doc/core/SPEC.md §15.20): the constants of tables and what stands beside them: the address
   of a member or an element of a static in another's initializer, its own too (a list's head); a compound literal in a
   block-scope static; an integer whose initializer is an address; a designator's index and a case label the checker folds; _Generic; an asm operand that is a register variable.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-data2.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-mutant: static-part */
/* c2r-mutant: static-literal */
/* c2r-mutant: case-value */
/* c2r-mutant: generic-choice */
/* c2r-mutant: asm-register */
/* c2r-mutant: desig-fold */
/* c2r-mutant: static-word */
/* c2r-mutant: va-copy-held */
/* c2r-mutant: return-addr */
struct link { struct link *next, *prev; };
struct attr { const char *name; int mode; };
struct dev_attr { int lead; struct attr attr; int tail[4]; };
static struct dev_attr one = { 1, { "one", 0444 }, { 1, 2, 3, 4 } }, two = { 2, { "two", 0644 }, { 5, 6, 7, 8 } };
static struct attr *attrs[] = { &one.attr, &two.attr, (struct attr *)0 };
static int *const third[2] = { &one.tail[2], two.tail };
struct wait { unsigned lock; struct link list; };
struct done { unsigned count; struct wait wait; };
static struct done ready = { .count = 0, .wait = { .lock = 1, .list = { &ready.wait.list, &ready.wait.list } } };

int sum_modes(void) {
  int n = 0;
  for (struct attr **a = attrs; *a; a++) n = n * 1000 + (*a)->mode + (*a)->name[0];
  return n + *third[0] * 10 + *third[1];
}
int empty(void) { return ready.wait.list.next == &ready.wait.list && ready.wait.list.prev == ready.wait.list.next; }

struct limit { struct wait lock; int left; const char *who; struct link *in; };
int limited(void) {
  static struct link chain;
  static struct limit rs = { .lock = (struct wait) { .lock = 7, .list = { } }, .left = 3, .who = "rs", .in = &chain };
  if (rs.left == 0) return -1;
  return rs.left-- * 100 + rs.lock.lock + (rs.in == &chain) + rs.who[1];
}

/* a label made of a number and a type's size, no more than 24 of it */
#define TAG(k, t) ((k) * 100 + (sizeof(t) > 24 ? 24 : sizeof(t)))
int which(unsigned cmd) {
  switch (cmd) {
  case TAG(3, struct link): return 1;
  case TAG(3, struct done): return 2;
  case TAG(5, struct link): return 3;
  case __builtin_popcount(0xf0f0) + 40: return 4; /* the checker's value alone: c2r folds the conditional above itself, no builtin (case-value) */
  default: return 0;
  }
}

#define KIND(x) _Generic((x), int: 1, unsigned: 2, char *: 3, default: 4)
int kinds(int i, unsigned u, char *p, long l) {
  int r = KIND(i) * 1000 + KIND(u) * 100 + KIND(p) * 10 + KIND(l) + _Generic(l, long: i++, default: u++);
  return r + i;
}

int in_register(int v, long w) {
  register int a asm("rax") = v;
  register long d asm("rdx") = w;
  asm("addl %%edx, %%eax; negq %%rdx" : "+r" (a), "+r" (d) : : "cc");
  return a * 10 + (int)d + which(1);
}

enum slot { SLOT_A = 3, SLOT_B };
static struct wait slots[1 << 3] = {
  [0 ... (1UL << (5 - 3)) - 2] = { .lock = 5 }, [SLOT_A] = { .lock = 6 }, [SLOT_B + 1 ... (1 << 3) - 1] = { .lock = 9 },
};
int slot_sum(void) { int n = 0; for (int i = 0; i < 8; i++) n = n * 10 + slots[i].lock; return n; }

/* the two ends of a pool as numbers: the upper one written, and named by another unit; the lower and an element's place its own and only read.
   What is taken is taken from above */
char pool[64];
unsigned long pool_top = (unsigned long)&pool[64];
static const unsigned long pool_low = (unsigned long)pool;
static const long second = (long)&one.tail[1];
void *taken(unsigned long n) { if (pool_top - pool_low < n) return 0; pool_top -= n; return (void *)pool_top; }
int second_of(void) { return *(int *)second; }

/* a waiter's order, its dishes behind a pointer to the list: another unit adds them up from a copy, twice, and the list stays where it was */
struct order { int dishes; __builtin_va_list *list; };
long add_up(int dishes, __builtin_va_list);
static long bill(struct order *o, int guests) {
  __builtin_va_list own;
  long sum;
  __builtin_va_copy(own, *o->list);
  sum = add_up(o->dishes, own) * guests;
  __builtin_va_end(own);
  return sum;
}
long ordered(int dishes, ...) {
  __builtin_va_list list;
  struct order o = { dishes, &list };
  long sum;
  __builtin_va_start(list, dishes);
  sum = bill(&o, 1);
  o.dishes--;
  sum = sum * 1000 + bill(&o, 2);
  __builtin_va_end(list);
  return sum;
}
void *return_of(void *at) { return __builtin_extract_return_addr(at) + 1; }
