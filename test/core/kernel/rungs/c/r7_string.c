/* rungs-by-hand, shape 7: a string to its 0. The fixture's own code (Arbace's), written to the shape of musl 1.2.6's
   src/stdlib/atoi.c:4 (cited, not copied): blanks skipped, a sign, digits, each read through a pointer moved forward until
   a byte the 0 stops; called on argv[1] as the Benchmarks Game's fannkuchredux.c:82 and CompCert's fft.c:154 call atoi.
   The digits are summed unsigned, so an overflow wraps without undefined behaviour. Run with the argument "  -12". */
#include <stdio.h>

static int blank(char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }

static int parse_int(const char *s)
{
  unsigned v = 0;
  int neg = 0;
  while (blank(*s))
    s++;
  if (*s == '-' || *s == '+')
    neg = *s++ == '-';
  while (*s >= '0' && *s <= '9')
    v = v * 10 + (unsigned) (*s++ - '0');
  return (int) (neg ? 0u - v : v);
}

int main(int argc, char *argv[])
{
  int n = argc > 1 ? parse_int(argv[1]) : 7;
  static const char *const in[] = { "42", "  -17x", "\v\t+8", "+-3", "", "2147483647", "-2147483648", "2147483648",
                                    "99999999999", "0012", " 1 2" };
  printf("argv %d\n", n);
  for (int i = 0; i < (int) (sizeof in / sizeof in[0]); i++)
    printf("[%d] %d\n", i, parse_int(in[i]));
  char buf[8] = "123";
  buf[3] = '4';
  printf("buf %d\n", parse_int(buf));
  return 0;
}
