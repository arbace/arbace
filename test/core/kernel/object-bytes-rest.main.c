/* object-bytes-rest.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long size;
union value { unsigned char b; unsigned long all[4]; char text[32]; char little[8]; };
struct chest; extern int late;
static size turns[] = { 8, 32, 33, 80 }; static int turn;
size next(void) { return turns[turn++ % 4]; }
void *fetch(size n) { return calloc(1, n); }
void use(void *p) { (void)p; }
void give(void *p) { free(p); }
void note(int k, long a, long b) { printf("%d: %ld %ld\n", k, a, b); }
void too_long(size room, size n) { printf("too long: %lu of %lu\n", n, room); }
void put(void *to, const void *from, size n) { memcpy(to, from, n); printf("put %lu\n", n); }
int set(int, const char *, int (*)(union value));
void one(void), inside(void), block(void), row(void), far(union value *);
struct chest *packed(const char *, const char *, size); size lock_alone(const char *, size);
static int seen(union value v) { return v.b; }
int main(void) {
  static char text[200] = "some text of our own, longer than any union here"; static union value v[4]; struct chest *c;
  for (int i = 0; i < 4; i++) printf("%d\n", set(2, text, seen));
  printf("%d\n", set(1, text, seen)); one(); inside(); block(); row(); far(v);
  for (size n = 40; n < 60; n += 3) { c = packed(text, n & 1 ? "a joiner" : 0, n); printf("%d, late %d\n", c != 0, late); free(c); }
  for (size n = 55; n < 58; n++) printf("%lu left out\n", lock_alone(text, n));
  return 0;
}
