/* Our own writing (knative-1226): a bill that is added up while it is written: each value of the list reads members of the same variable stored before it. Written behind its type's name the
 * list is stored into the variable all the same, member by member in the members' order, at every level and through a comma and a conditional; only an assignment takes the old values.
 * nobj-mutant: literal-copied
 */
struct sum { int net, tax, all; }; struct bill { int no; struct sum goods, post; int due; };
extern int rate(const struct bill *); extern void hand(const struct bill *); extern int stamp(int);
void plain(int n) { struct sum s = (struct sum){ .net = n, .tax = s.net / 5, .all = s.net + s.tax }; hand(&(struct bill){ .goods = s }); }
void nested(int n) { struct bill b = { .no = n, .goods = (struct sum){ b.no * 10, b.goods.net / 5, b.goods.net + b.goods.tax }, .post = (struct sum){ .net = b.goods.all, .all = b.post.net + 1 }, .due = b.post.all }; hand(&b); }
void whole(int n) { struct bill b = (struct bill){ .due = b.goods.all + 1, .goods = (struct sum){ .all = b.no + 1 }, .no = n }; hand(&b); }
void asked(int n) { struct bill b = (struct bill){ .no = n, .goods.net = 100, .due = rate(&b) }; hand(&b); }
void rows(int n) { struct bill b[2] = { (struct bill){ .no = n, .due = b[0].no + 1 }, (struct bill){ .no = b[0].due, .due = b[1].no + 1 } }; hand(b); hand(b + 1); }
void which(int n) { struct bill b = n > 5 ? (struct bill){ .no = n, .due = b.no + 1 } : (stamp(n), (struct bill){ .no = 2 * n, .due = b.no + 2 }); hand(&b); }
void again(int n) { struct bill b = { 1, { 2, 3, 4 }, { 5, 6, 7 }, n }; b = (struct bill){ b.due, { b.no, b.goods.net }, b.goods, b.post.all }; hand(&b); }
