/* object-align-address.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct seat { short row, place; long price; };
struct seat *sold(char, int), *stood(int), *exit_door(void), *offered(unsigned, struct seat *), *upstairs(int);
long *price(unsigned), crooked(void);
int *bell(int);
int main(void)
{
	long takings = 0;
	for (int n = 0; n < 12; n++) { struct seat *s = sold('s', n); s->row = n / 4; s->place = n % 4; *price(n) = 30 - 5 * s->row; }
	for (struct seat *s = sold('s', 0); s != exit_door(); s++) takings += s->price;
	printf("%ld, %ld crooked, %d nowhere\n", takings, crooked(), sold('?', 1) == 0);
	upstairs(3)->place = 8; stood(4)->row = -2;
	printf("%d %d %ld %ld\n", sold('b', 7)->place, sold('-', 4)->row, (long)(upstairs(5) - upstairs(0)), (long)(stood(6) - sold('-', 1)));
	printf("%d %d %ld\n", offered(5, 0) == 0, offered(6, 0) == sold('s', 3), (long)(offered(7, stood(0)) - stood(0)));
	*bell(1) *= 3;
	for (int k = 0; k < 3; k++) printf("%d ", *bell(k));
	printf("\n");
	return 0;
}
