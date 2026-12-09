/* GNU C as Linux's gcc -E output has it (kernel-demo K1): an empty member declaration, an enum's attributes after its
   braces, a qualified anonymous member, and line markers. */
/* { dg-do compile } */
/* { dg-options "-std=gnu11" } */

/* DEFINE_LOCK_GUARD_0's expansion: a lone `;` among the members, which gcc takes (pedantically warning) */
typedef struct { void *lock; ; } class_lock_t;
struct only_semicolons { ; ; int x; };

/* arch/x86/include/asm/cpuid/types.h's packed enum: the attribute after `}` is the declaration's, printed after the tag's body */
enum packed_e {
  PE_A = 1,
  PE_B

} __attribute__((__packed__));
_Static_assert (sizeof (enum packed_e) == 1, "packed");

# 1 "include/linux/compiler.h" 1
static inline int one (void) { return 1; }
# 21 "gnu_kernel_constructs.c" 2

/* include/linux/mm.h's struct vm_fault: an anonymous member with a qualifier (C11's anonymous structures, 6.7.2.1) */
struct qualified_anon {
  const struct {
    int *p;
    unsigned long a;
  };
  volatile union { int i; long l; };
  int flags;
};

int
use (class_lock_t *t, struct only_semicolons *s, struct qualified_anon *q)
{
  return (t->lock != 0) + s->x + one () + q->flags + *q->p + (int) q->a + q->i;
}

/* fs/readdir.c's scoped user access: __auto_type as a for's declaration (gcc's c_parser_for_statement takes declaration
   specifiers there) */
int
sum_auto (int n)
{
  int s = 0;
  for (__auto_type i = 0; i < n; i++)
    s += i;
  for (__auto_type const j = &s; j; )
    return *j;
  return s;
}
