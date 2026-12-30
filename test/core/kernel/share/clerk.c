/* Arbace's own, EPL-1.0. */
#include "shelf.h"
#include "cellar.c"
struct room { struct count people; struct rail shelves; struct lanes lanes; const char *name; };
int room_take(struct room *m, struct shelf *s)
{
	if (s->room && s->room != m) return shelf_refuse(s, 13);
	rail_hang(&m->shelves, &s->hook);
	count_inc(&m->people);
	s->room = m;
	return shelf_slow(shelf_next_number());
}
int room_leave(struct room *m)
{
	while (!rail_bare(&m->shelves)) {
		struct shelf *s = shelf_of(m->shelves.nearest);
		rail_unhook(&m->shelves, &s->hook);
		shelf_put(s);
	}
	return count_dec_and_test(&m->people);
}
int room_levels(const struct shelf *a, const struct shelf *b) { shelf_known(a); return shelf_level(a) - shelf_level(b); }
long room_lanes(const struct room *m) { return lanes_sum(&m->lanes) - lanes_first(&m->lanes); }
static always int bears(const struct shelf *s, int n) { return s->level < n + FAR; }
long room_bears(const struct room *m, const struct shelf *s, long weight) { return shelf_bears(s, weight) + bears(s, weight) + lanes_bear(&m->lanes, weight) + shelf_given(2); }
int clerk_loads(const struct train *t, int most) { return train_load(t) < most; }
int clerk_steps(struct shelf *s) { struct cellar c = { s, 3 }; return cellar_steps(&c) - cellar_deep(&c, 9); }
