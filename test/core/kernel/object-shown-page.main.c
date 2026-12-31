/* object-shown-page.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int mark(char *, int), rule(int, char *), leaf(char *, int);
int ink(char *p) { return p[0] = 'i'; }
int main(void) { char page[8]; return mark(page, 5) + rule(6, page) + leaf(page, 4); }
