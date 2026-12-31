/* ci-run verdict: exit 0. __alignof__ of an expression is, to gcc 15.2, the place's: a member's as it is laid out (1 in a packed structure, the
   pack under #pragma pack, never less than its type's by an `aligned`), and what a pointer points to by the larger of its type and of the one the
   pointer had before it was cast; `*&x` is x, and `p[0]` is `*p`. ci and c2r had the type's own number for each of these, without a word
   (c-front-1230). The numbers are gcc 15.2's own run's at -O0 and -O2 (arm64). The assertions are the check. */
typedef long wide __attribute__((aligned(32)));
typedef double wide_double __attribute__((aligned(32)));
typedef long low __attribute__((aligned(1)));
struct crate { char lid; long load; short straps[3]; } __attribute__((packed));
struct shelf { char tag; struct crate box; long low2 __attribute__((aligned(2))); short far __attribute__((aligned(8))); int row[3]; struct { long in; }; };
#pragma pack(push, 2)
struct tray { char tag; long load; int far __attribute__((aligned(16))); };
union bowl { long load; char tag; };
#pragma pack(pop)
struct crate crate;
struct shelf shelf, *at = &shelf;
struct tray tray;
union bowl bowl;
int beam __attribute__((aligned(64))), rack[5];
long load, *lp = &load;
char *cp = (char *) &load;
wide *wp;
void *vp;
long *lq, row[2];
int on;
#define A(n, ...) _Static_assert (__alignof__ (__VA_ARGS__) == n && _Alignof (__VA_ARGS__) == n, #__VA_ARGS__)
/* a member, as it is laid out */
A (1, crate.load); A (1, (crate.load)); A (1, crate.straps); A (2, crate.straps[1]); A (1, at->box); A (1, at->box.load); A (8, at->low2); A (8, at->far); A (4, at->row);
A (4, at->row[1]); A (8, at->in); A (2, tray.load); A (2, tray.far); A (1, tray.tag); A (2, bowl.load); A (1, (&crate)->load); A (1, (*&crate).load);
/* an address taken and read through */
A (64, beam); A (64, *&beam); A (64, (&beam)[0]); A (4, (&beam)[1]); A (1, *&crate.load); A (1, *&*&crate.load); A (8, *lp); A (4, *rack);
/* a pointer before its cast */
A (8, *(char *) lp); A (8, *(const char *) lp); A (8, *(char *) (int *) lp); A (8, *(char *) (unsigned long) lp); A (8, ((char *) lp)[0]); A (1, ((char *) lp)[1]); A (8, *(low *) lp);
A (8, *(char *) (lp + 1)); A (8, *(struct crate *) lp); A (1, ((struct crate *) lp)->load); A (32, *(char *) wp); A (4, *(int *) cp); A (8, *(long *) vp); A (1, *(char *) vp);
A (1, *(char *) (long *) cp); A (4, *(char *) &beam); A (8, *(char *) &crate.load); A (4, *(char *) rack);
/* a cast that gcc's fold takes inward, past an effect, into a condition's arms, into a sum of a converted pointer or an array, leaves none on the outside (read-c2r-1231) */
A (1, *(char *) (on ? lp : 0)); A (8, *(char *) (on ? lp : lq)); A (8, *(char *) (on ? (int *) lp : (int *) lq)); A (1, *(char *) (on ? (long *) cp : lp)); A (1, *(char *) (on ? row : lp));
A (1, *(char *) (on++, lp)); A (8, *(char *) (0, lp)); A (1, ((char *) (on++, lp))[0]); A (8, *(char *) (1 ? lp : 0)); A (8, *(char *) (lp ?: 0)); A (1, *(char *) (unsigned long) (on ? lp : 0));
A (1, *(char *) ((long *) cp + 1)); A (1, *(char *) ((int *) lp + on)); A (1, *(char *) (row + 1)); A (8, *(char *) (row + 0)); A (8, *(char *) &row[1]); A (8, *(char *) (lp + on)); A (8, *(char *) ((long *) lp + 1));
/* a value, by its type without a typedef's `aligned` */
A (8, (wide) 1); A (8, (low) 1); A (8, load + 1); A (8, -crate.load); A (8, crate.load = 1); A (8, (double) (wide_double) 1); A (8, (wide_double) 1);
int main (void) { return 0; }
