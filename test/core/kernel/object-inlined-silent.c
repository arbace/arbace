/* A question of __builtin_constant_p whose 0 would call what gcc's object names nowhere (doc/core/SPEC.md §15.56): a rye loaf goes into the oven at 40 grams and no other weight, by a bound in `rye` and another in `shaped`, so gcc knows the weight there by its ranges, and c2r does not reckon them. But the scale is asked, `__tray (..)`, exactly
   where the answer is 0, and gcc's object of this file has no `__tray`: it was 1 wherever it was asked, and the call is left out here too. So is `__tray_by_night`, whose call hangs on an asm goto besides that gives nothing and only chooses a way. `__tray_of_rolls` stands in the object, for the rolls of another weight: its question stays the
   call's own. And where the condition counts beside, `__tray_counted`, gcc answers 0 and drops the call for the condition's own 0: the question stays 0 and the count is made.
   Judged with object-inlined-silent.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-no-text: __tray( */
/* c2r-no-text: __tray_by_night( */
/* c2r-text: __tray_of_rolls( */
/* c2r-mutant: ck-silent */
/* c2r-mutant: ck-silent-acts */
typedef unsigned long grams;
#define PART_OF static inline __attribute__((__always_inline__))
struct loaf { const char *dough; grams heavy; };
struct lantern { int oil; };
struct lantern yard;
extern int glances;
void __tray(grams, const char *), __tray_by_night(grams, const char *), __tray_of_rolls(grams, const char *), __tray_counted(grams, const char *);
void bake(char *oven, const char *dough, grams heavy);

PART_OF int dark(const struct lantern *l) { __asm__ goto("/* the lantern %c[l] */" : : [l] "i"(l) : : lit); return 1; lit: return 0; }
/* (a condition of two steps, with a local of its own) */
#define NO_LIGHT(l) ({ const int oil_ = (l)->oil; oil_ < 2 && dark(l); })
PART_OF void shaped(char *oven, const char *dough, grams heavy) {
  if (heavy > 40) return;
  if (!__builtin_constant_p(heavy) && NO_LIGHT(&yard)) { __tray_by_night(heavy, dough); }
  if (!__builtin_constant_p(heavy)) __tray(heavy, dough);
  bake(oven, dough, heavy);
}
int rye(char *oven, const struct loaf *l) {
  grams heavy = l->heavy;
  if (!l->dough || heavy < 40) return -1;
  shaped(oven, l->dough, heavy);
  return heavy > 40;
}

PART_OF void roll(char *oven, const char *dough, grams heavy) { if (!__builtin_constant_p(heavy)) __tray_of_rolls(heavy, dough); bake(oven, dough, heavy); }
PART_OF void glanced(const char *dough, grams heavy) { if (!__builtin_constant_p(heavy) && (glances += 2, 0)) __tray_counted(heavy, dough); }
grams rolls(char *oven, const char *dough, int many, grams heavy) {
  roll(oven, dough, 6);
  for (int k = 1; k < many; k++) { glanced(dough, heavy); roll(oven + 8 * k, dough + k, heavy); }
  return many * heavy;
}
