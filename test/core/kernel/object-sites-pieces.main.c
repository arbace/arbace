/* object-sites-pieces.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
void shown(char *s) { printf("%c\n", *s); }
struct face { char name[6]; char year[5]; int dents; };
struct coin { int metal; struct face head, tail; char edge[2][4]; };
void over_global(void), just_global(void), over_local(void), just_local(void), over_own(void), just_own(void), over_element(void), just_element(void), over_literal(void), just_literal(void), over_row(void), just_row(void);
void over_param(struct face *), just_param(struct face *), over_inner(struct coin *), just_inner(struct coin *), unsaid(struct coin *);
int over_source(const struct face *), just_source(const struct face *);
int main(void) { struct coin c = { 0 }; over_global(); just_global(); over_local(); just_local(); over_own(); just_own(); over_element(); just_element(); over_literal(); just_literal(); over_row(); just_row(); over_param(&c.head); just_param(&c.head); over_inner(&c); just_inner(&c); unsaid(&c); printf("%ld %ld\n", (long)over_source(&c.head), (long)just_source(&c.tail)); return 0; }
