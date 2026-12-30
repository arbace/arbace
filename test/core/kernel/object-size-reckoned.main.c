/* Beside object-size-reckoned.c. `borrowed` isn't run: there the two differ, which its row says. */
typedef unsigned long size;
int printf(const char *, ...);
static char loft[64];
void by_ear(void *rope) { printf("by ear%s\n", rope == loft ? "" : ", another rope"); }
void by_ear_told(void *rope) { printf("by ear, told%s\n", rope == loft ? "" : ", another rope"); }
void by_count(void *rope, int bell) { printf("by count, bell %d%s\n", bell, rope == loft ? "" : ", another rope"); }
void *hang(size yards) { return yards ? loft : 0; }
void stranger(void *), stranger_told(void *), *peal(size, size), *peal_told(size, size);
int main(void)
{
	stranger(loft); stranger_told(loft);
	printf("%d\n", peal(3, 9) == loft && peal_told(3, 9) == loft);
	printf("%d\n", peal(1ul << 40, 1ul << 40) == loft && peal_told(1ul << 40, 1ul << 40) == loft);
	printf("%d\n", !peal(0, 4) && !peal_told(4, 0));
	return 0;
}
