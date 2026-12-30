/* object-section-flags.c's harness (core-kernel c2r-objects-judge): the section own holds the object. Arbace's own, EPL-1.0. */
extern int printf(const char *, ...);
extern int __start_own[], __stop_own[], first;
int read_first(void);
int main(void)
{
	printf("%d %d %d\n", (int)(__stop_own - __start_own), __start_own == &first, read_first());
	return 0;
}
