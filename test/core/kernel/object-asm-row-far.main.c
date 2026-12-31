/* Beside object-asm-row-far.c. */
int printf(const char *, ...);
struct lamp { int turns; const void *lit_by; };
extern struct lamp lamps[3];
int entries;
int unlit(const struct lamp *), broken(const struct lamp *), second(const void *);
int main(void)
{
	static int keeper;
	const struct lamp l[] = { { 1, &keeper }, { 2, (const void *)0xfade000000000040UL }, { 3, (const void *)0x7000000000000010UL }, { 4, 0 } };
	for (int i = 0; i < 4; i++) printf("%d %d\n", unlit(&l[i]), broken(&l[i]));
	printf("%d %d %d\n", second(&lamps[1]), second(&lamps[0]), entries);
	return 0;
}
