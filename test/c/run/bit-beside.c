/* ci-run verdict: exit 0. A store to a bit-field leaves the member beside it alone, as C11's memory locations ask (6.2.6.1, 3.17): a thread stores
   the field, another the char or short in the same declared unit, and reads back what it stored. ci's program read and wrote the whole unit, and
   an executable of ours, whose threads run at once, lost the other's store without a word (small-c-1231). Beside it, on one thread: fields that no
   one access holds, signed, packed at an object's end, an assignment's value, a union's. */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
static struct desk { int leaf : 8; volatile signed char lamp; volatile short drawer; } desk;
static struct bench { unsigned a : 24; volatile unsigned char vice; } bench;
static volatile int stop;
static void *leaves(void *p) { for (int i = 0; !stop; i++) { desk.leaf = i; bench.a = i; } return p; }
#pragma pack(1)
struct tag { unsigned char no; unsigned mass : 9; };
struct slip { unsigned long long at : 40; signed char edge; };
#pragma pack()
struct trio { int x : 24; signed char y; };
union either { int low : 5; unsigned char all[4]; };
static int bad;
static void want(const char *what, long got, long is) { printf("%s %ld\n", what, got); if (got != is) { bad++; printf("  not %ld\n", is); } }
int main(void) {
  pthread_t t;
  long lost = 0;
  if (pthread_create(&t, 0, leaves, 0)) return 2;
  for (int i = 0; i < 200000; i++) {
    desk.lamp = (signed char)i; if (desk.lamp != (signed char)i) lost++;
    desk.drawer = (short)i; if (desk.drawer != (short)i) lost++;
    bench.vice = (unsigned char)i; if (bench.vice != (unsigned char)i) lost++;
  }
  stop = 1;
  pthread_join(t, 0);
  want("lost", lost != 0, 0);
  unsigned char room[8];
  memset(room, 0x5a, sizeof room);
  struct tag *last = (struct tag *)(room + 5);
  want("mass", last->mass = 0x3ff, 0x1ff);
  want("no", last->no, 0x5a); want("rest", last->mass, 0x1ff);
  struct slip s = { 0, -3 };
  s.at = 0xfedcba9876ull; want("at", (long)s.at, 0xfedcba9876l); want("edge", s.edge, -3);
  s.at += 0x10000000abull; want("at", (long)s.at, 0x0edcba9921l); want("edge", s.edge, -3);
  struct trio q = { -5, 9 };
  want("x", q.x, -5); want("x--", q.x--, -5); want("x", q.x, -6); want("x =", q.x = 0x7fffff, 0x7fffff); want("x = -", q.x = 0x800000, -0x800000); want("y", q.y, 9);
  union either e; memset(&e, 0xff, sizeof e);
  e.low = 3; want("low", e.low, 3); want("all", e.all[0], 0xe3); want("all", e.all[1], 0xff);
  printf("%d wrong\n", bad);
  return bad != 0;
}
