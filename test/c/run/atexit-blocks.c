/* ci-run verdict: exit 0. llvm-left-1223: more handlers than musl's atexit keeps in one block (COUNT 32): the 33rd takes a new
   block by __libc_calloc, which ci's musl did not have (libc_calloc.c includes calloc.c, whose definitions the index did not read).
   100 handlers, in main, run last registered first, one registered by a handler run next; the first registered checks them. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static int n, bad;
static void late (void) { if (n != 31) bad = 1; n += 999; }
static void a (void) { if (n % 3 != 1) bad = 1; n++; }
static void b (void) { if (n % 3 != 0) bad = 1; n++; if (n == 31) atexit (late); }
static void c (void) { if (n % 3 != 2) bad = 1; n++; }
static void last (void) { printf ("%d %d\n", n, bad); fflush (stdout); _exit (n != 1098 || bad); }
int main (void)
{
  if (atexit (last)) return 2;
  for (int i = 0; i < 33; i++)
    if (atexit (c) || atexit (a) || atexit (b)) return 3;
  return 4;
}
