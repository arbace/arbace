#include <stdio.h>
static int bells;
int rings(int who) { bells++; return who & 1; }
int bakes(int), sweeps(int), evenings(int), single(int), weighs(int), visits(int), passes(int), rounds(int);
#define SHOW(f) for (int i = 0; i < 6; i++) { bells = 0; int r = f(i); printf("%s(%d) = %d, %d bells\n", #f, i, r, bells); }
int main(void) { SHOW(bakes) SHOW(sweeps) SHOW(evenings) SHOW(single) SHOW(weighs) SHOW(visits) SHOW(passes) SHOW(rounds) return 0; }
