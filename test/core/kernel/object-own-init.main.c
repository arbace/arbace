/* object-own-init's calls */
#include <stdio.h>
#include <string.h>
#define ALL(X) X(stack) X(upside) X(weighed) X(stamped) X(loaded) X(rows) X(bits) X(literal) X(again) X(inner) X(round) X(back) X(lent) X(crated) X(strips) X(ring) X(ringed) X(sized)
#define DECL(f) void f(int);
ALL(DECL)
void out(long v) { printf(" %ld", v); }
int tally(const void *p, int n) { int v[8], s = 0; memcpy(v, p, 4 * n); for (int i = 0; i < n; i++) s = s * 3 + v[i]; printf(" t%d", s); return s; }
int stamp(void *p, int at, int v) { int w; memcpy(&w, (char *)p + 4 * at, 4); memcpy((char *)p + 4 * at, &v, 4); printf(" s%d", w); return v + 1; }
long fill(long *w) { w[0] = -2; w[1] = -3; return 5; }
int say(int n) { printf(" c%d", n); return n; }
#define CALL(f) printf(#f); f(2); printf(" |"); f(5); printf("\n");
int main(void) { ALL(CALL) return 0; }
