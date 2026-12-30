#include <stdio.h>
typedef unsigned long word;
struct shelf { word near, far; } __attribute__((aligned(16)));
word flecked(word, word, unsigned, word), stamped(word, word, unsigned, word), swapped(struct shelf *, word, unsigned, word), shelved(struct shelf *, word, word), racked(word, word), gritted(word, word), turned(word, word), scraped(word, word, unsigned, word);
static word vat = 5;
word dip(word pot, word glaze) { vat = vat * 31 + pot * 7 + glaze; return vat ^ (pot >> 3); }
int main(void) {
  for (word a = 0; a < 5; a++) for (word b = 1; b < 900; b = b * 6 + 1) {
    struct shelf one = {3, 4}, two = {3, 5};
    printf("%lu %lu: %lx %lx", a, b, flecked(a * 1001, b, a + 2, b * a), stamped(a * 77, b, b & 7, a + 9));
    printf(" %lx %lx", swapped(&one, a * 513, b, a ^ b), swapped(&two, a * 513, b, a ^ b));
    printf(" %lx %lx %lx %lx %lx %lx %lx %lx %lx\n", turned(a, b), scraped(a * 9, b, b & 31, a), racked(a, b), gritted(a, b), shelved(&one, a, b), one.near, one.far, two.near, two.far);
  }
  return 0;
}
