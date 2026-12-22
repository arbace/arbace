int main (void)
{
  _Pragma ("pack (1)")
  struct P { char c; int i; };
  _Pragma ("pack ()")
  struct Q { char c; int i; };
  return (sizeof (struct P) != 5) + 2 * (sizeof (struct Q) != 8);
}
