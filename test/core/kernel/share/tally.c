/* The header read under a macro of this unit's: struct lanes and lanes_sum are another structure and another function. Arbace's own, EPL-1.0. */
#define LANES 8
#include "shelf.h"
long tally(const struct lanes *l, struct shelf *s)
{
	long n = lanes_sum(l) - lanes_first(l);
	s = shelf_get(s);
	if (s) n += s->ops->weigh(s) + s->tag.number;
	shelf_put(s);
	return n;
}
long tally_bears(const struct lanes *l, const struct shelf *s, const void *t, long weight)
{
	return shelf_bears(s, weight) + lanes_bear(l, weight) + spread_bears(t, weight);
}
