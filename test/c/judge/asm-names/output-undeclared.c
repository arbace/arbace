int main (void)
{
  __asm__ ("mov $1, %0" : "=r" (nout));
  return 0;
}
