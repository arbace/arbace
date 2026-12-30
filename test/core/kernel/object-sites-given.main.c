/* object-sites-given.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
/* the crate is told its mass first, and then what stands on it */
struct crate { int mass; char mark[16]; char port[6]; int seal; };
static int calls;
void seen(void *p) { struct crate *c = p; if (!calls++) { c->mass = 3; c->port[0] = 'p'; return; } for (int i = 0; i < 16; i++) c->mass += c->mark[i]; printf("%.16s %c\n", c->mark, c->port[0]); }
int fits_own(void);
int main(void) { printf("%d\n", fits_own()); return 0; }
