/* rungs-by-hand, shape 8: a buffer that is written and returned. The fixture's own code (Arbace's), written to the shape of
   gcc 9.1.0's gcc.c-torture/execute/pr44852.c:2 sf (cited, not copied): the bytes from a start pointer up to an end pointer
   read and written backwards, a pointer into them returned and compared by the caller; and stamp, the shape of musl's
   strcpy (src/string/strcpy.c:3, cited): the destination written and returned, with a caller that keeps both. */
#include <stdio.h>
#include <string.h>

/* a decimal string from start up to end incremented by one; the pointer to the last digit changed */
static char *carry(char *end, char *start)
{
  char *p = end;
  while (p > start) {
    --p;
    if (*p != '9') {
      ++*p;
      return p;
    }
    *p = '0';
  }
  return start;
}

static char *stamp(char *dest, const char *tag, int n)
{
  int k = 0;
  while (*tag)
    dest[k++] = *tag++;
  dest[k++] = '-';
  dest[k++] = '0' + n % 10;
  dest[k] = 0;
  return dest;
}

int main(void)
{
  char s[] = "1299";
  for (int e = 4; e >= 1; e--) {
    char *r = carry(s + e, s);
    printf("end %d -> %d %s\n", e, (int) (r - s), s);
  }
  char t[] = "999";
  char *r = carry(t + 3, t);
  printf("all nines -> %d %s %d\n", (int) (r - t), t, r == t);

  char b[16];
  char *p = stamp(b, "run", 47);
  printf("%s %d\n", p, p == b);
  puts(stamp(b + 4, "x", 3) - 4);
  return 0;
}
