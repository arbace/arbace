// a bit-field of 40 bits read through an arrow is computed at its own width, as through a dot: gcc's N-bit type wraps at 40
struct s { unsigned long long b : 40; }; struct o { struct s *in; };
static unsigned long long dot(struct s v) { return (v.b * v.b) >> 1; }
static unsigned long long star(struct s *p) { return ((*p).b * (*p).b) >> 1; }
static unsigned long long arrow(struct s *p) { return (p->b * p->b) >> 1; }
static unsigned long long chain(struct o *p) { return (p->in->b + p->in->b) >> 1; }
static unsigned long long divided(struct s *p) { p->b /= 3; return p->b; }
static unsigned long long wide(struct s *p, unsigned long long k) { p->b += k; return p->b * k; }
int main(void) { struct s v = { (1ull << 40) - 1 }, w = { 9 }; struct o o = { &v };
  return !(dot(v) == 0 && star(&v) == 0 && arrow(&v) == 0 && chain(&o) == ((1ull << 40) - 2) >> 1 && divided(&w) == 3 && wide(&w, 2) == 10); }
