// an enumeration's array initialized, wherever a list may stand: its element's type is asked of the unit's records (is it a character
// array, which a string literal fills?), with none bound c2r stopped at each
#include <stdio.h>
enum e { A, B = 7, C }; typedef enum e te; enum : unsigned char { L, H = 200 }; enum small : unsigned char { S1 = 1, S2 = 200 };
enum e file[3] = {B, C}; static const te fixed[] = {C, A, B}; struct s { enum e k[2]; int n; te one; } st = {{C, B}, 4, B};
static enum small bytes[4] = {S2, S1}; static struct s rows[2] = {[1] = {.k = {[1] = C}, .n = 3}};
static int sum(const enum e *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) {
  enum e l[2] = {C}; te grid[2][2] = {{A, B}, C};
  printf("%d %d %d\n", sum(file, 3), sum(fixed, 3), sum(st.k, 2) + st.n + st.one);
  printf("%d %d %d\n", bytes[0] + bytes[1] + bytes[2], rows[1].k[1] + rows[1].n + rows[0].n, (int)sizeof bytes);
  printf("%d %d %d\n", sum(l, 2), sum(grid[0], 2), sum(grid[1], 2));
  return sum((enum e[]){B, A, C}, 3) != 708;
}
