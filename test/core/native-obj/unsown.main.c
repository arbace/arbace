/* Our own writing. */
#include <stdio.h>
struct pot { int seeds, depth; }; struct tray { const char *herb; long shelf; struct pot pots[]; }; struct jar { char lid; char label[][4]; };
extern struct tray basil, dill, cress; extern struct jar salt; int sown(void);
#define LENGTH(s) do { extern const char __start_##s[], __stop_##s[]; printf(#s " %d\n", (int)(__stop_##s - __start_##s)); } while (0)
int main(void) { LENGTH(tray_basil); LENGTH(tray_mint); LENGTH(tray_thyme); LENGTH(tray_dill); LENGTH(tray_sage); LENGTH(tray_cress); LENGTH(jar_salt);
  printf("%d %d %d %d\n", basil.pots[0].seeds + basil.pots[1].seeds, dill.pots[2].depth + dill.pots[3].depth, cress.pots[0].seeds + cress.pots[1].seeds, sown());
  printf("%s %s %d\n", dill.herb, salt.label[0], salt.label[2][0]); return 0; }
