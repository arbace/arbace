/* Our own writing (c-random-1230). An empty asm statement's output whose index is a cast by a typedef's name before a parenthesis: no call. */
typedef unsigned int berth;
extern int deck[5];
int load(int n) {
  int k = n;
  asm("" : "+r"(deck[(berth) (n + 2) % 5]));
  asm volatile("" : "=m"(deck[(berth) (n)]) : : "memory");
  asm("" : "=r"(k) : "0"(deck[(berth) (n + 1)]));
  return k * 2 + deck[(berth) (n)];
}
