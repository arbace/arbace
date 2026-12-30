/* object-const-p-scalar.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
const int elsewhere = 8;
long filed(void), scalars(void), others(void), operands(void), locals(int), forms(int);
int sized(void), labelled(int), read_all(void);
int main(void)
{
	printf("%ld %d %ld %ld %ld %ld %ld %d\n", filed(), sized(), scalars(), others(), operands(), locals(3), forms(3), read_all());
	for (int i = 19; i < 34; i++) printf("%d ", labelled(i));
	printf("\n");
	return 0;
}
