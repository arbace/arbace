/* object-func-compare.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
const char *kept;
int own(void), held(void), differ(int), apart(void);
const char *given(void);
int main(void)
{
	printf("%d %d %d\n", own(), held(), differ(1));
	printf("%s %s %d\n", kept, given(), given() == given());
	printf("%d\n", apart());
	return 0;
}
