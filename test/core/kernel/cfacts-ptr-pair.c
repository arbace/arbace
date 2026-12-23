// The first of two units of one program (cfacts-ptr-pair.other.c the second; test/core/cfacts.ae raises them together): what a unit
// alone cannot answer. A call may stand in the other unit, and so may a definition, an address taken, or a write. (Each unit numbers its own
// struct pair, so the two are other types to the analysis: a refusal C would not need.)
struct pair { int a, b; };
extern int shared, *kept;
int load(const int *p), pointed(int *p), later(int *r), stores(int *s), twice(int *d, const int *s), length(const int *v, int n), gone(int *p);
int read_shared(const int *p) { shared = 3; return *p; }                      //: read_shared.p ref borrow named-by-callee
int by_pointer(int *p) { return *p; }                                         //: by_pointer.p - address-taken
int member(const struct pair *p) { return p->b; }                             //: member.p - source other-type
static int own(const int *p) { return *p; }                                   //: own.p ref
int sum(const int *w, int n) { int s = 0; for (int i = 0; i < n; i++) s += w[i]; return s; } //: sum.w slice null len n
int maybe(const int *m) { return m ? *m : 0; }                                //: maybe.m ref null
int other(void);
int main(void) {
  int x = 1, y = 2, z = 3, v[3] = {1, 2, 3};
  x += load(&x) + pointed(&y) + later(&x) + stores(&z) + own(&x) + length(v, 3) + sum(v, 3) + maybe(&x) + gone(&z);
  twice(&x, &x);
  return other() + x > 0 ? 0 : 1;
}
