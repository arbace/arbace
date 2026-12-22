int main (void)
{
  int r = 0;
  __asm__ __volatile__ ("nop" : [o] "+r" (r) : [v] "r" (nin) : "memory");
  return r;
}
