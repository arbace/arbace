/* The bytes of a member of what an inline function's parameter points to (doc/core/SPEC.md §15.56), where how much of it is read is known only when the program runs: a bill adds up as many prices of a menu as there is room for, and says how many dishes were left. gcc inlines the function and knows the caller's object: what is left of it
   behind the member, and no more of the member than that. c2r asked the caller for the pointer itself, not for a member behind it: of a whole object it said nothing, so the check was left out, and of a part the member's own bytes, however short the caller's object, so it came too late. Now the caller is asked for what stands behind the
   pointer. An unknown caller's object stays unknown, its member as large as it is. Judged with object-bytes-member.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-caller */
#define ALWAYS static inline __attribute__((__always_inline__))
struct menu { int prices[6]; };
struct inn { short rooms; struct menu menu; int keys[3]; long owner; };
static struct menu daily[1] = { { { 7, 9, 4, 12, 3, 6 } } };
static struct inn inn = { 6, { { 20, 1, 8, 2, 5, 3 } }, { 11, 13, 17 }, 1 };
extern struct menu guests_own;
extern int torn[3];

/* the prices' sum, and how many dishes are not in it */
ALWAYS long added(const int *price, int dishes, unsigned long whole, unsigned long part)
{
	const unsigned long room = whole < part ? whole : part;
	long sum = 0;
	int k = 0;
	while (k < dishes && (k + 1) * sizeof *price <= room) sum += price[k++];
	return sum * 100 + dishes - k;
}
ALWAYS long column(const int *price, int dishes) { return added(price, dishes, __builtin_dynamic_object_size(price, 0), __builtin_dynamic_object_size(price, 1)); }
ALWAYS long bill(const struct menu *m, int dishes) { return column(m->prices, dishes); }
ALWAYS long bill_of(const struct menu (*board)[1], int dishes) { return bill(*board, dishes); }
ALWAYS long keys(const struct inn *i, int n) { return added(i->keys, n, __builtin_object_size(i->keys, 0), __builtin_object_size(&i->keys[1], 1)); }

long by_day(int dishes) { return bill(daily, dishes); }
long by_board(int dishes) { return bill_of(&daily, dishes); }
long at_inn(int dishes) { return bill(&inn.menu, dishes); }
long brought(int dishes) { return bill(&guests_own, dishes); }
long torn_off(int dishes) { return bill((const struct menu *)torn, dishes); }
long misread(int dishes) { return bill((const struct menu *)((const char *)&inn + 32), dishes); }
long anybodys(const struct menu *m, int dishes) { return bill(m, dishes); }
long our_keys(int n) { return keys(&inn, n); }
long their_keys(const struct inn *i, int n) { return keys(i, n); }
void dearer(int by) { daily[0].prices[1] += by; inn.menu.prices[2] += by; inn.keys[0] -= by; }
