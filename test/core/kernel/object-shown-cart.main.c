/* object-shown-cart.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int load(void *, void *, int), pass(void *, int);
int tie(const char *p, long n) { return p[0] + n; }
int main(void) { long bale[2] = { 0 }; void *cart[2] = { bale, 0 }; return load(cart, bale, 3) + pass(cart, 4); }
