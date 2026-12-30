/* object-numbers-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
int ask(int n) { return n; }
int crowded(size), queued(int), counted(size), by_step(size), one_more(size), one_less(unsigned), with_bags(size, size), icy(int), last_stop(int), no_crumbs(int), odd_size(int);
unsigned depot(void), night_line(unsigned);
long first_day(void), first_days(void), by_weekday(int), on_shelf(const long *), in_bag(signed char), in_boxes(unsigned long), either_day(void), by_word(void), both_sell(int), one_offers(long);
long put_back(long *), written(void), unwritten(int), any_coats(int), turned(int), or_rainy(int, int), till_none(int), hooks_to(int), only_said(int), one_gone(int), list_again(const int *);
int main(void)
{
	long shelf[3] = { 8, 8, 8 }; const int list = 8;
	printf("%d %d %d %d %d %d %d %d\n", crowded(8), queued(8), counted(8), by_step(8), one_more(8), one_less(8), with_bags(8, 8), icy(8));
	printf("%d %u %u %ld %ld\n", last_stop(8), depot(), night_line(14), first_day(), first_days());
	printf("%ld %ld %ld %ld %d\n", by_weekday(8), on_shelf(shelf), in_bag(8), in_boxes(8), no_crumbs(8));
	printf("%ld %ld %ld %ld %ld %ld %ld %d\n", either_day(), by_word(), both_sell(8), one_offers(8), put_back(shelf), written(), unwritten(1), odd_size(8));
	printf("%ld %ld %ld %ld %ld\n", any_coats(8), turned(8), or_rainy(8, 8), till_none(8), hooks_to(8));
	printf("%ld %ld %ld\n", only_said(8), one_gone(8), list_again(&list));
	return 0;
}
