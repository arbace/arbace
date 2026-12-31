/* object-const-p-hard.c's harness: it prints every answer, a line each, with who gave it, the question's name and 0 or 1; a list ends where a question has no name. Then the seats and the lamps are used once.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct answer { const char *question; int yes; };
extern const struct answer board[], programme[], usher_at_the_door[];
struct answer *usher_shows_seats(struct answer *), *usher_shows_ways(struct answer *), *usher_shows_luck(struct answer *), *usher_shows_titles(struct answer *);
struct answer *till_on_seats(struct answer *), *till_on_ways(struct answer *), *till_on_luck(struct answer *), *till_on_titles(struct answer *);
const struct answer *notice(void);
void dim_the_lights(int);
int take_a_seat(int);
static struct answer slip[128];
static void say(const char *who, const struct answer *a)
{
	for (; a->question; a++) printf("%s: %s %d\n", who, a->question, a->yes);
}
int main(void)
{
	struct answer *end;
	say("board", board);
	say("programme", programme);
	say("usher_at_the_door", usher_at_the_door);
	end = usher_shows_seats(slip);
	end = usher_shows_ways(end);
	end = usher_shows_luck(end);
	end = usher_shows_titles(end);
	end->question = 0;
	say("usher_inside", slip);
	end = till_on_seats(slip);
	end = till_on_ways(end);
	end = till_on_luck(end);
	end = till_on_titles(end);
	end->question = 0;
	say("till", slip);
	say("notice", notice());
	dim_the_lights(5);
	printf("seats taken: %d", take_a_seat(2));
	printf(" %d\n", take_a_seat(2));
	return 0;
}
