/* ci-run verdict: exit 0. The alignment an object has from its size (c-align16-1224): the x86-64 psABI's 16 bytes for a static or an automatic
   array of 16 bytes or more (3.1.2), and gcc's for static arrays, structures and unions (32 for 32 bytes or more, 16, 8:
   ix86_data_alignment) and for automatic structures and unions (16: ix86_local_alignment). A string literal of 31 bytes or more, its NUL
   counted, stands at 8 (ix86_constant_alignment), and a va_list at its type's 8, though it has 24 bytes. ci placed each at its type's alignment, so
   an array of characters after one character stood at an odd address. A declaration's own aligned puts a static object's out of force. A
   pool that takes its blocks from a static array gives as many as with gcc. Checks itself; its mutants CI_ALIGN_MUTANT=room, string
   and va-list. */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#define LOW(x, n) ((uintptr_t) (x) & ((n) - 1))
struct s24 { char c[24]; };
struct s40 { char c[40]; };
union u33 { char c[33]; short s; };
static int bad;
#define CHECK(what, p, n) \
  do { if (LOW (p, n)) { bad = 1; printf ("%s: %u of %u\n", what, (unsigned) LOW (p, n), (unsigned) (n)); } } while (0)
static char c1 = 1;
static char arena[100];
static char c2 = 2;
char filled[17] = "x";
char c3 = 3;
struct s24 st24;
char c4 = 4;
static struct s40 st40 = { "y" };
char c5 = 5;
union u33 un;
char c6;
const char text[] = "a text of more than thirty-two bytes";
char c7;
static float vec[4];
static char c8 = 8;
static char eight[9];
static char c9 = 9;
static char own[64] __attribute__ ((aligned (2)));
static char c10 = 10;
static _Thread_local char tl1 = 1, tls[40];
static char *lit = (char[33]) { 1 };

/* literals, a short one between two: a shared section packs them */
static const char *l1 = "a", *l31 = "a literal of thirty characters", *l2 = "bc", *l40 = "a literal of thirty-nine characters, all";
static const wchar_t *w1 = L"w", *w8 = L"seven w", *w2 = L"ww", *w9 = L"eight ws";

/* a pool: its blocks 16-aligned, whatever the array's own address */
static void *take (size_t n)
{
  static size_t used;
  uintptr_t at = ((uintptr_t) arena + used + 15) & ~(uintptr_t) 15;
  if (at + n > (uintptr_t) arena + sizeof arena) return NULL;
  used = at + n - (uintptr_t) arena;
  return (void *) at;
}

static void automatic (int depth)
{
  char k1 = 1, a[16], k2 = 2;
  struct s24 s;
  char k3 = 3;
  float v[5];
  union u33 u;
  char vla[depth + 17];
  static char k4 = 4, in[50];
  memset (a, k1, sizeof a);
  memset (&s, k2, sizeof s);
  memset (v, 0, sizeof v);
  memset (vla, k3, sizeof vla);
  u.s = 5;
  CHECK ("automatic array", a, 16);
  CHECK ("automatic structure", &s, 16);
  CHECK ("automatic floats", v, 16);
  CHECK ("automatic union", &u, 16);
  CHECK ("variable length array", vla, 16);
  CHECK ("static of a block", in, 32);
  CHECK ("compound literal", (&(struct s40) { "z" }), 16);
  if (k4 != 4 || a[15] != 1 || s.c[23] != 2 || vla[depth + 16] != 3 || u.s != 5) bad = 1;
  if (depth) automatic (depth - 1);
}

/* two va_lists side by side in the frame: 24 bytes apart at 8, 32 at 16 */
static int lists (int n, ...)
{
  va_list ap, bp;
  int r;
  va_start (ap, n);
  va_copy (bp, ap);
  r = va_arg (ap, int) + va_arg (bp, int);
  if (((uintptr_t) &ap > (uintptr_t) &bp ? (uintptr_t) &ap - (uintptr_t) &bp : (uintptr_t) &bp - (uintptr_t) &ap) != 24)
    { bad = 1; printf ("a va_list's room is not 24\n"); }
  va_end (bp);
  va_end (ap);
  return r;
}

int main (void)
{
  int blocks = 0;
  CHECK ("arena", arena, 32);
  CHECK ("filled", filled, 16);
  CHECK ("structure of 24", &st24, 16);
  CHECK ("structure of 40", &st40, 32);
  CHECK ("union of 34", &un, 32);
  CHECK ("text", text, 32);
  CHECK ("floats", vec, 16);
  CHECK ("nine", eight, 8);
  CHECK ("own", own, 2);
  CHECK ("thread", tls, 16);
  CHECK ("literal", lit, 32);
  CHECK ("string of 31", l31, 8);
  CHECK ("string of 40", l40, 8);
  CHECK ("wide string of 32", w8, 8);
  CHECK ("wide string of 36", w9, 8);
  if (l1[0] != 'a' || l2[1] != 'c' || w1[0] != 'w' || w2[1] != 'w') bad = 1;
  if (lists (1, 21) != 42) bad = 1;
  while (take (16)) blocks++;
  if (blocks != 6) { bad = 1; printf ("%d blocks of 6\n", blocks); }
  automatic (3);
  if (c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9 + c10 + tl1 != 43) bad = 1;
  return bad;
}
