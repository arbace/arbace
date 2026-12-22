/* c-complex-1222: a library function named only in an array size of a declared name (a local's, a parameter's, a for's variable's, a
   typedef's), evaluated when the declaration is reached. ci linked what a function's body and initializers name and looked at no
   declared name's type: `char text[strlen (s) + 1]` alone ended in "undefined function strlen". Each function here is named once.
   Status 0 when every size is C's, else the first that is not. */
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static unsigned long local(const char *s) { char text[strlen(s) + 1]; return sizeof text; }
static unsigned long pointed(const char *s) { char (*p)[2][atoi(s)]; return sizeof *p; }
static unsigned long parameter(const char *n, char (*q)[atol(n)]) { return sizeof *q; }
static unsigned long loop(const wchar_t *s) { for (char z[wcslen(s)];;) return sizeof z; }
static unsigned long named(const char *n) { typedef int T[atoll(n)]; T v; return sizeof v; }

int main(void) {
  char row[5];
  if (local("four") != 5) return 1;
  if (pointed("7") != 14) return 2;
  if (parameter("5", &row) != 5) return 3;
  if (loop(L"abc") != 3) return 4;
  if (named("3") != 3 * sizeof(int)) return 5;
  return 0;
}
