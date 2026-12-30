/* A size that gcc may know and c2r doesn't (doc/core/SPEC.md §15.83), in a unit whose object gcc made (§15.55): the object says that no assertion fails, and nothing of a check that the program makes while it runs. `letters_other` asks for
   the size of `other`, which another unit defines with as many elements as it likes, to write no letter past it: the row `lost` stays, counted, beside the assertion of `counted` left out. The mutant takes the object's word for the size too. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted-size.o */
/* c2r-accepted: counted past open - - */
/* c2r-lost: letters_other */
/* c2r-mutant: accepted-lost */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int ask(int);
extern struct open { int h; char f[]; } other;
/* the alphabet over and over, n letters or as many as there is room for; how many are missing */
static inline __attribute__((__always_inline__)) size letters(char *to, size n, const size room) { size k; for (k = 0; k < n && k < room; k++) to[k] = 'a' + k % 26; return n - k; }
size letters_other(size n) { return letters((char *)&other, n, __builtin_dynamic_object_size(&other, 0)); }
int counted(int n) { int k = 0; while (ask(k) < n) k++; if (__builtin_constant_p(k) && k > 0) past(); return k; }
