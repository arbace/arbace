#include <stdio.h>
struct __attribute__((packed)) P { char c; volatile int i; volatile long l; volatile short s; };
int get_int(struct P *); void put_int(struct P *, int); long get_long(struct P *); void put_long(struct P *, long);
short get_short(struct P *); int get_bytes(volatile unsigned char *);
int main(void) {
  struct P p = { 1, 0x01020304, 0x1112131415161718, -2 };
  printf("%x %lx %d %x\n", get_int(&p), get_long(&p), get_short(&p), get_bytes((unsigned char *)&p));
  put_int(&p, -3); put_long(&p, -4); printf("%d %ld %d %d\n", get_int(&p), get_long(&p), get_short(&p), p.c);
  return 0;
}
