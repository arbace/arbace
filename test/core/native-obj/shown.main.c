/* Our own writing: shown.c's other side. */
#include <stdio.h>
#define F(n, k) int n(int x) { return x * k; }
F(before_header, 2) F(from_header, 3) F(kept_header, 5) F(seen_first, 7) F(help_hidden, 11) F(in_block, 13) F(blocked, 17) F(open_block, 19) F(very_last, 23)
int counter_header = 1, plain_far = 2, far_hidden = 3, far_open = 4, far_shown = 5, attr_first = 6; extern int mine_hidden, common_hidden; extern const int table_hidden[3];
int here_first(int), open_here(int), inside(int), outside(int), block(int), after_body(int), last(int), read_first(void);
int main(void) { printf("%d %d %d %d %d %d %d %d %d %d %d\n", here_first(1), open_here(1), inside(1), outside(1), block(1), after_body(1), last(1), read_first(), mine_hidden, common_hidden, table_hidden[2]); return 0; }
