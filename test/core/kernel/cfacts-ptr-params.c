// The pointer parameters of arbace.kernel.cfacts/pointer-params (doc/core/SPEC.md §15.7.1), read by test/core/cfacts.ae as a whole
// program. After each function's mark the answer for each: FUNCTION.PARAMETER SHAPE [null] [len PARAMETER[=]] [borrow CAUSE], or - CAUSE [DETAIL].
#include <stdarg.h>
#include <stddef.h>
struct pair { int a; int b; int row[4]; };
struct node { struct node *next; int v; };
struct tail { int n; int more[]; };
struct unknown;
struct __attribute__((packed)) tight { char c; int i; };
extern int unseen(int *);
extern int elsewhere[];
static int shared_word, table[8], slots[2], *kept;
static const int fixed = 3;

static int load(const int *p) { return *p; }                                  //: load.p ref
static void bump(int *p) { *p += 1; }                                         //: bump.p ref-mut
static void give(int *p, int v) { *p = v; }                                   //: give.p out
static void give_maybe(int *p, int v) { if (v) *p = v; }                      //: give_maybe.p ref-mut
static void give_late(int *p, int v) { if (v) return; *p = v; }               //: give_late.p ref-mut
static int idle(int *p) { return 1; }                                         //: idle.p unused
static int first_b(const struct pair *q) { return q->b; }                     //: first_b.q ref
static void set_a(struct pair *q) { q->a = 1; q->row[2] = 2; }                //: set_a.q ref-mut
static int maybe(const int *p) { return p ? *p : 0; }                         //: maybe.p ref null
static int sum(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }  //: sum.p slice len n
static void fill(int *p, unsigned n) { for (unsigned i = 0; i <= n; ++i) p[i] = 0; }                 //: fill.p slice-mut len n=
static int third(const int *p) { return p[2]; }                               //: third.p slice
static int nth(const int *p, int i) { return p[i]; }                          //: nth.p slice
static int text(const char *s) { return s[0] + s[1]; }                        //: text.s slice
static int sum_of(const int *p, int k) { return sum(p, k) + load(p); }        //: sum_of.p slice len k
static int grown(int *p, int n) { for (int i = 0; i < n; i++) { p[i] = 1; i++; } return 0; }         //: grown.p slice-mut

// parameters only passed on, around a cycle of calls too: what the callees need (CompCert's bisect.c, dbisect and sturm)
static int sturm(int n, const int c[], const int b[]) { int q = 0; for (int i = 0; i < n; i++) q += c[i] - b[i]; return q; }  //: sturm.c slice len n, sturm.b slice len n
static int bisect(const int *c, const int *b, int n, int depth);
static int halve(const int *c, const int *b, int n, int depth) { return depth ? bisect(c, b, n, depth - 1) : 0; }  //: halve.c slice len n, halve.b slice len n
static int bisect(const int *c, const int *b, int n, int depth) { return sturm(n, c, b) + halve(c, b, n, depth); }  //: bisect.c slice len n, bisect.b slice len n

// a pointer kept, or read as something else
static void keep(int *p) { kept = p; }                                        //: keep.p - stored
static int *back(int *p) { return p; }                                        //: back.p - returned
static int walk(const struct node *n) { int s = 0; while (n) { s += n->v; n = n->next; } return s; } //: walk.n - reassigned
static int cast(int *p) { return *(char *)p; }                                //: cast.p - retyped
static long number(int *p) { return (long)p; }                                //: number.p - to-integer
static int local(int *p) { int *r = p; return *r; }                           //: local.p - copied
static int less(int *p, int *q) { return p < q; }                             //: less.p - compared, less.q - compared
static long apart(int *p, int *q) { return p - q; }                           //: apart.p - difference, apart.q - difference
static int own(int *p) { int **pp = &p; return **pp; }                        //: own.p - own-address
static int pick(int *p, int c) { return *(c ? p : &table[7]); }               //: pick.p - joined
static int out_of(int *p) { return unseen(p); }                               //: out_of.p - passed-out unseen
static int tailed(struct tail *t) { return t->more[1]; }                      //: tailed.t - flexible
static int alive(volatile int *p) { return *p; }                              //: alive.p - volatile
static int blind(void *p) { return p != 0; }                                  //: blind.p - void-target
static int by_fn(int (*f)(int *)) { return f != 0; }                          //: by_fn.f - function-pointer
static int hidden(struct unknown *p) { return p != 0; }                       //: hidden.p - incomplete-target
static int row_sum(int n, int (*p)[n]) { return (*p)[0]; }                    //: row_sum.p - variable-size
static int through(int *p, int (*f)(int *)) { return f(p); }                  //: through.p - pass-indirect, through.f - function-pointer
static void zero(int *p) { __builtin_memset(p, 0, sizeof *p); }               //: zero.p - pass-builtin __builtin_memset
static int down(int *p) { return cast(p); }                                   //: down.p - passed-to cast

