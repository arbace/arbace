/* kernel-survey-1-1226: floating objects that stand in memory alone under -mno-sse and -mno-80387: a constant for a value, an address, a
   size, an asm's memory operand (the template is empty: ci runs none). Each one's bytes. Arbace's own, EPL-1.0. */
extern int printf (const char *, ...);
static double big = 1234567.0, small = -0.375, third = 1.0 / 3, none;
static float narrow = 0.1f;
static const double fixed = 2.5e10;
int main (void)
{
  static double own = 0.1;
  __asm__ ("" : "+m" (own), "=m" (none) : "m" (big), "m" (narrow));
  printf ("%lx %lx %lx %x %lx ", *(unsigned long *) &big, *(unsigned long *) &small, *(unsigned long *) &third, *(unsigned *) &narrow, *(const unsigned long *) &fixed);
  printf ("%lx %d %d\n", *(unsigned long *) &own, (int) sizeof big, (int) sizeof (narrow));
  return 0;
}
