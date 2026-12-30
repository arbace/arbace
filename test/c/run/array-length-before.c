/* An array defined without a length after a declaration that gave it one: the length is the declaration's, the elements the list doesn't give are zero, one
   past the length is excess (gcc's duplicate_decls merges the two before the list is read; C23 6.2.7). ci counted the list and refused the two as
   "conflicting types" (c-array-length-1227; the kernel's net/ethtool/rings.c has the shape). A block's extern gives the file scope no length. Arbace's own,
   EPL-1.0. */
extern int printf (const char *, ...);
struct berth { const char *ship; int feet; };

extern const struct berth quay[5];
const struct berth quay[] = { { "ann", 40 }, [2] = { "bea", 55 } };
static int tide[4];
static int tide[] = { 9 };
extern char flag[8];
char flag[] = "abc";
extern int mooring[3][2];
int mooring[][2] = { { 1, 2 } };
typedef int rope[];
extern rope coil;
extern int coil[5];
rope coil = { 7 };
/* no length before: the list's */
extern int crane[];
int crane[] = { 1, 2, 3 };
int first_buoy (void) { extern int buoy[6]; return buoy[0]; }
int buoy[] = { 3, 4 };
/* its own length again after it */
extern int crane[3];

int main (void)
{
  int n = 0, feet = 0;
  for (unsigned i = 0; i < sizeof quay / sizeof quay[0]; i++) if (quay[i].ship) n++, feet += quay[i].feet;
  printf ("%zu %zu %zu %zu %zu\n", sizeof quay / sizeof quay[0], sizeof tide, sizeof flag, sizeof mooring, sizeof coil);
  printf ("%zu %zu %d\n", sizeof crane, sizeof buoy, first_buoy ());
  printf ("%d %d %d %d %d %d %d\n", n, feet, quay[4].ship == 0, tide[0] + tide[3], flag[7], mooring[2][1], coil[4]);
  tide[3] = 5; mooring[2][1] = 6;
  printf ("%d %s\n", tide[3] * 10 + mooring[2][1], flag);
  return 0;
}
