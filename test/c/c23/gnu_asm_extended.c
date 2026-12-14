/* GNU C: extended asm with its sections and qualifiers (SPEC §7.9, kernel-demo K1). */
/* { dg-do compile { target x86_64-*-* } } */
/* { dg-options "-std=gnu11" } */

__asm__ (".pushsection .text\n"
         ".globl file_scope_fn\n"
         "file_scope_fn: ret\n"
         ".popsection");

static inline unsigned long
read_gs (void)
{
  unsigned long v;
  asm volatile ("movq %%gs:%c1, %0" : "=r" (v) : "i" (16));
  return v;
}

static inline void
barrier (void)
{
  __asm__ __volatile__ ("" : : : "memory");
}

int
add (int a, int b)
{
  int r;
  __asm__ ("addl %[y], %[x]\n\t"
           "movl %[x], %0"
           : "=&r" (r), [x] "+r" (a)
           : [y] "rm" (b)
           : "cc");
  barrier ();
  return r;
}

int
test_bit (const unsigned long *p, long n)
{
  asm goto ("btq %1, %0\n\tjc %l2" : : "m" (*p), "r" (n) : "cc", "memory" : yes);
  return 0;
yes:
  return 1;
}

int
out_goto (int x)
{
  int y;
  asm goto ("movl %1, %0\n\ttestl %0, %0\n\tjz %l[zero]" : "=r" (y) : "r" (x) : : zero);
  return y;
zero:
  return -1;
}

void
inl (void)
{
  asm inline volatile ("nop" ::: "memory");
  __asm__ __volatile__ __inline__ ("nop");
  asm ("nop" :);
  asm ("nop" : :);
  asm volatile ("# 100%%" ::);
}

unsigned long
use (void)
{
  return read_gs ();
}
