/* The bytes behind an operand that holds a statement expression of more than one expression, or reads a volatile object (doc/core/SPEC.md §15.56): to gcc
   it has an effect, so the size is unknown, and a check beside a write is not made. A macro that finds a structure by one of its members
   is written so. c2r saw stores and calls alone and said the part's size, a check that could stop a program gcc's object lets run. A statement
   expression of one expression is that expression. Judged with object-bytes-statement.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-statement */
#define PART(p) ((long)__builtin_object_size(p, 1))
struct link { struct link *next; };
struct item { long key; struct link link; char text[6]; short rest; };
#define ITEM(l) ({ char *at = (char *)(l); (struct item *)(at - __builtin_offsetof(struct item, link)); })
volatile int turn;
struct item only;

void answers(long *a, struct link *l, struct item *p, int k)
{
	a[0] = PART(ITEM(l)->text); a[1] = PART(({ __typeof__(p) q = p; q; })->text); a[2] = PART(({ (void)k; p; })->text);
	a[3] = PART(p[({ int z = k; z; })].text); a[4] = PART(p[turn].text); a[5] = PART(({ int unused; p; })->text);
	a[6] = PART(({ p; })->text); a[7] = PART((0, p)->text); a[8] = PART(({ ; p; })->text); a[9] = PART(p[k].text); a[10] = PART(({ ({ p; }); })->text);
}
/* (read through a pointer: an index of the array itself has Rust's check, which gcc's object has not) */
int fill(struct link *l, int n) { char *to = ITEM(l)->text; long have = PART(ITEM(l)->text); if (have != -1 && have < n) return -1; __builtin_memset(ITEM(l)->text, 7, n); return to[n - 1]; }
