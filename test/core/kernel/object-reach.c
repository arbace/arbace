/* kspeed-1226 (doc/core/SPEC.md §15.40): an object's text read without what the object cannot hold (arbace.kernel.c2r.reach): 23 of its 33
   items, each kept for a reason of its own, each left out by one too. Its harness prints what the kept ones do. Arbace's own, EPL-1.0. */
/* c2r-reached: 23 */
/* c2r-mutant: reach-tags */
/* c2r-mutant: reach-assert */
typedef unsigned int word;
typedef unsigned long wide;                                                  /* left out: nothing names it */
enum unused { FIRST, SECOND };                                               /* left out */
enum limits { LOW = 2, HIGH = 40 };                                          /* kept by an enumerator */
struct holder { struct node *first; wide spare; };                           /* left out, though it declares the tag node first */
_Static_assert(sizeof(struct holder) == 16, "a layout nothing kept uses");   /* left out with it */
static int length(struct node *n, int (*more)(struct node *));               /* the tag's next place is a parameter list */
static int longest(struct node *n);                                          /* left out with its definition */
struct node { struct node *next; word value; };
_Static_assert(sizeof(struct node) == 16, "a layout the object uses");       /* kept */
static inline word unused_sum(struct holder *h) { return h->first ? h->first->value : 0; }   /* left out */
static inline int any(struct node *n) { return n != 0; }
static int length(struct node *n, int (*more)(struct node *)) { int k = 0; while (more(n)) { k++; n = n->next; } return k; }
static int longest(struct node *n) { return length(n, any) + (int)unused_sum(0); }           /* left out */
static int twice(int n) { return 2 * n; }
static int thrice(int n) { return 3 * n; }
static int (*const table[2])(int) = { twice, thrice };
static int (*pick(int which))(int) { return table[which & 1]; }              /* kept: its name stands in parentheses */
static int never(int n) { return n - 1; }                                    /* left out */
static int spare_cell = 5, *spare_cell_at = &spare_cell;                     /* kept, though nothing names it: two declarators are on no list */
extern int absent(int);                                                      /* left out */
int total, calls;
int apply(int which, int n) { calls++; total += n; return pick(which)(n < HIGH ? n : LOW); }
int three(void) { struct node c = { 0, 3 }, b = { &c, 2 }, a = { &b, 1 }; return length(&a, any); }
static __attribute__((used)) int hidden_step(int n) { return n + 100; }      /* named by an asm template alone, so `used` */
asm(".pushsection .text\n.globl reach_entry\n.type reach_entry, @function\nreach_entry:\n\tjmp hidden_step\n.popsection");
int plain(int n) { return n ^ 1; }
extern int other_plain(int n) __attribute__((alias("plain")));               /* an alias: a declaration, and a symbol of the object */
static word seen(void);
static word (seen)(void) { return 77u; }
static __attribute__((used)) word (*const seen_at)(void) = seen;
word look(void) { return seen_at(); }
typedef word after_all;                                                      /* left out */
