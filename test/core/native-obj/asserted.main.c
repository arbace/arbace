/* Our own writing. */
#include <stdio.h>
int no_return(int), an_if(int), a_loop(int), a_return(int), a_goto(int), unreachable(int), a_continue(int), a_break(int), a_loop_for_ever(int), an_expression(int), a_part(int), an_arm(int), a_switch(int), an_else(int), a_size(int), by_a_local(int), by_a_function(int), in_a_chain(int), by_its_own(int);
int main(void) { printf("%d %d %d %d\n", no_return(1), an_if(1), a_loop(2), a_return(3)); printf("%d %d %d %d\n", a_goto(2), unreachable(3), a_continue(4), a_break(4)); printf("%d %d %d %d\n", a_loop_for_ever(2), an_expression(3), a_part(4), an_arm(5)); printf("%d %d %d\n", a_switch(2), an_else(3), a_size(4)); printf("%d %d %d %d\n", by_a_local(3), by_a_function(4), in_a_chain(5), by_its_own(6)); return 0; }
