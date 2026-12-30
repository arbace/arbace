/* Arbace's own, EPL-1.0. */
#include "shelf.h"
#include "cellar.c"
int shelves;
static struct rail all = { 0, &all.nearest };
static int weigh_kind(const struct shelf *s) { return s->tag.kind * 4 + shelf_level(s); }
static void drop(struct shelf *s) { shelves -= rail_unhook(&all, &s->hook); }
static const struct shelf_ops ops = { weigh_kind, drop };

int depot_add(struct shelf *s, struct room *room, unsigned int kind)
{
	if (!s || s->locked) return shelf_refuse(s, 16);
	s->room = room;
	s->tag.all = shelf_order(kind, shelf_next_number());
	s->ops = &ops;
	s->uses.n = 1;
	rail_hang(&all, &s->hook);
	return shelf_slow(++shelves);
}
struct shelf *depot_find(struct room *room)
{
	for (struct hook *h = all.nearest; h; h = h->beyond)
		if (shelf_of(h)->room == room) return shelf_get(shelf_of(h));
	return 0;
}
void depot_done(struct shelf *s) { shelf_known(s); shelf_put(s); }
/* a function of the unit's own that stays in its shim, by a name another unit uses too */
static always int bears(const struct shelf *s, int n) { return s->level > n + FAR; }
int depot_bears(const struct shelf *s, const void *t, long weight) { return shelf_bears(s, weight) + bears(s, weight) + spread_bears(t, weight) + shelf_given(1); }
/* what runs at each way out: its closure is this unit's, though c2r_rt has the type (KID-D17) */
static void unlock(struct shelf **s) { (*s)->locked = 0; if (rail_unhook(&all, &(*s)->hook)) rail_hang(&all, &(*s)->hook); }
int depot_audit(struct shelf *s, int most)
{
	struct shelf *held __attribute__((__cleanup__(unlock))) = s;
	int n = 0;
	s->locked = 1;
	for (struct hook *h = all.nearest; h; h = h->beyond) {
		if (shelf_of(h)->locked && shelf_of(h) != s) return -1;
		n += shelf_of(h)->ops->weigh(shelf_of(h));
		if (n > most) return -2;
	}
	return held->level + n;
}
int depot_deep(struct shelf *s, int n) { struct cellar c = { s, n + 1 }; return cellar_deep(&c, n); }
