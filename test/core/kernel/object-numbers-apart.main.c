/* object-numbers-apart.c's harness (core-kernel c2r-objects-judge): each function's answer, printed by gcc's object and by c2r's. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
struct jar { int beans, lids; };
extern int *beans_of(struct jar *), lent(struct jar *, int *), found(struct jar *, int *), either(int);
int ask(int n) { return n; }
int main(void)
{
	struct jar j = { 1, 2 };
	int other = 0;
	printf("%d %d\n", lent(&j, &other), other);
	printf("%d\n", lent(&j, beans_of(&j)));
	printf("%d %d %d\n", found(&j, &other), found(&j, &j.beans), j.beans);
	printf("%d %d\n", either(0), either(1));
	return 0;
}
