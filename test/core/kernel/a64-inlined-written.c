/* As a64-inlined.c, of a parameter that is written in the arm its own question chooses (doc/core/SPEC.md §15.56): the answer is the call's, not that of what the parameter holds then, and the arm is printed whole, a plain write as a loop that uses the parameter up. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-inlined-written.o */
/* c2r-text: twice(20, true) */
/* c2r-text: twice(x, false) */
/* c2r-text: bits(247, k, true) */
/* c2r-text: bits(n, 1, false) */
/* c2r-mutant: ck-param */
extern int far_off (int n);
static inline int twice (int n)
{
  if (__builtin_constant_p (n))
    {
      n = n * 2 + 1;
      return n;
    }
  return far_off (n);
}
static inline unsigned long bits (unsigned long n, int k)
{
  if (__builtin_constant_p (n))
    {
      int r = 0;
      while (n) { r += n & 1; n >>= 1; }
      return r * 10 + k;
    }
  return far_off ((int) n);
}
int one (void) { return twice (20); }
int two (int x) { return twice (x); }
unsigned long three (int k) { return bits (0xf7UL, k); }
unsigned long four (unsigned long n) { return bits (n, 1); }
