static int seq;
static int g (int k) { seq = seq * 10 + k; return k; }
int main (void)
{
  int n = 0;
  __asm__ ("" :: "r" (g (1)), "r" (g (2)));
  __asm__ __volatile__ ("" :: "r" (g (3)) : "memory");
  __asm__ ("" :: "r" (n++), "m" (n));
  __asm__ ("" :: "r" (n));
  return seq + 100 * n;
}
