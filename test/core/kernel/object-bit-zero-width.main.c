#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
struct word { unsigned low : 12, high : 20; unsigned : 0; unsigned other : 32; };
struct byte { unsigned char a : 8; unsigned char : 0; unsigned char b : 3, c : 5; };
struct one { unsigned x : 16; unsigned y : 16; };
volatile int stop; static volatile unsigned bumps;
extern struct word shared;
void set_low(struct word *); void bump(void); unsigned other(void); unsigned bytes(struct byte *, int); unsigned halves(struct one *, int);
struct word made(int); unsigned long sizes(void);
static void on(int s) { bump(); if (++bumps == 3000) stop = 1; }
int main(void) {
  struct itimerval t = { { 0, 200 }, { 0, 200 } }, off = { { 0, 0 }, { 0, 0 } }; struct byte b = { 0 }; struct one o = { 0 }; struct word w;
  signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0); set_low(&shared); setitimer(ITIMER_REAL, &off, 0);
  printf("lost %u\n", 3000 - other());
  printf("%u", bytes(&b, 0x155)); printf(" %u", halves(&o, 0xffff)); w = made(4095); printf(" %u %u %u %lu\n", w.low, w.high, w.other, sizes());
  return 0;
}
