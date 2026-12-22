int g;
static int h (int x) { return x; }
int main (int argc, char **argv)
{
  int r = argc;
  __asm__ __volatile__ ("nop" : "+r" (r) : "r" (g), "r" (h (1)), "m" (argv[0][0]) : "memory");
  __asm__ goto ("" : : "r" (r) : : out);
  return r;
out:
  return 0;
}
