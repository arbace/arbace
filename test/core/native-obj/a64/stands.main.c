/* Our own writing: stands.c's other side. */
#include <stdio.h>
struct parcel { unsigned long weight; unsigned street; unsigned short door; unsigned char floor, bell; unsigned long stamps[3]; };
struct note { unsigned long text; }; struct van { struct parcel load[2]; struct note slip; };
void move(struct parcel *, const struct parcel *), park(volatile struct note *, struct note); struct note fold(struct note, unsigned long);
unsigned long count(const struct van *); unsigned deliver(struct van *, int, unsigned short); int reach(unsigned long, long, unsigned *);
int main(void) {
  static struct van v = { { { 5, 6, 7, 8, 9, { 1, 2, 3 } }, { 0 } }, { 77 } }; struct note n; unsigned r;
  move(&v.load[1], &v.load[0]); v.load[1].weight = 50; printf("%lu %u ", count(&v), deliver(&v, 1, 12)); printf("%lu ", count(&v));
  park(&n, fold(v.slip, 1)); printf("%lu ", n.text); int o = reach(4000000000ul, 5, &r); printf("%d %u ", o, r); o = reach(4294967290ul, 9, &r); printf("%d %u\n", o, r); return 0;
}
