/* kernel-btf-read-1226: what the first files did not ask (doc/core/BTF.md). */
struct s { int a; }; typedef int T; typedef const T cT; typedef const struct s cs;
/* a result has no qualifiers, and no typedef that brings one */
const int r1(int z) { return z; } cT r2(void) { return 1; } cs r3(void) { cs x = { 1 }; return x; } const T r4(void) { return 1; } int *const r5(void) { return 0; }
struct ops { const short (*op)(void); int *volatile (*oq)(void); } ops_of;
/* a definition without a prototype has the parameters it says: none */
int none() { return 0; } int (*any)();
/* a pointer to an array: of const elements, by its typedef, and by one under a qualifier */
typedef int A3[3]; typedef const int C3[3]; typedef const A3 CA;
struct arrays { const int (*r)[2]; volatile int (*t)[2][3]; A3 *q; const A3 *p; C3 *c; const C3 *d; volatile C3 *e; CA *f; CA g; } arrays_of; CA ca = { 1 };
/* 64 bits and signed, though no value is below zero */
enum wide : long { W = 1 } wide_of; enum uwide : unsigned long { U = 1 } uwide_of;
/* an object whose value ends in a brace, kept though unused, takes what it spells; a compound literal's array */
struct in1 { int a; }; struct holder { void *p; }; static struct holder unused = { (struct in1 *)4 };
struct in2 { int a; }; struct holder used = { .p = (struct in2 *)4 };
struct in3 { int a; }; union in4 { int a; }; void *list[2] = { (struct in3 []){ { 1 } }, (union in4 *[]){ 0 } }; int last;
struct in5 { int a; }; void *lit = &(struct in5){ 1 };
/* the per-CPU sections: one without a size, one the link puts with the others */
#define PC(X) __attribute__((section(".data..percpu" X)))
PC("") int pc_a; PC("") struct { } pc_empty; PC("..read_mostly") long pc_b;
/* objects that look like a function's declaration: a pointer to one whose result is a typedef's, and a value that calls */
struct in6 { int a; }; static T (*unused_fp)(struct in6 *); struct in7 { int a; }; static struct in7 *unused_call = __builtin_choose_expr(1, (void *)0, 0);
/* a function called that is defined in other words than it was declared: the definition's */
typedef struct in6 decl_word; static inline int twice(decl_word *); int r6(struct in6 *p) { return twice(p); } static inline int twice(struct in6 *p) { return p->a; }
/* a function that has the name of an attribute refused is a function */
int btf_decl_tag(int a) { return a; }
/* the qualifiers in the brackets of a parameter are its pointer's */
void r7(int n, unsigned char xy[static const 2], int *const q, const int z[const], int (*fp)(int w[const 3])) { }
