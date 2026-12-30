/* object-sites-text.c's harness: which way each function goes. Arbace's own, EPL-1.0. */
#include <stdio.h>
int straight(void), either(int), chosen(int), broken(int), by_way(void), own(void), known(void);
int main(void)
{
	printf("straight %d\n", straight()); printf("either %d %d\n", either(1), either(2)); printf("chosen %d %d\n", chosen(1), chosen(2)); printf("broken %d %d\n", broken(1), broken(2));
	printf("by_way %d\n", by_way()); printf("own %d\n", own()); printf("known %d\n", known());
	return 0;
}
