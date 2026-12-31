/* object-shown-trough.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int water(char *), well(char *);
int fill(char *p) { return p[0] = 3; }
int main(void) { char pail[9]; return water(pail) + well(pail); }
