/* after-tag 267: each CRLF of a raw string is one new-line (gcc 15.2, clang); a splice in one stays, a lone CR too */
#define S(x) #x
#define M R"(m
n)"
static const char a[] = R"(a
b)", b[] = R"xy(
)x
)xy", c[] = R"(p\
q)", d[] = u8R"(
)" "z", e[] = S (R"(s
t)"), f[] = M;
static const __WCHAR_TYPE__ w[] = LR"(a
b)";
static const __CHAR16_TYPE__ u[] = uR"(
)";
int main (void)
{
  if (sizeof a != 4 || a[1] != '\n') return 1;
  if (sizeof b != 5 || b[0] != '\n' || b[3] != '\n') return 2;
  if (sizeof c != 5 || c[1] != '\\' || c[2] != '\n') return 3;
  if (sizeof d != 3 || d[0] != '\n') return 4;
  if (sizeof e != 9 || e[4] != '\n' || e[5] != 't') return 5;
  if (sizeof f != 4 || f[1] != '\n') return 6;
  if (sizeof w != 4 * sizeof *w || w[1] != '\n') return 7;
  if (sizeof u != 2 * sizeof *u || u[0] != '\n') return 8;
  if (__LINE__ != 26) return 9;
  return 0;
}
