/* GNU C as a preprocessed kernel has it: an empty member declaration, an enum's attributes after its braces, a qualified anonymous
   member, and line markers. */
/* { dg-do compile } */
/* { dg-options "-std=gnu11" } */

/* a record without a tag: one member, and behind it a declaration of nothing */
typedef struct {
  long ticket; ;
} turnstile;
struct only_semicolons { ; ; int x; };

/* a packed enum: the attribute after `}` is the declaration's, printed after the tag's body */
enum packed_e {
  PE_A = 1,
  PE_B

} __attribute__((__packed__));
_Static_assert (sizeof (enum packed_e) == 1, "packed");

# 1 "other/one.h" 1
static inline int one (void) { return 1; }
# 23 "gnu_kernel_constructs.c" 2

/* an anonymous member with a qualifier (C11's anonymous structures, 6.7.2.1) */
struct qualified_anon {
  const struct {
    int *p;
    unsigned long a;
  };
  volatile union { int i; long l; };
  int flags;
};

int
use (turnstile *t, struct only_semicolons *s, struct qualified_anon *q)
{
  return (t->ticket != 0) + s->x + one () + q->flags + *q->p + (int) q->a + q->i;
}

/* __auto_type as a for's declaration (gcc's c_parser_for_statement takes declaration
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
