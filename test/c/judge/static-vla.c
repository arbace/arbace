/* { dg-do compile } */
/* { dg-options "-std=gnu23" } */
/* Queue 838 (after-tag 59): C23 6.7.7.3p2 (C11 6.7.6.2p2), a constraint: an identifier of variably modified type has no
   linkage and block or function prototype scope, an object of static or thread storage duration no variable length array
   type. gcc 15.2's c-decl.cc: grokdeclarator's "variably modified 'x' at file scope" (an object, a typedef, a member, a
   function's return type), its size then 1, so a later use of the declaration is no error; "object with variably modified
   type must have no linkage" (a block-scope extern), and finish_decl's "storage size of 'x' isn't constant" beside it when
   its size is not constant; "non-nested function with variably modified type" (a block-scope function declaration);
   finish_decl's "storage size of 'x' isn't constant" (a block-scope static of variable size); "function-scope 'x'
   implicitly auto and declared '_Thread_local'" (after-tag 140). The accepted lines: automatic VLAs, a block-scope static
   pointer to a VLA, a parameter's VLA, a size gcc folds (the offsetof idiom: at file scope gcc's pedwarn alone, a warning
   here; static-vla-pedantic.c has it under -pedantic-errors). fconst holds at -O0 alone: c-fold.cc folds a const
   variable's value only when optimizing (or in an initializer). Every line's messages are pinned by c.judge-test. */
int n = 3;
const int c = 3;
struct S { char a[4]; int b; struct { short x[3]; } in; };
static int fs[n];			/* { dg-error "variably modified .fs. at file scope" } */
int fp[n];				/* { dg-error "variably modified .fp. at file scope" } */
_Thread_local int ft[n];		/* { dg-error "variably modified .ft. at file scope" } */
thread_local int ft23[n];		/* { dg-error "variably modified .ft23. at file scope" } */
extern int fe[n];			/* { dg-error "variably modified .fe. at file scope" } */
int (*fptr)[n];				/* { dg-error "variably modified .fptr. at file scope" } */
static int fconst[c];			/* { dg-error "variably modified .fconst. at file scope" } */
typedef int ft_t[n];			/* { dg-error "variably modified .ft_t. at file scope" } */
ft_t fg;
ft_t *fgp;
struct fm { int m[n]; };		/* { dg-error "variably modified .m. at file scope" } */
struct fm fmo;
static struct fm fms;
struct fo { struct { int z[n]; } in; };	/* { dg-error "variably modified .z. at file scope" } */
int fi[n] = { 0 };			/* { dg-error "variably modified .fi. at file scope" } */
int (*fr (void))[n];			/* { dg-error "variably modified .fr. at file scope" } */
int (*fd (void))[n] { return 0; }	/* { dg-error "variably modified .fd. at file scope" } */
void proto (int k, int a[static k], int (*p)[k]);
static char off1[(char *) &((struct S *) 0)->b - (char *) 0];
typedef char off2_t[(unsigned long) &((struct S *) 8)->b];
struct fo2 { char w[(unsigned long) &((struct S *) 0)->in.x[2]]; };
int fnonint[100.0];			/* { dg-error "size of array .fnonint. has non-integer type" } */

int
main (void)
{
  int k = 3;
  static int bs[k];			/* { dg-error "storage size of .bs. isn.t constant" } */
  static int b2[2][k];			/* { dg-error "storage size of .b2. isn.t constant" } */
  static _Thread_local int bt[k];	/* { dg-error "storage size of .bt. isn.t constant" } */
  static thread_local int bt23[k];	/* { dg-error "storage size of .bt23. isn.t constant" } */
  extern int (*bep)[k];			/* { dg-error "must have no linkage" } */
  extern int be[k];			/* { dg-error "must have no linkage" } */ /* { dg-error "storage size of .be. isn.t constant" } */
  _Thread_local int btl[k];		/* { dg-error "function-scope .btl. implicitly auto and declared ._Thread_local." } */
  thread_local int btl2;		/* { dg-error "function-scope .btl2. implicitly auto and declared ._Thread_local." } */
  int (*bf (void))[k];			/* { dg-error "non-nested function with variably modified type" } */
  extern int (*bf2 (void))[k];		/* { dg-error "non-nested function with variably modified type" } */
  typedef int bt_t[k];
  static bt_t btd;			/* { dg-error "storage size of .btd. isn.t constant" } */
  struct bm { int m[k]; };
  static struct bm bsm;			/* { dg-error "storage size of .bsm. isn.t constant" } */
  int v[k];
  static typeof (v) bty;		/* { dg-error "storage size of .bty. isn.t constant" } */
  static int bnonint[1.5];		/* { dg-error "size of array .bnonint. has non-integer type" } */
  unsigned long un = sizeof (int[1.5]);	/* { dg-error "size of unnamed array has non-integer type" } */
  static int (*bp)[k];
  int auto_vla[k];
  bt_t auto_td;
  struct bm auto_sm;
  char auto_off[(char *) &((struct S *) 0)->b - (char *) 0];
  bp = &auto_vla;
  return (*bp)[0] + auto_td[0] + auto_sm.m[0] + v[0] + auto_off[0] + (int) un + btl[0] + btl2 + bt[0];
}
