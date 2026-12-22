int f (int n)
{
  {
    int a[n];
  l:
    a[0] = 1;
  }
  __asm__ goto ("jmp %l0" : : : : l);
  return 0;
}
