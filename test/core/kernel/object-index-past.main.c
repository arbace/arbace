/* object-index-past.c's harness: the call at the index past the end ends the program. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void exit(int);
extern int room[3];
int put(int), moved(int), leaving;
int leave(int i)
{
	if (leaving && i == 3) {
		printf("%d %d %d\n", room[0], room[1], room[2]);
		exit(0);
	}
	return i + 5;
}
int main(void)
{
	printf("%d\n", moved(1));
	leaving = 1;
	printf("%d %d %d\n", put(1), put(2), put(0));
	put(3);
	return 1;
}
