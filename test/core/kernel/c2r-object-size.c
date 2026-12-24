/* c-words-roads-1224: __builtin_object_size of an object's address (an ADDR_EXPR: `&x`, `&x.m`, `&a[2]`, an array that decays),
   which ci's builder folds since c-words-1224 as gcc -O0 does (arbace.c.build's object-size; test/c/run/object-size.c, gcc 15.2's
   answers at -O0). c2r answered the unknown, (size_t)-1 or 0, for each without a word, where ci's run and gcc's give the object's
   bytes: refused by name now, c2r's fold to follow ci's builder's once it settles. A pointer's object stays the unknown, every
   road's (c2r-constant-p.c). Not yet (C2R_FAULT objsize: the unknown printed, these pins fail). Arbace's own, EPL-1.0.
   c2r-expect: main not-yet builtin: __builtin_object_size of an object's address, which ci folds as gcc -O0 does
   c2r-expect: whole not-yet builtin: __builtin_dynamic_object_size of an object's address, which ci folds as gcc -O0 does
   c2r-refused: not-yet */
#include <stdio.h>
struct u { int i; char c[6]; int j; };
int arr[10];
static unsigned long whole (void) { static struct u z; return __builtin_dynamic_object_size (&z, 0); }
int main (void)
{
  struct u z;
  int bad = 0;
  if (__builtin_object_size (&arr[3], 0) != 28) bad |= 1;
  if (__builtin_object_size (&z.c[2], 1) != 4) bad |= 2;
  if (whole () != sizeof (struct u)) bad |= 4;
  if (bad) printf ("c2r-object-size: %d\n", bad);
  return bad;
}
