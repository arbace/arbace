/* Beside object-bytes-lent.c. */
typedef unsigned long size;
int printf(const char *, ...);
static char yard[64];
void *pier(size n) { return n > 64 ? 0 : yard; }
void told(int who, long all, long part) { printf("%d %ld %ld\n", who, all, part); }
void whistle(void) { }
void board(void *t) { (void)t; }
void moved(size, int), strolled(size, int), kept(size), lent(size), gone_ashore(size);
int main(void) { moved(20, 3); strolled(20, 5); kept(30); lent(40); gone_ashore(50); return 0; }
