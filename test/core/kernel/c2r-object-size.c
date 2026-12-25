/* c-words-roads-1224: __builtin_object_size of an operand whose object gcc -O0 knows, which ci's builder folds since c-words-1224
   (arbace.c.build's object-size and os-pointer: an object's address `&x`, `&x.m`, `&a[2]`, an array that decays, a string literal,
   a pointer conversion of one, one plus a constant; test/c/run/object-size.c, gcc 15.2's answers at -O0). c2r answered
   the unknown, (size_t)-1 or 0, for each without a word, where ci's run and gcc's give the object's bytes: not yet by name now,
   c2r's fold to follow ci's builder's once it settles. A pointer loaded from a variable stays the unknown on every road
   (c2r-constant-p.c). A constexpr object is a constant to ci (int-value), so a known pointer moved by one is folded (kc1, kc2,
   kc3: gcc 14, 5 and 13), and c2r printed the unknown there since b17bc6f64e (abf570): not yet again (C2R_FAULT objsize-const:
   a constexpr's load varying, these pins fail). C2R_FAULT objsize: the unknown printed, these pins fail. Arbace's own, EPL-1.0.
   c2r-expect: main not-yet builtin: __builtin_object_size of an operand whose object ci may know
   c2r-expect: whole not-yet builtin: __builtin_dynamic_object_size of an operand whose object ci may know
   c2r-expect: kc1 not-yet builtin: __builtin_object_size of an operand whose object ci may know
   c2r-expect: kc2 not-yet builtin: __builtin_object_size of an operand whose object ci may know
   c2r-expect: kc3 not-yet builtin: __builtin_object_size of an operand whose object ci may know
   c2r-refused: not-yet */
#include <stdio.h>
struct u { int i; char c[6]; int j; };
int arr[10];
static unsigned long whole (void) { static struct u z; return __builtin_dynamic_object_size (&z, 0); }
static char ga[16], m[3][5];
static unsigned long kc1 (void) { constexpr int kx = 2; return __builtin_object_size (ga + kx, 0); }
static unsigned long kc2 (void) { constexpr int kx = 2; return __builtin_object_size (*(m + kx), 0); }
static unsigned long kc3 (void) { constexpr int kx = 2; return __builtin_object_size (ga + (kx + 1), 2); }
int main (void)
{
  struct u z;
  int bad = 0;
  if (__builtin_object_size (&arr[3], 0) != 28) bad |= 1;
  if (__builtin_object_size (&z.c[2], 1) != 4) bad |= 2;
  if (whole () != sizeof (struct u)) bad |= 4;
  if (__builtin_object_size ("abc", 0) != 4 || __builtin_object_size ((char *) arr + 8, 0) != 32) bad |= 8;
  if (kc1 () != 14 || kc2 () != 5 || kc3 () != 13) bad |= 16;
  if (bad) printf ("c2r-object-size: %d\n", bad);
  return bad;
}
