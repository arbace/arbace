/* object-table-left.c's harness: each answer and the slips after it. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int slips;
struct gear;
int first_teeth(void), second_teeth(void), through(void), size_of(int), lever(int), counted(void), unknown(int), walk(int, int), same(const struct gear *), state(void), of_row(int), rows(int);
const struct gear *third(void);
static void say(const char *what, int got) { printf("%s %d slips %d\n", what, got, slips); slips = 0; }
int main(void)
{
	say("first", first_teeth()); say("second", second_teeth()); say("through", through()); say("size", size_of(1)); say("size", size_of(0));
	say("lever", lever(2)); say("state", state()); say("counted", counted()); say("state", state());
	say("unknown", unknown(0)); say("unknown", unknown(1)); say("walk", walk(2, 1)); say("walk", walk(1, 2)); say("same", same(third())); say("state", state());
	say("of_row", of_row(7)); say("rows", rows(3));
	return 0;
}
