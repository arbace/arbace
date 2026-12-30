/* object-decls.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
struct nolock {};
struct part { int a; struct nolock lock; unsigned on : 1; unsigned level : 3; int b; };
struct row { const char *name; int n; };
extern const struct row rows[];
extern const char digits[];
extern int *const hidden_at;
int rows_sum(int);
int even(int);
int digit(int);
int hidden_next(void);
int part_sum(struct part *);
int count_digits(const char *);

struct handle;
struct latch;
struct ops { int (*open)(struct handle *); int (*id)(int); int (*shut)(struct latch *, int); };
int call_id(const struct ops *, int);
struct buf { char on; char data[7] __attribute__((__aligned__(8))); };
int buf_at(struct buf *, int);
struct head { int v; void *first; };
extern struct head list;
int put(char *, const char *, ...);
struct say { const char *fmt; va_list args; };
int say_to(char *, struct say *);
struct tables { int (*cols)[]; };
int col(struct tables *, int);
extern unsigned long mask;
static int said(char *to, const char *fmt, ...) {
  struct say s = { fmt };
  int n;
  va_start(s.args, fmt);
  n = say_to(to, &s);
  va_end(s.args);
  return n;
}
struct line { const char *name; const void *at; };
extern const struct line *__start_listing[], *__stop_listing[];
/* the listing's line of this address, wherever it stands */
static const char *listed(const void *at) {
  for (const struct line **l = __start_listing; l < __stop_listing; l++)
    if ((*l)->at == at) return (*l)->name;
  return "not listed";
}
static int twice(int v) { return 2 * v; }

int main(void) {
  struct ops o = { 0, twice };
  struct part p = { 3, {}, 0, 0, 4 };
  printf("%d %s %s\n", rows_sum(3), rows[2].name, digits);
  printf("%d %d %c %c %d\n", even(4), even(7), digit(0), digit(9), digit(10));
  *hidden_at += 100;
  printf("%d\n", hidden_next());
  printf("%d %u %u\n", part_sum(&p), p.on, p.level);
  printf("%d\n", count_digits("a1b22c/:9"));
  printf("%d\n", call_id(&o, 21));
  struct buf b = { 1, { 2, 3, 4 } };
  char s[32];
  printf("%d %d\n", buf_at(&b, 2), list.v);
  printf("%d %s\n", put(s, "%s-%d-%.1f", "ab", 7, 2.5), s);
  int cols[] = { 5, 6, 7 };
  struct tables t = { &cols };
  printf("%d %s %d\n", said(s, "%d/%s", 12, "x"), s, col(&t, 2));
  printf("%lu\n", mask);
  printf("%d lines: %s; %s; %s; %s\n", (int)(__stop_listing - __start_listing), listed(rows), listed((void *)even), listed((void *)put), listed((void *)col));
  return 0;
}
