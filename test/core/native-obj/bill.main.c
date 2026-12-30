/* Our own writing. */
#include <stdio.h>
struct sum { int net, tax, all; }; struct bill { int no; struct sum goods, post; int due; }; void plain(int), nested(int), whole(int), asked(int), rows(int), which(int), again(int);
int rate(const struct bill *b) { return b->no * b->goods.net; } int stamp(int n) { printf("stamp %d\n", n); return n; }
void hand(const struct bill *b) { printf("%d: %d %d %d, %d %d %d: %d\n", b->no, b->goods.net, b->goods.tax, b->goods.all, b->post.net, b->post.tax, b->post.all, b->due); }
int main(void) { plain(50); nested(7); whole(3); asked(4); rows(9); which(8); which(2); again(11); return 0; }
