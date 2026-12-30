/* The harness of object-sites-handed-two.c, which is never printed whole. Arbace's own, EPL-1.0. */
struct barn { unsigned doors; int hands; };
int look(struct barn *b) { return b->doors & 1; }
int stow_enough(struct barn *), stow_few(struct barn *);
void spills(void) { }
int main(void) { struct barn b = { 2, 3 }; return stow_enough(&b) + stow_few(&b); }
