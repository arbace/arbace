/* CR8's mixed program as one core program (doc/core/SPEC.md §20.12, queue 798): its C side, a flat world built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into cross.nodes, raised into the flat unit of cross.core; its Scheme side, cross.scm (si's core
   forms), dumped by si's dumper into cross.dump and lowered by CR7 (arbace.kernel.scheme) into the managed unit of cross.core.
   The two sides call each other through the boundary unit cross: Scheme calls these functions through its imports, C calls
   Scheme through its two exports. Handles cross both ways: an own handle of C's accumulator held by Scheme and lent back to C,
   a borrow of it lent by C to Scheme, a borrow of a Scheme procedure lent to C. A non-local exit crossing the boundary is
   refused (a Scheme escape through C's frames, a C longjmp through Scheme's frames, a re-entry into C's frames). */

typedef unsigned long size_t;
typedef long jmp_buf[8];

int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);

/* the world's allocator: a bump arena; free a no-op */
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

/* the exports, answered by the Scheme procedures of their names */
extern long scm_apply1(long proc, long x); /* (fn [(borrow "proc") s64] [s64]) */
extern long scm_report(long acc);          /* (fn [(borrow "acc")] [s64]) */

/* the flat resource acc (16 bytes): a running total and the count of additions */
struct acc { long total; long count; };

/* an acc made by C, its ownership handed to the caller: (fn [s64] [(own "acc")]) */
struct acc *c_acc_new(long start)
{
    struct acc *a = malloc(sizeof *a);
    if (!a) return 0;
    a->total = start;
    a->count = 0;
    return a;
}

/* the acc's :drop */
void c_acc_free(struct acc *a) { a->total = -1; free(a); }

long c_acc_add(struct acc *a, long x)
{
    a->total += x;
    a->count++;
    return a->total;
}

/* called back by Scheme inside scm_report, the C thread already held */
long c_acc_total(struct acc *a) { return a->total; }

/* C lends its acc to Scheme for one call: Scheme reports on it */
long c_acc_report(struct acc *a) { return scm_report((long)a) * 10 + a->count; }

/* a borrow of a Scheme procedure, called back for 1..n */
long c_map_sum(long proc, long n)
{
    long s = 0;
    for (long i = 1; i <= n; i++) s += scm_apply1(proc, i);
    return s;
}

/* setjmp around a callback: a longjmp from c_bail, called by the callback, would cross Scheme's frames */
static jmp_buf jb;

long c_try(long proc, long x)
{
    if (setjmp(jb)) return -1;
    return scm_apply1(proc, x);
}

long c_bail(long v)
{
    longjmp(jb, (int)v);
    return 0;
}

/* setjmp and longjmp within one call: no frame of Scheme's between them */
static jmp_buf local;

long c_jump_local(long v)
{
    volatile long n = 0;
    if (setjmp(local)) return n * 100 + v;
    n = 7;
    longjmp(local, 1);
    return 0;
}

/* the control: a Scheme procedure's handle sent back to Scheme as an acc's address (a handle crossing the wrong way) */
long c_report_wrong(long proc) { return scm_report(proc); }

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
