/* rungs-by-hand, shape 2: a two-pointer loop to an end pointer. The fixture's own code (Arbace's), written to the shape of
   gcc 9.1.0's gcc.c-torture/execute/961125-1.c:2 begfield (cited, not copied): a pointer walked toward an end pointer of
   the same array, never past it, and returned; its caller (:26) compares the result with s + 2. */
#include <stdio.h>
#include <stdlib.h>

/* the start of the field after `fields` separators, then `skip` bytes more when they fit */
static char *field_start(char *p, char *end, char sep, int fields, int skip)
{
  while (fields > 0 && p < end) {
    char *q = p;
    while (q < end && *q != sep)
      q++;
    p = q < end ? q + 1 : q;
    fields--;
  }
  if (end - p >= skip)
    p += skip;
  return p;
}

int main(void)
{
  char *s = ":ab";
  if (field_start(s, s + 3, ':', 1, 1) != s + 2)
    abort();
  printf("first: %d\n", (int) (field_start(s, s + 3, ':', 1, 1) - s));

  char line[] = "alpha:beta:gamma:delta";
  char *end = line + sizeof line - 1;
  for (int f = 0; f <= 5; f++)
    for (int k = 0; k <= 3; k += 3)
      printf("fields %d skip %d -> %d\n", f, k, (int) (field_start(line, end, ':', f, k) - line));
  /* a window that ends before the line does: end inside the array */
  printf("window -> %d\n", (int) (field_start(line + 6, line + 12, ':', 2, 9) - line));
  return 0;
}
