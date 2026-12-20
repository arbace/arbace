/* { dg-do compile } */
/* { dg-options "-std=gnu23" } */
/* Queue 838 (after-tag 59): C23 6.7.7.3p2 (C11 6.7.6.2p2), a constraint: an identifier of variably modified type has no
   linkage and block or function prototype scope, an object of static or thread storage duration no variable length array
   type. gcc 15.2's c-decl.cc: grokdeclarator's "variably modified 'x' at file scope" (an object, a typedef, a member),
   "object with variably modified type must have no linkage" (a block-scope extern), finish_decl's "storage size of 'x'
   isn't constant" (a block-scope static or thread-local object of variable size). The accepted lines: automatic VLAs, a
   block-scope static pointer to a VLA, a parameter's VLA. A block-scope extern VLA (gcc: the linkage error and, likely,
   finish_decl's too) and a file-scope size gcc folds (a pedwarn) are left to static-vla-ok-run.c and the report. fconst
   holds at -O0 alone: c-fold.cc folds a const variable's value only when optimizing (or in an initializer). */
int n = 3;
const int c = 3;
static int fs[n];			/* { dg-error "variably modified .fs. at file scope" } */
int fp[n];				/* { dg-error "variably modified .fp. at file scope" } */
_Thread_local int ft[n];		/* { dg-error "variably modified .ft. at file scope" } */
thread_local int ft23[n];		/* { dg-error "variably modified .ft23. at file scope" } */
extern int fe[n];			/* { dg-error "variably modified .fe. at file scope" } */
int (*fptr)[n];				/* { dg-error "variably modified .fptr. at file scope" } */
static int fconst[c];			/* { dg-error "variably modified .fconst. at file scope" } */
typedef int ft_t[n];			/* { dg-error "variably modified .ft_t. at file scope" } */
struct fm { int m[n]; };		/* { dg-error "variably modified .m. at file scope" } */
void proto (int k, int a[static k], int (*p)[k]);

int
main (void)
{
  int k = 3;
  static int bs[k];			/* { dg-error "storage size of .bs. isn.t constant" } */
  static int b2[2][k];			/* { dg-error "storage size of .b2. isn.t constant" } */
  static _Thread_local int bt[k];	/* { dg-error "storage size of .bt. isn.t constant" } */
  static thread_local int bt23[k];	/* { dg-error "storage size of .bt23. isn.t constant" } */
  extern int (*bep)[k];			/* { dg-error "must have no linkage" } */
  typedef int bt_t[k];
  static bt_t btd;			/* { dg-error "storage size of .btd. isn.t constant" } */
  struct bm { int m[k]; };
  static struct bm bsm;			/* { dg-error "storage size of .bsm. isn.t constant" } */
  int v[k];
  static typeof (v) bty;		/* { dg-error "storage size of .bty. isn.t constant" } */
  static int (*bp)[k];
  int auto_vla[k];
  bt_t auto_td;
  struct bm auto_sm;
  bp = &auto_vla;
  return (*bp)[0] + auto_td[0] + auto_sm.m[0] + v[0];
}

/* A size of a type not integral: grokdeclarator's "size of array 'x' has non-integer type", its size 1, not a VLA, so no
   "variably modified" after it (gcc.dg/pr93573-2.c's dg-bogus). */
int fnonint[100.0];			/* { dg-error "has non-integer type" } */
void
nonint (void)
{
  static int bnonint[1.5];		/* { dg-error "has non-integer type" } */
}
