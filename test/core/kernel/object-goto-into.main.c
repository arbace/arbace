/* object-goto-into.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int piles[5] = { 12, 31, 26, 84, 6 }, looks;
int weigh(int coins) { looks++; return coins - coins / 10; }
int purse(int), two_purses(int, int), roll_up(int), heaps(int), trebled(const int *), topped(const int *);
int main(void)
{
	for (int i = 0; i < 5; i++) printf("%d ", purse(i));
	printf("looks %d\n", looks);
	for (int i = 0; i < 5; i++) for (int j = 0; j < 5; j++) printf("%d%c", two_purses(i, j), j == 4 ? '\n' : ' ');
	for (int i = 0; i < 5; i++) printf("%d ", heaps(i));
	printf("looks %d\n", looks);
	for (int i = 0; i < 5; i++) printf("%d %d ", trebled(&piles[i]), topped(&piles[i]));
	for (int i = 0; i < 10; i++) printf("%d ", roll_up(i % 5));
	printf("looks %d piles", looks);
	for (int i = 0; i < 5; i++) printf(" %d", piles[i]);
	printf("\n");
	return 0;
}
