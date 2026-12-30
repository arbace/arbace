/* An assignment whose value changes a local that its place reads (doc/c/SPEC.md §13.3): gcc takes the value first, a block, a comma, a choice or a call's
   arguments, then the place, so the thing goes on the new shelf. C leaves the order open. Arbace's own, EPL-1.0. */
/* c2r-mutant: store-mark */
struct box { int size, count[6]; };
extern int shelf[8]; extern struct box boxes[4]; extern int weigh(int);
int by_block(int at) { shelf[at] = ({ at = 2; 9; }); return at; }
int by_pointer(int to) { int *p = shelf, *q = shelf + to; *p = ({ p = q; 11; }); return p == q; }
int next_to(int at) { shelf[at + 1] = weigh(3) + ({ at = 4; 9; }); return at; }
int in_box(int at) { struct box *b = boxes; b->count[at] = ({ at++; b++; 7; }); return at; }
void whole(int at) { struct box mine = { 5, { 1, 2 } }; boxes[at] = ({ at = 3; mine; }); }
int by_comma(int at) { shelf[at] = (at = 6, 13); return at; }
int by_choice(int at) { shelf[at] = weigh(at) ? ({ at = 7; 15; }) : 17; return at; }
int by_argument(int at) { shelf[at] = weigh(({ at = 1; 19; })); return at; }
int converted(int at) { shelf[at] = (char)({ at = 0; 300L; }); return at; }
int twice(int at) { shelf[at + 1] = shelf[at] = ({ at = 2; 21; }); return at; }
int its_own(int at) { struct box mine = { 1, { 0, 0, 0, 0, 0, 0 } }; mine.count[mine.size] = ({ mine.size = at; 23; }); return mine.count[1] * 100 + mine.count[4]; }
/* a chain through a pointer: what is stored to is not the pointer */
void ends(int *row, int n) { row[0] = row[n / 2] = row[n - 1] = 27; }
/* these the text's order gives as well: another local, one the value reads only, an update */
int apart(int at) { int n = 1; shelf[at] = ({ n = 5; 25; }); return n; }
int only_read(int at) { shelf[at] = ({ int twice = at * 2; twice + 1; }); return at; }
int added(int at) { shelf[at] += ({ at = 3; 2; }); return at; }
