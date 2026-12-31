/* Our own writing: again.c's other side. */
#include <stdio.h>
extern int early, amid, row[3], room[4], wide; extern const int fixed; extern struct s { int x, y; } pair; int next(void), main_sum(void);
int main(void) { int a = next(), b = next(); printf("%d %d %d %d %d %d %d %d %d %d %d\n", early, amid, a, b, row[0] + row[1] + row[2], room[3], pair.x, pair.y, fixed, wide, main_sum()); return (int) ((unsigned long) &wide % 64); }
