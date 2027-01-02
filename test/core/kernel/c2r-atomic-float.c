/* c2r-run: equal
   An _Atomic floating object is given a bare number, and _Atomic integers are changed by floating numbers: the store's bits are the
   object's type's (a number without a type has no to_bits in Rust), the new value is reckoned in the wider type and cut. Our own writing. */
#include <stdio.h>
static _Atomic float heat = 0.1f;
static _Atomic double load = -0.0;
static _Atomic unsigned char dial = 10;
static _Atomic short drift = -100;
static _Atomic unsigned long sum = 0xfffffffffffffc01;
static _Atomic _Bool lit;
static double part(void) { return 0.7; }

int main(int argc, char **argv) {
  (void)argv;
  printf("%a %a\n", heat, load);
  heat = 0.3; load = 0.1;
  printf("%a %a\n", heat, load);
  heat = -2.5f; load = argc > 5 ? 1.5 : -0.0;
  printf("%a %a\n", heat, load);
  heat += 0.2; load -= 0.1f; heat++;
  printf("%a %a\n", heat, load);
  printf("%a\n", (double)(heat = 16777217));
  dial += part(); printf("%d ", dial);
  printf("%d ", dial *= 1.5); dial = 255.9; printf("%d ", dial);
  drift += 0.9; printf("%d ", drift); printf("%d\n", drift /= -0.5);
  sum -= 4096.0; printf("%lu ", sum); sum *= 0.5f; printf("%lu\n", sum);
  lit = part(); printf("%d ", lit); lit = 0.0; lit += 0.25; printf("%d\n", lit);
  return 0;
}
