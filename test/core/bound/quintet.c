/* CR8 between managed worlds (doc/core/SPEC.md §36.25): the flat world of the program quintet, C, built without musl (CI_NO_MUSL=1
   bin/ci nodes) into quintet.nodes, raised into the flat unit of quintet.core. Haskell calls c_twice, c_scale, c_sum and c_u64;
   C calls Haskell back through the exports hs_inc and hs_u64, which Haskell answers. */

/* the export, answered by Haskell: (fn [s64] [s64]) */
extern long hs_inc(long x);

/* the world's allocator, what the boundary copies bytes into: a bump arena; free a no-op */
static unsigned char arena[1 << 12];
static unsigned long used;

void *malloc(unsigned long n)
{
    unsigned long a = (used + 15) & ~15ul;
    if (a + n > sizeof arena) return 0;
    used = a + n;
    return arena + a;
}

void free(void *p) { (void)p; }

/* hs_inc twice: (fn [s64] [s64]) */
long c_twice(long x)
{
    return hs_inc(hs_inc(x));
}

/* k * x + 0.5: (fn [s64 f64] [f64]) */
double c_scale(long k, double x)
{
    return (double) k * x + 0.5;
}

/* the sum of n bytes: (fn [bytes] [s64]) */
long c_sum(const unsigned char *p, long n)
{
    long s = 0;
    while (n > 0) { s += *p; p++; n--; }
    return s;
}

/* the other export, on unsigned words: (fn [u64] [u64]) */
extern unsigned long hs_u64(unsigned long x);

/* hs_u64's result shifted right by k: (fn [u64 s64] [u64]) */
unsigned long c_u64(unsigned long x, long k)
{
    return hs_u64(x) >> k;
}

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
