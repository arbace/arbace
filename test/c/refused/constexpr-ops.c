/* { dg-do compile } */
/* { dg-options "-std=c23 -w" } */
/* c-words-roads-2-1224: a constexpr object's initializer whose arithmetic gcc 15.2 refuses though ci's fold took it (main's
   runs, gcc 15.2 -std=c23): a signed overflow, which wrapped ("'constexpr' integer initializer is not an integer constant
   expression"); a division by 0, which faulted at run time, and a negative shift count ("initializer element is not
   constant"). The lines gcc takes, with a warning at most, stay taken: a left shift of a negative value, shifts past the width,
   unsigned wrapping. Their mutant: CI_WORDS_MUTANT=cxops. */
int main (void)
{
  constexpr int b = 2147483647 + 1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int c = 1 / 0; /* { dg-error "initializer element is not constant" } */
  constexpr int f = 1 << -1; /* { dg-error "initializer element is not constant" } */
  constexpr int q = (-2147483647 - 1) / -1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int r = (-2147483647 - 1) % -1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  /* the lines gcc takes */
  constexpr int q1 = (-2147483647 - 1) / 1 + (-2147483647 / -1);
  static_assert (q1 == -1);
  constexpr int g = -1 << 1;
  static_assert (g == -2);
  constexpr int s1 = 1 << 40;
  constexpr unsigned s2 = 1u << 32;
  constexpr unsigned long long s3 = 1uwb << 99;
  constexpr unsigned u = 0u - 1;
  return b + c + f + q + r + q1 + g + s1 + s2 + s3 + u;
}
