/* GNU C as Linux's gcc -E output has it (kernel-demo K1): an empty member declaration, an enum's attributes after its
   braces, and line markers. */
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

int
use (class_lock_t *t, struct only_semicolons *s)
{
  return (t->lock != 0) + s->x + one ();
}
