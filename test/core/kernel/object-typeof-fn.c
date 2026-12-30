/* functions declared without a parameter list, by a typeof or a typedef's name (doc/core/SPEC.md §15.38): the C shim holds the declaration as
   written where a function of its own names one, and the function that declaration's type names; and a function the Rust holds that a type at
   file scope names, an array's size by one the constant's branch never calls. Judged against gcc's object of this file,
   linked with object-typeof-fn.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: by_rust */
/* c2r-mutant: shim-typeof-fn */
/* c2r-mutant: shim-type-fn */
int plain(int a, long b);
extern __typeof__(plain) twin;
extern __typeof__(twin) triplet;
typedef int say_t(const char *s);
extern say_t length;
extern __typeof__(plain) unnamed, valued;

/* called where the number is no constant alone */
static inline __attribute__((const)) int log_of(unsigned n) { int r = -1; while (n) { n >>= 1; r++; } return r; }
#define LOG(n) (__builtin_constant_p(n) ? 31 - __builtin_clz(n) : log_of(n))
struct room { int at[LOG(64)]; };
int room(unsigned n) { return (int)sizeof(struct room) + LOG(n); }

int by_rust(int x) { return twin(x, 3L) + length("abc"); }

/* the shim's: x87's register is none of Rust's */
int by_shim(int x)
{
	double d = x;
	__asm__("fchs" : "+t" (d));
	return triplet(x, 2) + length("ab") + (int)d;
}
/* named by its address alone, a statement expression's value: this one's statement alone is the shim's */
int by_value(int x)
{
	double d = x;
	__asm__("fchs" : "+t" (d));
	return ({ (&valued); })(x, 1) + (int)d;
}

struct calls { __typeof__(&plain) act; say_t *say; };
static struct calls calls = { twin, length };
int through(int x) { return calls.act(x, 4) * 10 + calls.say("q"); }
