/* object-weak-table.c's hosted harness (core-kernel c2r-objects-judge): it defines wind and turn, and neither rain nor tap. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct face { int marks; const char *unit; };
struct dial { struct face face; int reads; };
struct dial wind = { { 64, "kn" }, 12 };
int turn(int x) { return x * 10; }
int rain_is_up(void), wind_is_up(void), tap_is_up(void), marks(int i), push(int i, int x), hooked(int i), rain_hook(void), paint(int i), shelved(int i);
int inspected(void);
/* counts the dials that hang, and hangs the first in the second's place too */
int inspect(struct dial **dials, int (**hands)(int), unsigned long *first)
{
	int up = 0;
	for (int i = 0; i < 3; i++)
		up += (dials[i] != 0) + 10 * (hands[i] != 0);
	if (*first == (unsigned long)&wind)
		dials[1] = dials[0];
	return up;
}

int main(void)
{
	printf("up %d %d %d marks %d %d %d", rain_is_up(), wind_is_up(), tap_is_up(), marks(0), marks(1), marks(2));
	printf(" push %d %d %d hooks %d %d %d", push(0, 5), push(1, 5), push(2, 5), hooked(0), hooked(1), rain_hook());
	printf(" paint %d %d shelf %d %d\n", paint(0), paint(1), shelved(0), shelved(1));
	int up = inspected();
	printf("inspected %d marks %d %d %d up %d %d\n", up, marks(0), marks(1), marks(2), rain_is_up(), wind_is_up());
	return 0;
}
