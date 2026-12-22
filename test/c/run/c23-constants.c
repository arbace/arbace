/* ci-run verdict: exit 0. C23's true, false and nullptr, keywords also out of the program's own macros (queue 874): each once the
   constant 1, 0 or (void *) 0 there. */
// { dg-options "-std=gnu23" }
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#define T true
#define F false
#define N nullptr
#define ID(x) x
#define KIND(x) _Generic(x, bool: 1, int: 2, nullptr_t: 3, void *: 4, default: 5)
#define STR(x) #x
#define XSTR(x) STR(x)
#ifdef true
#error true is a macro
#endif
#undef nullptr
#if !T || F || N
#error the preprocessor
#endif
#define CHECK(x) do { if (!(x)) abort (); } while (0)

static void
variadic (int n, ...)
{
  va_list ap;
  va_start (ap, n);
  CHECK (va_arg (ap, int) == 1);
  CHECK (va_arg (ap, void *) == nullptr);
  CHECK (va_arg (ap, char *) == nullptr);
  CHECK (va_arg (ap, int) == 9);
  va_end (ap);
}

constexpr auto k = T;
constexpr nullptr_t kn = N;
struct s { unsigned a : true; int *p; } s = { T, N };
int dim[T + 1];

int
main (void)
{
  CHECK (KIND (T) == 1 && KIND (F) == 1 && KIND (N) == 3 && KIND (ID (true)) == 1 && KIND (ID (ID (nullptr))) == 3 && KIND (k) == 1);
  CHECK (KIND (+T) == 2 && KIND ((T)) == 1 && KIND (T ? T : F) == 2 && KIND (!T) == 2);
  CHECK (sizeof (T) == 1 && sizeof (N) == 8 && sizeof (+F) == 4 && sizeof dim == 8);
  auto a = T;
  auto b = N;
  typeof (F) c = 7;
  a = 4;
  CHECK (a == 1 && c == 1 && KIND (b) == 3 && b == kn);
  int *p = T ? N : &dim[0];
  CHECK (p == N && !p && s.a == T && s.p == N);
  CHECK (XSTR (T)[0] == 't' && sizeof XSTR (N) == 8);
  switch (1) { case F: abort (); case T: break; }
  variadic (1, T, N, nullptr, 9);
#define true 5
  CHECK (KIND (T) == 2 && T == 5);
#undef true
  CHECK (KIND (T) == 1);
  return F;
}
