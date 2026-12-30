/* The harness of object-sites-gauge.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct dial { int marks; volatile unsigned char at; };
unsigned slower(unsigned marks) { printf("slower %u\n", marks); return marks + 1; }
unsigned member(const struct dial *), product(const struct dial *), stated(const struct dial *), through(int *), local(unsigned), constant(void), second(const struct dial *);
int main(void) {
  struct dial a = { 0, 9 }, b = { 0, 0 };
  int m = 5;
  printf("%u %u %u %u\n", member(&a), product(&a), stated(&a), second(&a));
  printf("%u %u %u %u\n", member(&b), product(&b), stated(&b), second(&b));
  printf("%u %u %u\n", through(&m), local(2), constant());
  return 0;
}
