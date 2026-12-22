/* ci-run verdict: exit 0. Character constants whose value has its 32nd bit set are negative ints (queue 874, after-tag 224). */
#include <stdlib.h>
#include <wchar.h>
#define W L'\x80000001'
#define KIND(x) _Generic (x, int: 1, long: 2, unsigned: 3, default: 4)
#define CHECK(x) do { if (!(x)) abort (); } while (0)
#if L'\xffffffff' > 0 || U'\xffffffff' < 0
#error the preprocessor
#endif
wchar_t g[] = { L'\xffffffff', L'\x80000000', L'\x7fffffff', L'a' };

int
main (void)
{
  CHECK (KIND (W) == 1 && sizeof (W) == 4 && W == -2147483647);
  CHECK (KIND (L'\xffffffff') == 1 && L'\xffffffff' == -1 && KIND (U'\xffffffff') == 3);
  CHECK (KIND (L'\x80000000') == 1 && L'\x80000000' == -2147483647 - 1 && L'\x80000000' < 0);
  CHECK (KIND ('\200\0\0\0') == 1 && '\200\0\0\0' == -2147483647 - 1);
  CHECK (KIND (-2147483648) == 2);
  long l = W;
  CHECK (l == -2147483647L && g[0] == -1 && g[1] < g[0] && g[2] == 2147483647 && g[3] == 97);
  return 0;
}
