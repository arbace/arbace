/* Our own writing: turns.c's other side. */
#include <stdio.h>
struct two { long a, b; }; struct big { long a[4]; }; typedef int (*fn)(int, int, int); int plain(void), laid(void), picked(void), between(void), parts(void), nested(void), guess(void); void stored(int); extern long into[4];
int say(int k) { printf("%d", k); return k; }
int three(int x, int y, int z) { printf(" got %d %d %d ", x, y, z); return x; } int other(int x, int y, int z) { printf(" other %d %d %d ", x, y, z); return y; }
int nine(int a, int b, int c, int d, int e, int f, int g, int h, int i) { printf(" nine %d%d%d%d%d%d%d%d%d ", a, b, c, d, e, f, g, h, i); return 0; }
int hasp(struct two p, int x, struct two q) { printf(" pairs %ld %d %ld ", p.a, x, q.a); return 0; } int hasb(int x, struct big p, int y) { printf(" big %d %ld %d ", x, p.a[0], y); return 0; }
int many(const char *f, ...) { return *f; } fn pick(int k) { say(k); return three; }
int main(void)
{
  int r = plain(); printf("%d\n", r); r = laid(); printf("%d\n", r); r = picked(); printf("%d\n", r); r = between(); printf("%d\n", r); r = nested(); printf("%d\n", r);
  stored(1); printf("%ld %ld\n", into[1], into[3]); r = parts(); printf("%d\n", r); r = guess(); printf(" %d\n", r); return 0;
}
