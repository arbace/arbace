/* Immediates that are parameters: each function is inlined, and only there is its parameter the constant that `i` asks for. A shift count, a
   number to add, the number of a jar, from which C also makes an address, and a pointer.
   doc/core/SPEC.md §15.34. Arbace's own, EPL-1.0. */
/* c2r-text: <const */
/* c2r-text: c2r_key_ */
/* c2r-no-text: c2r_imm_ */
/* c2r-mutant: imm-generic */
/* c2r-mutant: imm-generic-value */
#define inline_ static inline __attribute__((__always_inline__))
typedef _Bool bool;

inline_ int shifted(int v, unsigned char by) { asm("shll %1, %0" : "+r" (v) : "i" (by) : "cc"); return v + by; }
int shift_all(int v) { return shifted(v, 3) * 1000 + shifted(v, 5) + shifted(1, 1 + 1); }

/* jars on a shelf. Whether jar n has more than so many spoons is asked of the jar itself, by its address, and told by a flag; the row of the
   table asked_for has the jar's number. A jar's sugar is what is left of it, halved as often as its number says */
static struct shelf { int number; const char *of; int jars[5]; } shelf = { 4711, "kitchen", { 9, 250, 0, 31, -6 } };
inline_ bool over(const unsigned short n, const int spoons) {
  bool yes;
  asm("cmpl %[spoons], %a[jar]\n"
      "    .section asked_for, \"a\", @progbits\n"
      "    .long %c[n]\n"
      "    .previous"
      : "=@ccg" (yes) : [spoons] "i" (spoons * 10), [jar] "i" (&shelf.jars[n]), [n] "i" (n) : "memory");
  return yes;
}
inline_ int sugar(const unsigned short n) { int left = shelf.jars[n] + 100; asm("sarl %1, %0" : "+r" (left) : "i" (n % 4 + 1) : "cc"); return left; }
/* a jump where the jar has nothing left */
inline_ bool scraped(const unsigned short n) {
  asm goto("    cmpl $0, %a[jar]                    # less than nothing is owed\n"
           "    jle %l[bare]\n"
           : : [jar] "i" ((const char *)shelf.jars + n * 4) : "cc", "memory" : bare);
  return 0;
bare:
  return 1;
}
int sweet(void) { return over(0, 1) + over(1, 24) * 2 + over(1, 25) * 4 + over(2, -1) * 8 + over(3, 3) * 16; }
int spooned(void) { return sugar(0) * 10000 + sugar(3); }
int empty_jars(void) { return scraped(0) + scraped(1) * 2 + scraped(2) * 4 + scraped(3) * 8 + scraped(4) * 16; }
/* the number given on by an inline function */
inline_ int told(const unsigned short n) { return scraped(n) ? -n : n; }
int full_told(void) { return told(3); }
int empty_told(void) { return told(4); }

/* a negative, a wide, an enumerator */
enum { STEP = -4 };
inline_ long added(long v, const long by) { asm("addq %1, %0" : "+r" (v) : "i" (by) : "cc"); return v; }
long add_all(long v) { return added(added(v, STEP), 0x7000); }

/* a parameter that is a symbol: the shelf's address, handed to an inline function */
inline_ const void *whereabouts(const void *const thing) {
  const void *here;
  asm("leaq %a[thing], %[here]" : [here] "=r" (here) : [thing] "i" (thing));
  return here;
}
const struct shelf *the_shelf(void) { return whereabouts(&shelf); }
