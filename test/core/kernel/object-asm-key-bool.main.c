/* object-asm-key-bool.c's harness. Arbace's own. */
int printf(const char *, ...);
extern int truths(void), wide(void), bytes(void), passed(void);
int main(void)
{
	printf("%d %d %d %d\n", truths(), wide(), bytes(), passed());
	return 0;
}
