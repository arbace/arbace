/* Weak definitions of objects (doc/core/SPEC.md §15.79): a default another unit replaces, for the uses here too; a const one stands in read-only memory.
   (gcc folds a const one of an initializer that it can read, though another may replace it: none replaced here has one.) Judged against gcc's object of this file, linked with object-weak-default.main.c, which replaces some. Arbace's own, EPL-1.0. */
/* c2r-text: pub static c2r_weak_idle */
/* c2r-text: pub static c2r_weak_limit */
/* c2r-text: ".set idle, idle.c2r_weak" */
/* c2r-text: ".set brand, hue.c2r_weak" */
/* c2r-mutant: weak-obj */
/* c2r-mutant: weak-section */
struct hooks { int (*run)(int); long tag; };
#define WEAK __attribute__((__weak__))

/* const, of no initializer: kept here, and replaced */
WEAK const struct hooks idle;
WEAK const struct hooks busy;
const struct hooks *which(int k) { return k == 0 ? &idle : k == 1 ? &busy : 0; }
int call(const struct hooks *h, int v) { return h->run ? h->run(v) : -v; }
long tags(void) { return idle.tag * 10 + busy.tag; }

/* a value of no initializer, which the compiler may not take for zero */
WEAK const int limit = 12;
WEAK const int depth;
int over(int v) { return v > limit; }
int levels(void) { return depth * 100 + limit; }

/* written here, and its address in other objects */
WEAK int count = 5;
WEAK long table[4] = { 1, 2, 3, 4 };
int bump(int n) { count += n; return count++; }
long at(int i) { table[i & 3] <<= 1; return table[i & 3]; }
static int *const counter = &count;
long *cursor = table + 1;
long through(void) { return *counter * 1000 + *cursor; }

/* a string's pointer; one aligned, declared before with no size */
WEAK const char *title = "plain";
char initial(void) { return title[0]; }
extern WEAK const unsigned char mask[];
int early(int i) { return mask[i]; }
const unsigned char mask[3] __attribute__((__aligned__(32))) = { 7, 8, 9 };
int even(void) { return ((unsigned long)mask & 31) == 0; }

/* another name of one is the definition here */
WEAK int hue = 40;
extern int brand __attribute__((__alias__("hue")));
int shades(void) { return hue * 100 + brand; }
