/* Values that gcc passes in x87's or a vector's registers and rustc, given c2r's Rust type of them, in general ones or in memory: a long double, a
   vector, a structure of one. Each road to another unit is refused by name, as object-by-value-apart.c's are by the same rule (passed-apart, doc/core/SPEC.md
   §15.67); a static function called by its name is printed. Arbace's own, EPL-1.0. */
/* c2r-refused: the function whole, a long double by value that gcc passes as x87's */
/* c2r-refused: the function gives, a long double by value */
/* c2r-refused: the function turned, a complex value by value that gcc passes as x87's */
/* c2r-refused: the function lane, a vector by value that gcc passes in registers of sse and sseup, rustc in registers of int and int */
/* c2r-refused: the function short_lane, a vector by value that gcc passes in registers of sse, rustc in registers of int */
/* c2r-refused: the function doubles, a vector by value that gcc passes in registers of sse and sseup, rustc in registers of sse and sse */
/* c2r-refused: the function in_one, a struct by value that gcc passes in registers of sse and sseup */
/* c2r-refused: the function boxed, a struct by value that gcc passes as x87's */
/* c2r-refused: a call of theirs, a vector by value */
/* c2r-refused: a call through a pointer, a vector by value */
/* c2r-refused: the address of the function own_lane, a vector by value */
/* c2r-printed: own its_caller own_lane */
/* c2r-mutant: by-class */
typedef int four __attribute__((__vector_size__(16)));
typedef double doubles_t __attribute__((__vector_size__(16)));
struct held { four v; };
struct crate_of { long double x; };
typedef int two __attribute__((__vector_size__(8)));
extern four theirs(four v);
static int own(long double x, four v) { return (int)x + v[1]; }
int its_caller(int n) { four v = { 0, n }; return own(n, v); }
int whole(long double x) { return (int)x; }
long double gives(int x) { return x; }
_Complex long double turned(int x) { return x; }
int lane(four v) { return v[1]; }
int in_one(struct held h) { return h.v[1]; }
int boxed(struct crate_of b) { return (int)b.x; }
int short_lane(two v) { return v[1]; }
int doubles(doubles_t v, double x) { return (int)(v[1] * x); }
static int own_lane(four v) { return v[2]; }
void *address(void) { return (void *)own_lane; }
int calls(int x) { four v = { x, 2 }; return theirs(v)[0]; }
int through(four (*f)(four), int x) { four v = { x, 2 }; return f(v)[0]; }
