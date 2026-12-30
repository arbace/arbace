#include <stdio.h>
/* the harness of object-const-section.c: every object read from outside, in read-only memory or not. Arbace's own, EPL-1.0. */
struct ops { int (*get)(int); const char *name; int flags; const struct ops *next; };
struct pair { long a, b; };
struct holder { const struct pair *p; const struct ops *o; };
extern const struct ops ops_twice, ops_thrice, ops_section;
extern const char *const names[3];
extern const int numbers[4], wide, in_section;
extern const struct pair zeros;
extern int *const to_cell, *const wide_pointer;
extern const unsigned long as_word;
extern int (*const caller)(int);
extern const volatile int watched;
extern int after_init, plain;
extern const char *moving;
extern struct holder held;
const struct ops *first(void), *entry(int), *block(int);
const char *const *own(void);
const long *member(void);
int walk(void);
int main(void) {
  for (const struct ops *o = first(); o; o = o->next) printf("%s %d %d\n", o->name, o->get(5), o->flags);
  printf("%s %s %s %s\n", entry(0)->name, entry(1)->name, own()[0], own()[1]);
  printf("%s %s %d %d %ld %ld\n", names[0], names[1], names[2] == 0, numbers[2], *member(), zeros.a);
  *to_cell += 1; printf("%d %d %d\n", *wide_pointer, *(int *)as_word, caller(4));
  printf("%d %d %d %s %d %d %s\n", wide, watched, in_section, ops_section.name, after_init, plain, moving);
  printf("%s %s\n", block(0)->name, block(1)->name);
  printf("%ld %ld %s %d\n", held.p->a, held.p->b, held.o->name, held.o->get(3));
  held.p = &zeros; plain = 11; moving = "x"; printf("%ld %d\n", held.p->a, walk());
  return ((unsigned long)&wide & 63) + ((unsigned long)&wide_pointer & 31);
}
