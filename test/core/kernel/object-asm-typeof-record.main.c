/* object-asm-typeof-record.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef struct { unsigned long number; } ticket;
typedef union { unsigned int all; int sign; } stub;
struct seat { unsigned long row; };
struct coat { long shelf; struct { unsigned int hook; } on; };
union label { unsigned int ink; int wash; };
ticket earlier(ticket *, ticket);
unsigned long turned(volatile ticket *, unsigned long), twice(const ticket *), move(struct seat *, unsigned long), next(struct seat *, long);
unsigned int hang(struct coat *);
int wash(union label *), tear(stub *);
int main(void) {
  ticket t = { 0x1122334455667788 }, before = earlier(&t, (ticket){ 0x99aabbccddeeff00 });
  struct seat row[3] = { { 10 }, { 20 }, { 30 } };
  struct coat c = { 1, { 0x0f0f0f0f } };
  union label l = { 77 };
  stub s = { 0x01020304 };
  printf("earlier %lx %lx\n", before.number, t.number);
  printf("turned %lx", turned(&t, 0x8800000000000001)); printf(" %lx\n", t.number);
  t.number = 21; printf("twice %lu %lu\n", twice(&t), t.number);
  printf("move %lu %lu\n", move(row, 7), row[0].row);
  printf("next %lu %lu\n", next(row, 1), next(row, 2));
  printf("hang %x %x\n", hang(&c), c.on.hook);
  printf("wash %d %d\n", wash(&l), l.wash);
  printf("tear %x %x\n", tear(&s), s.all);
  return 0;
}
