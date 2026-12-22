/* The hosted harness of c2r-tu-listhead.c (queue 828): the counter the TU declares extern, the TU's list, its ops table and an
   object only this unit names, each by its declaration, linked by symbol. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct list_head { struct list_head *next, *prev; };
struct ops { int (*open)(int); int (*close)(int); const char *name; };

int h_calls = 0;
extern struct list_head tu_list;
extern const struct ops *tu_ops;
extern long tu_seen;
void tu_add(struct list_head *n);
int tu_empty(void);

int main(void) {
  struct list_head a, b;
  printf("empty %d, self %d\n", tu_empty(), tu_list.next == &tu_list && tu_list.prev == &tu_list);
  tu_add(&a);
  tu_add(&b);
  printf("empty %d, first b %d, then a %d, back %d\n", tu_empty(), tu_list.next == &b, b.next == &a, a.next == &tu_list);
  int o = tu_ops->open(3);
  int c = tu_ops->close(5);
  printf("%s %d %d calls %d\n", tu_ops->name, o, c, h_calls);
  tu_seen += 1;
  printf("seen %ld\n", tu_seen);
  return 0;
}
