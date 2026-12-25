/* { dg-do compile } */
/* { dg-options "-std=c23 -w" } */
/* c-words-roads-2-1224: a constexpr object's initializer whose arithmetic gcc 15.2 refuses though ci's fold took it (main's
   runs, gcc 15.2 -std=c23): a signed overflow, which wrapped ("'constexpr' integer initializer is not an integer constant
   expression"); a division by 0, which faulted at run time, and a negative shift count ("initializer element is not
   constant"). The lines gcc takes, with a warning at most, stay taken: a left shift of a negative value, shifts past the width,
   unsigned wrapping. c-constexpr-ops-2-1225: every operation that is evaluated, not the outermost alone; and what gcc leaves to
   its later folding, taken again: an overflow beside a shift past the type, under a comparison or in a chosen arm. Their
   mutant: CI_WORDS_MUTANT=cxops. */
struct s2 { int a, b; };
int main (void)
{
  constexpr int b = 2147483647 + 1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int c = 1 / 0; /* { dg-error "initializer element is not constant" } */
  constexpr int f = 1 << -1; /* { dg-error "initializer element is not constant" } */
  constexpr int q = (-2147483647 - 1) / -1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int r = (-2147483647 - 1) % -1; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  /* one inside another operation (c-constexpr-ops-2-1225) */
  constexpr int a1 = 1 + 2 + 2147483647; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int a2 = -(-2147483647 - 1); /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr double a3 = 1 / 0; /* { dg-error "initializer element is not constant" } */
  constexpr double a4 = 2147483647 + 1; /* { dg-error "'constexpr' initializer is not an arithmetic constant expression" } */
  constexpr int a5 = !(1 / 0); /* { dg-error "initializer element is not constant" } */
  constexpr int a6 = _Generic (1, int: 1 / 0, long: 3); /* { dg-error "initializer element is not constant" } */
  constexpr int a7 = nullptr == 0 ? 4 : 5; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int a8 = 1 ? 1 / 0 : 3; /* { dg-error "initializer element is not constant" } */
  constexpr int a9 = !(2147483647 + 1); /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int a10 = 1.5 < 2; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int a11 = -(1 << 31); /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr int a12[] = { (1 << 31) - 1, 2 }; /* { dg-error "'constexpr' integer initializer is not an integer constant expression" } */
  constexpr struct s2 a13[] = { { 1, 2 }, { 3, 1 / 0 } }; /* { dg-error "initializer element is not constant" } */
  /* the lines gcc takes */
  constexpr int t1 = (1 << 31) - 1;
  static_assert (t1 == 2147483647);
  constexpr long t2 = (1L << 63) - 1;
  static_assert (t2 == 9223372036854775807L);
  constexpr int t3 = 1 >> -1;
  constexpr int t4 = 0 << -1;
  constexpr bool t5 = (bool) (2147483647 + 1);
  constexpr int t6 = 1 ? 2147483647 + 1 : 0;
  constexpr int t7 = 1 || 1 / 0;
  constexpr int t8 = _Generic (1, int: 3, long: 1 / 0);
  constexpr int t9 = 0 ? 1 / 0 : sizeof (1 / 0);
  constexpr double t10 = 1.0 / 0;
  constexpr int t11 = (2147483647 + 1) == 5;
  constexpr int q1 = (-2147483647 - 1) / 1 + (-2147483647 / -1);
  static_assert (q1 == -1);
  constexpr int g = -1 << 1;
  static_assert (g == -2);
  constexpr int s1 = 1 << 40;
  constexpr unsigned s2 = 1u << 32;
  constexpr unsigned long long s3 = 1uwb << 99;
  constexpr unsigned u = 0u - 1;
  return a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12[0] + a13[0].a + t1 + t2 + t3 + t4 + t5 + t6 + t7 + t8 + t9 + t10 + t11
         + b + c + f + q + r + q1 + g + s1 + s2 + s3 + u;
}
