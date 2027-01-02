/* GNU C's nested functions declared before they are defined, `auto int f (int);`, in the ways gcc 15.2 refuses them; the first three are right. Arbace's own. */
/* { dg-do compile } */
/* { dg-options "-std=gnu17" } */

int right (int n)
{
  auto int later (int);
  int early = later (1);
  int later (int k) { return k + n; }
  return early + later (2);
}

int both (int n)
{
  auto int odd (int), even ();
  int r = even (n);
  int even (int k) { return k ? odd (k - 1) : n; }
  int odd (int k) { return k ? even (k - 1) : -n; }
  return r;
}

int again (int n)
{
  auto int twice (int), twice (int);
  { auto int twice (int); n = twice (n); int twice (int k) { return k * 2 + n; } }
  int twice (int k) { return k + k; }
  return twice (n);
}

int nowhere (int n)
{
  auto int lost (int); /* { dg-error "nested function 'lost' declared but never defined" } */
  return lost (n);
}

int elsewhere (int n)
{
  auto int inner (int); /* { dg-error "nested function 'inner' declared but never defined" } */
  { int inner (int k) { return k + n; } n = inner (n); }
  return n;
}

int at_file (int k) { return k; }
int outside (int n)
{
  auto int at_file (int); /* { dg-error "nested function 'at_file' declared but never defined" } */
  return at_file (n);
}

int otherwise (int n)
{
  auto int wide (int); /* { dg-error "nested function 'wide' declared but never defined" } */
  int wide (long k) { return k + n; } /* { dg-error "conflicting types for 'wide'" } */
  return wide (n);
}
