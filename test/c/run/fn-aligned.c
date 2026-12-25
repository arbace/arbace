/* ci-run verdict: exit 0. GNU's aligned(N) on a function places it at a multiple of N (gcc 15.2: DECL_ALIGN, the section's
   alignment): ci numbered functions one after another, each 16 bytes after the last (go/arbace/ci's crt.Text + 16 * ID), so g1 % 256
   was 240 and g3 % 1024 272 (c-words-1224, adfca's align-fn.c and align-fn-ptr.c: gcc's answers 0 0 256 and 0 64). The alignment
   from a declaration before the definition, from a typedef'd declaration, the largest of several, and a function of none beside
   them; one from a declaration after the definition, a function's and an object's (mutant CI_WORDS_MUTANT=alignlate); one from a
   block's extern declaration (c-words-roads-2-1224, abf570's la.c: gcc raises the object to 1024, ci kept 64; mutant alignblock), which
   __alignof__ of the name says too (c-vla-anon-1225), in the blocks around it as well (c-vla-anon-2-1225).
   Checks itself. */
int printf (const char *, ...);
typedef int F (void);
__attribute__ ((aligned (256))) int g1 (void) { return 1; }
int g2 (void) { return 2; }
__attribute__ ((aligned (1024))) int g3 (void) { return 3; }
__attribute__ ((aligned (64))) F g4;
int g4 (void) { return 4; }
__attribute__ ((aligned (32))) int g5 (void);
__attribute__ ((aligned (128))) int g5 (void);
int g5 (void) { return 5; }
static __attribute__ ((aligned (512))) int g6 (void) { return 6; }
int g7 (void) { return 7; }
extern __typeof (g7) g7 __attribute__ ((aligned (2048)));
char c1 = 1, late = 2;
extern char late __attribute__ ((aligned (64)));
char pb = 1;
int ob = 3;
extern int ob __attribute__ ((aligned (64)));
static int useb (void) { extern int ob __attribute__ ((aligned (1024))); return ob; }
extern int oc;
static int inner (void) { extern int oc; { extern int oc __attribute__ ((aligned (128))); } return __alignof__ (oc); }
int oc;
int main (void)
{
  int bad = 0;
  if ((unsigned long) g1 % 256) bad |= 1;
  if ((unsigned long) g3 % 1024) bad |= 2;
  if ((unsigned long) g4 % 64) bad |= 4;
  if ((unsigned long) g5 % 128) bad |= 8;
  if ((unsigned long) g6 % 512) bad |= 16;
  if (__alignof__ (g1) != 256 || __alignof__ (g4) != 64 || __alignof__ (g5) != 128) bad |= 32;
  if (g1 () + g2 () + g3 () + g4 () + g5 () + g6 () != 21) bad |= 64;
  if ((unsigned long) g7 % 2048 || __alignof__ (g7) != 2048 || g7 () != 7) bad |= 128;
  if ((unsigned long) &late % 64 || c1 + late != 3) bad |= 128;
  if ((unsigned long) &ob % 1024 || __alignof__ (ob) != 1024 || useb () + pb != 4) bad |= 128;
  if (inner () != 128 || __alignof__ (oc) != 128 || oc) bad |= 128;
  if (bad) printf ("fn-aligned: %d\n", bad);
  return bad;
}
