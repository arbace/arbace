/* The harness of object-sites-members.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned char poured(int k) { return (unsigned char) (k * 37 + 5); }
int plain(int), some(int), tallest(int), deep(int), beside(int), wiped(int);
int main(void) {
  for (int k = 0; k < 6; k++) printf("%d %d %d %d %d %d\n", plain(k), some(k), tallest(k), deep(k), beside(k), wiped(k));
  return 0;
}
