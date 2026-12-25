/* ci-run verdict: exit 0. GNU ld's __start_SEC and __stop_SEC of a section whose name is a C identifier bound its objects, laid out
   one after another in the link's order, each at its alignment (c-words-1224, adfca's section-items.c, section-struct.c,
   section-weak.c, section-local-static.c, section-start.c and section-fn.c: gcc 15.2's answers "a b end", 12, "1 0", "1 4", "3 2",
   "3 1"; ci's range was empty, both bounds at 0). Pointers to functions, ints, aligned structures, a static in a function, weak bounds
   (a section of none: 0), and a function in a section between its bounds. An alias of an object in a section is the object in its
   block (adfca's s10: ci's alias was the object's place before the block, 128), and a section named only on an earlier declaration
   is the definition's (adfca's s2: ci's object was in none, 256). Checks itself. gcc -O0's answer, which ci follows: gcc -O2 answers
   3 here, since it drops or reorders the static objects of inits and cmds. */
int printf (const char *, ...);
typedef void (*fn) (void);
static int calls;
static void a (void) { calls = calls * 10 + 1; }
static void b (void) { calls = calls * 10 + 2; }
static fn p_a __attribute__ ((used, section ("inits"))) = a;
static fn p_b __attribute__ ((used, section ("inits"))) = b;
extern fn __start_inits[], __stop_inits[];
struct cmd { const char *n; int v; };
static const struct cmd c1 __attribute__ ((section ("cmds"), used, aligned (8))) = { "x", 1 };
static const struct cmd c2 __attribute__ ((section ("cmds"), used, aligned (8))) = { "y", 2 };
extern const struct cmd __start_cmds, __stop_cmds;
__attribute__ ((section ("mysec"), used)) static int i1 = 1;
__attribute__ ((section ("mysec"), used)) static int i2 = 2;
extern int __start_mysec[], __stop_mysec[];
__attribute__ ((section ("w1"), used)) static int w = 1;
extern int __start_w1[] __attribute__ ((weak)), __stop_w1[] __attribute__ ((weak)), __start_none[] __attribute__ ((weak));
__attribute__ ((section ("mytext"))) int g (void) { return 3; }
extern char __start_mytext[], __stop_mytext[];
__attribute__ ((section ("al"), used)) int first = 1;
extern int fa __attribute__ ((alias ("first")));
extern int __start_al[] __attribute__ ((weak));
extern int later __attribute__ ((section ("ext")));
int later = 9;
extern int __start_ext[] __attribute__ ((weak)), __stop_ext[] __attribute__ ((weak));
int main (void)
{
  int bad = 0;
  for (fn *p = __start_inits; p != __stop_inits; p++) (*p) ();
  if (calls != 12) bad |= 1;
  int s = 0;
  for (const struct cmd *p = &__start_cmds; p < &__stop_cmds; p++) s = s * 10 + p->v;
  if (s != 12) bad |= 2;
  s = 0;
  for (int *p = __start_mysec; p < __stop_mysec; p++) s += *p;
  if (s != 3 || __stop_mysec - __start_mysec != 2) bad |= 4;
  if (__stop_w1 - __start_w1 != 1 || __start_none != 0) bad |= 8;
  static int k __attribute__ ((section ("ls"))) = 4;
  extern int __start_ls[], __stop_ls[];
  if (__stop_ls - __start_ls != 1 || *__start_ls != 4 || k != 4) bad |= 16;
  if (g () != 3 || !((char *) g >= __start_mytext && (char *) g < __stop_mytext)) bad |= 32;
  if (w + i1 + i2 != 4) bad |= 64;
  fa = 10;
  if (first != 10 || !__start_al || __start_al[0] != 10) bad |= 128;
  if (__stop_ext - __start_ext != 1 || !__start_ext || __start_ext[0] != 9) bad |= 256;
  if (bad) printf ("sections: %d\n", bad);
  return bad != 0; /* 256 is past an exit status */
}
