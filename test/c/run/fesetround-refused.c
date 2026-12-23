/* ci-run verdict: exit 0. fesetround's answer is the truth (CS34 (a)): 0 only when arithmetic, rint, nearbyint and lrint then
   round so, else nonzero with the mode in force unchanged, as is fesetenv's for an environment of another rounding, and
   feupdateenv's (c-silent-2-1223: 0, musl's own not looking at fesetenv's). gcc's hold
   the modes, ci's refuse all but to nearest. Before c-left-3-1223 ci answered 0 and rounded to nearest. Checks itself. */
#include <fenv.h>
#include <math.h>

static volatile double one = 1, three = 3, half5 = 2.5, nhalf5 = -2.5;
static volatile float f1 = 1, f3 = 3;

#pragma GCC optimize ("rounding-math")

/* the values each mode gives: 1/3 up or down, 1/3 in float, rint of 2.5 and of -2.5 */
static int honoured(int mode) {
  int up = mode == FE_UPWARD;
  double third = up ? 0x1.5555555555556p-2 : 0x1.5555555555555p-2;
  float thirdf = up || mode == FE_TONEAREST ? 0x1.555556p-2f : 0x1.555554p-2f;
  double r = up ? 3 : 2, n = mode == FE_DOWNWARD ? -3 : -2;
  if (one / three != third) return 0;
  if (f1 / f3 != thirdf) return 0;
  if (rint(half5) != r || nearbyint(half5) != r || lrint(half5) != (long)r) return 0;
  return rint(nhalf5) == n;
}

int main(void) {
  static const int modes[] = {FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO, FE_TONEAREST};
  fenv_t envs[4], start;
  int held[4];
  if (fegetround() != FE_TONEAREST || !honoured(FE_TONEAREST)) return 1;
  if (fegetenv(&start)) return 2;
  for (int i = 0; i < 4; i++) {
    int before = fegetround(), r = fesetround(modes[i]);
    held[i] = r == 0;
    if (fegetround() != (held[i] ? modes[i] : before)) return 10 + i;
    if (!honoured(fegetround())) return 20 + i;
    if (fegetenv(&envs[i])) return 30 + i;
  }
  if (!held[3]) return 3;
  if (fesetround(0x123) == 0 || fegetround() != FE_TONEAREST) return 4;
  /* an environment with each rounding put in fenv_t's control word (x86's bits 10 and 11) */
  for (int i = 0; i < 4; i++) {
    fenv_t e = start;
    *(unsigned short *)&e = (*(unsigned short *)&e & ~0xc00) | modes[i];
    if (sizeof e >= 32) ((unsigned *)&e)[7] = (((unsigned *)&e)[7] & ~0x6000u) | (unsigned)modes[i] << 3;
    int before = fegetround(), r = fesetenv(&e);
    if (fegetround() != (r == 0 ? modes[i] : before)) return 40 + i;
    if (!honoured(fegetround())) return 50 + i;
    if (fesetround(FE_TONEAREST)) return 8;
    r = feupdateenv(&e);
    if (fegetround() != (r == 0 ? modes[i] : FE_TONEAREST)) return 60 + i;
    if (fesetround(FE_TONEAREST)) return 9;
  }
  if (fesetenv(&start) || fegetround() != FE_TONEAREST) return 5;
  if (fesetenv(FE_DFL_ENV) || fegetround() != FE_TONEAREST) return 6;
  if (feholdexcept(&start) || feupdateenv(&start) || fegetround() != FE_TONEAREST) return 7;
  return 0;
}
