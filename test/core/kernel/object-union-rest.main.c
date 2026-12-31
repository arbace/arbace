/* object-union-rest.c's harness. Arbace's own. */
int printf(const char *, ...);
int empty(void), named(int), inside(int), statics(void);
int main(void)
{
	printf("%d %d %d %d\n", empty(), named(5), inside(4), statics());
	return 0;
}
