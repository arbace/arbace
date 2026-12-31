/* object-sites-asked-back.c's harness (gcc refuses the unit). Arbace's own, EPL-1.0. */
struct gauge { int mark; volatile int now; };
int tide(const struct gauge *), berth(int);
void moor(int), unsaid(void);
int *lent(void);
void unsaid(void) { }
int main(void) { struct gauge g = { 2, 9 }; moor(*lent() + 4); return tide(&g) + berth(3); }
