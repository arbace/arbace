/* The short list (doc/core/SPEC.md §15.40; arbace.kernel.c2r.reach's forms): an item of each form nothing names, left out, and beside it
   one a step off the form, which the object needs or which is kept for what it holds beside; each mutant loosens one form or one rule. Its
   harness prints what the kept ones do. Arbace's own, EPL-1.0. */
/* c2r-reached: 18 */
/* c2r-mutant: reach-tag */
/* c2r-mutant: reach-typedef */
/* c2r-mutant: reach-prototype */
/* c2r-mutant: reach-function */
/* c2r-mutant: reach-extern */
/* c2r-mutant: reach-static */
/* c2r-mutant: reach-attributes */
/* c2r-mutant: reach-label */
/* c2r-mutant: reach-pragma */
/* a tag alone */
struct gone_a { int a; };
struct gone_b;
enum { GONE_C, GONE_D = 4 };
union __attribute__((packed)) gone_e { int a; char b; };
struct pair { int a, b; } first_pair;                                        /* an object too */
enum side { LEFT = 3, RIGHT } side_now;
/* a typedef of one name */
typedef unsigned long gone_f;
typedef const struct gone_a *gone_g[4];
typedef int (*gone_h)(int);
typedef int gone_i(int);
typedef struct { int a; } gone_j;
typedef int whole, *part;                                                    /* two names, the first in use */
whole whole_of(whole x) { return x * 2; }
/* a prototype */
int gone_k(int);
extern __attribute__((noreturn, format(printf, 1, 2))) void gone_l(const char *, ...);
static inline const struct gone_a *gone_m(void);
unsigned long int gone_n(int (*)(int), const int n[const 2]);
int counted, gone_o(int);                                                    /* the first an object */
/* a static function's definition */
static int gone_p(int x) { return x; }
static __inline__ __attribute__((__always_inline__)) struct gone_a *gone_q(void) { return 0; }
__attribute__((section(".text.gone"))) static void gone_r(void) { }
int add_one(int x) { return x + 1; }                                         /* no static */
/* an extern object */
extern int gone_s;
extern const char gone_t[];
extern int (*gone_u)(int);
int settled;                                                                 /* no extern */
int settled_too[3];
/* a static object */
static int gone_v;
static const int gone_w[2] = { 1, 2 };
static int (*gone_x)(int) = add_one;
static int nearly[2];
static int other[1], (nearly[2]) = { 5, 6 };                                 /* two, the second's name in parentheses */
int near_end(void) { return nearly[1]; }
/* an attribute that is on no list, a label, a pragma */
int plain(int x) { return x ^ 1; }
extern int plain_too(int) __attribute__((alias("plain")));
static __attribute__((used)) int kept_step(int x) { return x + 100; }
extern int labelled(int) __asm__("labelled_elsewhere");                      /* kept, though nothing names it */
struct opened { char c;
#pragma pack(1)
	int i; };
struct tight { char c; int i; };
#pragma pack()
int tight_size(void) { return sizeof(struct tight); }
