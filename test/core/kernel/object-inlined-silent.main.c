/* object-inlined-silent.c's harness: a baker, two kinds of dough. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long grams;
struct loaf { const char *dough; grams heavy; };
int rye(char *, const struct loaf *);
grams rolls(char *, const char *, int, grams);
int glances;
void __tray(grams heavy, const char *dough) { printf("the tray: %lu of %s\n", heavy, dough); }
void __tray_by_night(grams heavy, const char *dough) { printf("the tray by night: %lu of %s\n", heavy, dough); }
void __tray_of_rolls(grams heavy, const char *dough) { printf("the rolls' tray: %lu of %s\n", heavy, dough); }
void __tray_counted(grams heavy, const char *dough) { printf("counted: %lu of %s\n", heavy, dough); }
void bake(char *oven, const char *dough, grams heavy) { memcpy(oven, dough, heavy); printf("baked %lu\n", heavy); }
int main(void) {
  static char oven[64];
  struct loaf l = { "caraway, water, salt, rye and a day's rest" };
  for (l.heavy = 38; l.heavy < 43; l.heavy++) { memset(oven, 0, sizeof oven); int r = rye(oven, &l); printf("%lu: %d <%s>\n", l.heavy, r, oven); }
  memset(oven, 0, sizeof oven);
  printf("%lu grams\n", rolls(oven, "wheat and milk", 4, 5));
  for (int k = 0; k < 4; k++) printf("<%s>", oven + 8 * k);
  printf(" %d glances\n", glances);
  return 0;
}
