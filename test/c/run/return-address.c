/* ci-run verdict: exit 0. __builtin_return_address (0) is the address the function returns to, never 0 (c-words-1224, adfca's
   builtin-frame.c: gcc 15.2's answer 1; ci's was 0): ci keeps no return address and gives a place in the text no function begins
   at, not 0. Checks itself. */
int printf (const char *, ...);
static void *where (void) { return __builtin_return_address (0); }
int main (void)
{
  int bad = 0;
  if (__builtin_frame_address (0) == 0) bad |= 1;
  if (__builtin_return_address (0) == 0) bad |= 2;
  if (where () == 0) bad |= 4;
  if (bad) printf ("return-address: %d\n", bad);
  return bad;
}
