/* Immediates that are an address a parameter holds: a statement of a function that is inlined names a key by its symbol, in one expression with a
   number, in a row of the table forks, so that whoever switches the key finds every instruction to turn into a jump.
   doc/core/SPEC.md §15.34. Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_key_ */
/* c2r-no-text: c2r_imm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-key */
/* c2r-mutant: asm-key-one */
/* c2r-mutant: asm-key-num */
#define inline_ static inline __attribute__((__always_inline__))
typedef _Bool bool;
struct key { int on; int hits; };
struct wrapped { long pad; struct key key; };

/* a fork in the road: five bytes that do nothing, and may be made a jump to the label. Its row: how far the label is, how far the instruction
   is, and the key's distance, 2 more when the fork is meant the other way round (a key's address ends in two zero bits) */
#define FORK(key, inverse, label) \
  asm goto("    .section forks, \"a\", @progbits\n" \
           "2:  .long %l[" #label "] - 2b\n" \
           "    .long 3f - (2b + 4)\n" \
           "    .quad 2 * %c[number] + %c[which] - (2b + 8)\n" \
           "    .previous\n" \
           "3:  .byte 0x66, 0x66, 0x66, 0x66, 0x90  # one instruction, a nop with four prefixes" \
           : : [which] "i" (key), [number] "i" (inverse) : : label)
inline_ bool branch(struct key *const key, const bool inverse) {
  FORK(key, inverse, turned);
  return 0;
turned:
  return 1;
}
inline_ void hit(struct key *key, int by) { asm("addl %1, %c0(%%rip)" : : "i" (&key->hits), "ri" (by) : "memory", "cc"); }
/* an inline caller gives its own parameter on, and reads it besides */
inline_ int taken(struct key *key, int v) { if (branch(key, 0)) { hit(key, 1); return v + key->on; } return -v; }

static struct key inner = { 0, 0 }, table[3];
struct key shared = { 1, 0 };
extern struct key other;
static struct wrapped deep = { 7, { 1, 0 } };

int first(int v) { return taken(&inner, v) * 1000 + taken(&shared, v); }
int second(int v) { return taken(&other, v) * 1000 + taken(&(&deep)->key, v); }
int third(int v) { static struct key local = { 1, 10 }; hit(&table[2], v); return taken(&local, v) * 1000 + taken(&table[1], v) + local.hits; }
int again(int v) { return taken(&shared, v) + !branch(&shared, 1); }
int hits(void) { return inner.hits + shared.hits * 10 + deep.key.hits * 100 + table[2].hits * 10000; }

static int twice(int v) { return v * 2; }
static int thrice(int v) { return v * 3; }
inline_ int through(int (*f)(int), int v) {
  int r;
  asm("subq $8, %%rsp; call %c1; addq $8, %%rsp" : "=a" (r) : "i" (f), "D" (v) : "rcx", "rdx", "rsi", "r8", "r9", "r10", "r11", "memory", "cc");
  return r;
}
int calls(int v) { return through(twice, v) * 100 + through(thrice, v); }

/* a key that is the function's own static, and a static of a function that is copied: one for all its copies */
int own(int v) {
  static struct key mine = { 1, 100 };
  FORK(&mine, 0, yes);
  return v;
yes:
  asm("incl %0" : "+m" (mine.hits) : : "cc");
  return v + mine.hits;
}
inline_ int counted(struct key *key) { static int all; hit(key, 1); return ++all; }
int count(void) { return counted(&table[0]) * 100 + counted(&table[1]); }

/* rows of numbers, each with the place of a nop of its own; the texts end in a comment */
inline_ void note(const int number) {
  asm("4:  nop\n"
      "    .section places, \"a\", @progbits\n"
      "5:  .long 4b - 5b, %c[number]\n"
      "    .previous                           /* the number is the caller's */" : : [number] "i" (number));
}
void notes(void) {
  note(230);
  note(41);
  asm("4:  nop\n"
      "    .section places, \"a\", @progbits\n"
      "5:  .long 4b - 5b, 7000\n"
      "    .previous                           /* and this one's its own */");
}

/* a key chosen by a number, an inline function's parameter, handed on and read besides; and the key inside what a parameter points to */
static struct wrapped many[4] = { { 1, { 0, 5 } }, { 2, { 1, 6 } }, { 3, { 0, 7 } }, { 4, { 1, 8 } } };
inline_ int within(struct wrapped *w, int v) { hit(&w->key, v); return branch(&w->key, 0) ? v : -v; }
inline_ int nth(const unsigned char n, int v) { return within(&many[n], v) + n * 1000; }
inline_ int chosen(int n, int v) { return nth((unsigned char)n, v) + (branch(&many[n].key, 1) ? 100 : 0); }
int choose(int v) { return chosen(1, v) * 10000 + chosen(2, v) + within(&deep, v); }
int sums(void) { return many[1].key.hits * 100 + many[2].key.hits; }
