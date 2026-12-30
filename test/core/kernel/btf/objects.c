/* kbtf-1226: per-CPU objects, casts, clones of functions (doc/core/BTF.md). */
typedef long long s64_t; typedef struct { int counter; } at_t; typedef const int cit;
long long rd(void *p) { return *(const volatile s64_t *)p + ((const at_t *)p)->counter + *(volatile cit *)p; }
#define pcp __attribute__((section(".data..percpu")))
pcp int pc_g; static pcp struct pc { long a; char b; } pc_s; extern pcp int pc_e; pcp short pc_h[3];
long pcs(void) { return pc_s.a + pc_e; }
struct dead_ret { int a; }; static inline struct dead_ret *never(struct dead_ret *p) { return p; }
extern int sw(int); struct in_sw { int q; };
int k(int n) { switch (n) { case 1: { struct in_sw s = { n }; return sw(s.q); } default: ; } return 0; }
static __attribute__((noinline)) int cprop(int a, int b) { return a * b + sw(a); }
int callc(int a) { return cprop(a, 3) + cprop(a + 1, 3); }
static __attribute__((noinline)) int sraf(struct in_sw *p) { return sw(p->q); }
int calls(int a) { struct in_sw s = { a }; return sraf(&s); }
extern const short declared[]; const short declared[2] = { 1, 2 };