// the callers
static int with_nested(int *p) { int in(void) { return *p; } return in(); }   //: with_nested.p - nested-functions
static int old(p) int *p; { return *p; }                                      //: old.p - unprototyped
__attribute__((weak)) int soft(int *p) { return *p; }                         //: soft.p - symbol-attribute
int called(int *p) { return *p; }                                             //: called.p ref
int abs(int *p) { return *p; }                                                //: abs.p - library-name
static int pointed(int *p) { return *p; }                                     //: pointed.p - address-taken
static int many(int *p, ...) { return *p; }                                   //: many.p - variadic
static void undo(int *p) { *p = 0; }                                          //: undo.p - call-unseen
// the attribute or the symbol's name stands on another declaration than the definition: before it, after it, in a block, on a type's name
int soft_before(int *p) __attribute__((weak));
int soft_before(int *p) { return *p; }                                        //: soft_before.p - symbol-attribute
int soft_after(int *p) { return *p; }                                         //: soft_after.p - symbol-attribute
int soft_after(int *p) __attribute__((weak));
int soft_block(int *p) { return *p; }                                         //: soft_block.p - symbol-attribute
static int in_block(void) { extern int soft_block(int *p) __attribute__((weak)); int v = 1; return soft_block(&v); }
typedef int taker(int *);
extern taker soft_type __attribute__((weak));
int soft_type(int *p) { return *p; }                                          //: soft_type.p - symbol-attribute
int renamed(int *p) __asm__("another_name");
int renamed(int *p) { return *p; }                                            //: renamed.p - symbol-attribute
int by_symbol(int *p) { return *p; }                                          //: by_symbol.p - call-unseen
int other_name(void *p) __asm__("by_symbol");
int hard_before(int *p) __attribute__((noinline));
int hard_before(int *p) { return *p; }                                        //: hard_before.p ref
// a consumer the analysis does not follow
static int next_int(va_list *l) { return va_arg(*l, int); }                    //: next_int.l - other
static int first_int(int n, ...) { va_list l; va_start(l, n); int r = next_int(&l); va_end(l); return r; }
static int in_asm(int *p) { return *p; }                                      //: in_asm.p - call-unseen
__asm__(".globl in_asm_user\nin_asm_user: jmp in_asm\n");
// a call in a sizeof's type stands where the unit shows no call operation: an unseen call site
static int sized(int *p) { return *p; }                                       //: sized.p - call-unseen
static int asks(int *p) { return (int)sizeof(int[sized(p)]); }                //: asks.p - use-unseen
static int asks_cast(int *p) { return (int)sizeof(*(int (*)[*p])0); }         //: asks_cast.p - use-unseen

// what a call gives
static int from_heap(int *p) { return *p; }                                   //: from_heap.p - source loaded
static int from_open(int *p, int i) { return p[i]; }                          //: from_open.p - length-unknown
static int from_row(int *p, int i) { return p[i]; }                           //: from_row.p - row-of-array
static int from_end(int *p, int c) { if (c) return *p; return 0; }            //: from_end.p - past-end
static int from_mid(int *p) { return *p; }                                    //: from_mid.p ref
static int behind(int *p, int i) { return p[i]; }                             //: behind.p - may-go-back
static int ahead(int *p, unsigned i) { return p[i]; }                         //: ahead.p slice
static int before(int *p) { return p[-1]; }                                   //: before.p - before-start
static int from_tight(int *p) { return *p; }                                  //: from_tight.p - misaligned
static void on_fixed(int *p) { if (shared_word) *p = 1; }                     //: on_fixed.p - constant-object

