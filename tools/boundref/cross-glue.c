/* The C half of the glue of the independent reference of test/core/bound/cross (tools/boundref/run; doc/core/SPEC.md §20.12,
   CR8-M7 (c)). cross.c declares its two exports extern and leaves them to whoever links it; Chez cannot give a shared object's
   undefined symbol an address, so they are defined here, each calling through a pointer Chez sets to a foreign-callable of its
   own. Nothing else: no check, no refusal. */

static long (*apply1)(long, long);
static long (*report)(long);

void glue_exports(void *a, void *r)
{
    apply1 = (long (*)(long, long))a;
    report = (long (*)(long))r;
}

long scm_apply1(long proc, long x) { return apply1(proc, x); }
long scm_report(long acc) { return report(acc); }
