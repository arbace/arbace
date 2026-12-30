/* Our own writing: scopes.c's other side. */
#include <stdio.h>
struct s { int f, g[14]; struct s *n; };
int fill(struct s *p, int v) { p->f = v; for (int i = 0; i < 14; i++) p->g[i] = v * i + 7; p->n = p; return v ^ 1; }
int sum(const struct s *p) { int r = p->f; for (int i = 0; i < 14; i++) r = r * 3 + p->g[i]; return r; }
int blocks(int), zeros(int), literal(int), literals(int), value(int), kept(int), handed(int), copied(int), placed(int);
int main(void) { for (int v = -2; v < 6; v++) printf("%d %d %d %d %d %d %d %d %d\n", blocks(v), zeros(v), literal(v), literals(v), value(v), kept(v), handed(v), copied(v), placed(v)); return 0; }
