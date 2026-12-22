/* after-tag 270: an attribute after __auto_type's name */
static int n; static void h (int *p) { n += *p; }
static __auto_type g __attribute__ ((aligned (64))) = 3;
int main (void)
{
  { __auto_type y __attribute__ ((cleanup (h))) = 7; __auto_type z __attribute__ ((unused)) = y + 1; }
  for (__auto_type i __attribute__ ((unused)) = 0; i < 2; i++) n += g;
  return n != 13 || (unsigned long) &g % 64;
}
