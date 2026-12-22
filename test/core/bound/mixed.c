/* The mixed program of CR8's proof (doc/core/SPEC.md §20.8): its C side, a flat world built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into mixed.nodes, raised into the flat unit of mixed.core; its Scheme side, the bound.side
   unit of mixed.core, run by si's runtime. The Scheme side calls these functions through the boundary unit's imports, and C
   calls back into Scheme through its one export, scm_apply1, the procedure a borrow handle of the resource "proc". */

typedef unsigned long size_t;

/* the world's allocator: a bump arena, free a no-op (CopyIn's copies and the strings come and go per call) */
static unsigned char arena[1 << 16];
static size_t used;

void *malloc(size_t n)
{
    size_t a = (used + 15) & ~(size_t)15;
    if (a + n > sizeof arena) return 0;
    used = a + n;
    return arena + a;
}

void free(void *p) { (void)p; }

/* the export: a Scheme procedure applied to one integer (bound.export scm_apply1) */
extern long scm_apply1(long proc, long x);

/* pinned bytes: the managed array itself, no copy */
long c_sum_bytes(const unsigned char *p, long n)
{
    long s = 0;
    for (long i = 0; i < n; i++) s += p[i];
    return s;
}

/* bytes: a copy for the call; Adler-32 */
unsigned c_adler(const unsigned char *p, long n)
{
    unsigned a = 1, b = 0;
    for (long i = 0; i < n; i++) { a = (a + p[i]) % 65521u; b = (b + a) % 65521u; }
    return (b << 16) | a;
}

/* a borrow handle of a Scheme procedure, called back for 1..n; kept, which the boundary does not allow past the call */
static long kept;

long c_map_sum(long proc, long n)
{
    long s = 0;
    kept = proc;
    for (long i = 1; i <= n; i++) s += scm_apply1(proc, i);
    return s;
}

/* the control: the kept borrow used after the call that lent it returned */
long c_use_kept(long x) { return scm_apply1(kept, x); }

/* a string in (its WTF-8 bytes and length), a cstring out: ASCII letters upper-cased */
static char buf[256];

const char *c_upcase(const char *s, long n)
{
    long i = 0;
    for (; i < n && i < 255; i++) {
        char c = s[i];
        buf[i] = (c >= 'a' && c <= 'z') ? (char)(c - 32) : c;
    }
    buf[i] = 0;
    return buf;
}

/* a cstring out: UTF-8 (k = 0), or a lone surrogate U+D800 in WTF-8 (k = 1), which a world of scalar values refuses */
const char *c_greeting(long k)
{
    return k == 1 ? "lone \xed\xa0\x80 here" : "gr\xc3\xbc\xc3\x9f dich, Scheme";
}

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
