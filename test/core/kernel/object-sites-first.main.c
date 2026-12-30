/* Beside object-sites-first.c. */
int printf(const char *, ...);
void simple(long *), inside(long *, int);
int main(void)
{
	long a[22] = { 0 };
	simple(a); for (int i = 0; i < 16; i++) printf("%ld ", a[i]);
	printf("\n");
	inside(a, 1); for (int i = 0; i < 22; i++) printf("%ld ", a[i]);
	printf("\n");
	return 0;
}
