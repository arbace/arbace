/* A pointer less a number less another value, without parentheses (doc/core/SPEC.md §62), in an object: `p - 1 - q` was p + 1 - q.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-ptr-chain.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: ptr-chain */
struct rec { int n; short s[3]; };
extern char room[];
char *end(char *);
long left(char *p) { return end(p) - 1 - p; }
long before(char *p) { return p - 1 - room; }
long run(char *p, char *q, unsigned n) { return p - n - q; }
long recs(struct rec *p, struct rec *q) { return p - 2 - q; }
char *moved(char *p, char *q) { return p - 1 - (q - p); }
long four(char *p, char *q) { return p - 1 - 2 - q; }
long mixed(char *p, char *q) { return p - 1 - q - 2; }
int below(char *p, char *q) { return p - 1 - 1 < q; }
unsigned char at(unsigned char *p) { return *(p - 1 - 2); }
long bytes(void *p, void *q) { return p - 4 - q; }
