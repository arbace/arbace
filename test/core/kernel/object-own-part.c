/* own-part (doc/core/SPEC.md §15.20, item 13): the constructor's and destructor's attributes stand on a prototype alone, their
   definitions have none and nothing names them; what is dropped beside them (gone, gone_too) leaves no trace. Judged by
   core-kernel c2r-objects-judge against gcc's object of this file, linked with object-own-part.main.c. Arbace's own, EPL-1.0. */
/* c2r-no-text: gone */
/* c2r-mutant: own-part-proto */
extern void trace(int);
static int count;
static void on_start(void) __attribute__((constructor));
static void on_start(void) { count += 5; }
static void on_end(void) __attribute__((destructor));
static void on_end(void) { trace(count); }
static int gone_too(int x) { return x + 1; }
static inline int gone(int x) { return gone_too(x); }
int counted(int n) { return count += n; }
