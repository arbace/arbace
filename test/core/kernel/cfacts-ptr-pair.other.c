// The second unit (cfacts-ptr-pair.c).
struct pair { int a, b; };
int shared, *kept;
int read_shared(const int *p), by_pointer(int *p), member(const struct pair *p), sum(const int *w, int n), maybe(const int *m);
int load(const int *p) { return *p; }                                         //: load.p ref
int pointed(int *p) { return *p; }                                            //: pointed.p ref
int later(int *r) { *r = 4; return 0; }                                       //: later.r out
int stores(int *s) { kept = s; return *s; }                                   //: stores.s - stored
int twice(int *d, const int *s) { *d = *s; return 0; }                        //: twice.d ref-mut borrow two-names, twice.s ref borrow two-names
int length(const int *v, int n) { return v[n - 1]; }                          //: length.v slice
static int own(int *q) { return *q + 1; }                                     //: own.q - address-taken
int gone(int *g) { return g[-1]; }                                            //: gone.g - before-start
int other(void) {
  int (*f)(int *) = by_pointer, (*h)(int *) = own, t = 1;
  struct pair k = {1, 2};
  return f(&t) + h(&t) + read_shared(&shared) + member(&k) + sum(0, 0) + maybe(0);
}