static int inner(int *p) { return *p; }                                       //: inner.p - from-parameter
static int outer(int *p) { kept = p; return inner(p); }                       //: outer.p - stored

// two names of one object: Go's pointer stands, Rust's borrow does not
static void copy(int *d, const int *s) { *d = *s; }                           //: copy.d ref-mut borrow two-names, copy.s ref borrow two-names
// every obstacle, not the first alone (:obstacles): one call's kept object and another's two names; what a parameter is passed to
static void twin(int *d, const int *s) { *d = *s + 1; }                       //: twin.d ref-mut borrow address-kept also two-names, twin.s ref borrow two-names
static void over(int *d, const int *s) { twin(d, s); }                        //: over.d ref-mut borrow passed-to, over.s ref borrow passed-to
static void across(int *d, const int *s) { copy(d, s); }                      //: across.d ref-mut borrow passed-to, across.s ref borrow passed-to
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }             //: swap.a ref-mut, swap.b ref-mut
static int both(const int *a, const int *b) { return *a + *b; }               //: both.a ref, both.b ref
static int beside(int *p) { shared_word = 2; return *p; }                     //: beside.p ref borrow named-by-callee
static int beside_deep(int *p) { return beside(&slots[0]) + *p; }             //: beside_deep.p ref borrow named-by-callee
static int reads(const int *p) { return *p + shared_word; }                   //: reads.p ref
static int of_kept(int *p) { return *p; }                                     //: of_kept.p ref borrow address-kept

int main(int argc, char **argv) {                                               //: main.argv - main
  // x, y, a, q and k are given to parameters of a shape alone, so no address of theirs is kept; the others' is
  int x = 1, y = 2, a[4] = {1, 2, 3, 4}, m[2][3] = {{0}};
  int held = 5, u = 1, b[4] = {0};
  struct pair q = {0}; struct node n = {0}; struct tail t = {0}; struct tight k = {0};
  int z __attribute__((cleanup(undo))) = 0;
  int (*fp)(int *) = pointed;
  bump(&x); give(&y, x); give_maybe(&y, x); give_late(&y, x); set_a(&q); keep(&held);
  x += load(&x) + load(&q.a) + idle(kept) + first_b(&q) + maybe(&x) + maybe(0) + sum(a, 4) + sum(q.row, 4) + sum(a + 1, 3);
  x += bisect(a, q.row, 4, 2);
  fill(a, 3u); x += third(a) + nth(a, 1) + text("ab") + sum_of(a, 4) + grown(a, 4) + called(&x);
  u += *back(&u) + walk(&n) + cast(&u) + (int)number(&u) + local(&u) + less(b, b + 1) + (int)apart(b, b + 1) + own(&u) + pick(&u, 0);
  u += out_of(&u) + tailed(&t) + alive(&u) + blind(&u) + down(&u) + abs(&u) + fp(&u) + many(&u, 1) + first_int(1, 2) + in_asm(&u);
  u += soft_before(&u) + soft_after(&u) + in_block() + soft_type(&u) + renamed(&u) + by_symbol(&u) + other_name(&u) + hard_before(&x) + asks(&u) + asks_cast(&u);
  u += from_heap(kept) + from_open(elsewhere, 1) + from_row(m[1], 1) + from_end(b + u, 0) + from_mid(a + 2) + behind(b + 2, -1) + ahead(a + 2, 1u);
  u += before(b + 1) + from_tight(&k.i); on_fixed((int *)&fixed);
  copy(&x, &x); swap(&q.a, &q.b); twin(&held, &y); twin(&x, &x); over(&x, &y); across(&x, &y);
  x += both(&x, &x) + beside(&shared_word) + beside_deep(&shared_word) + reads(&shared_word) + of_kept(&held);
  u += by_fn(pointed) + hidden(0) + row_sum(4, &b) + through(&u, pointed) + with_nested(&u) + old(&u) + soft(&u) + outer(&u); zero(&u);
  return x + z;
}
