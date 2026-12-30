/* What a statement of assembler holds is what it says: its operands, its results and what it changes, whether its text spells the register or not. A register's second byte (%h0) is
   that register; an instruction may take one that it never names; and one may stand there as a number alone. While such a statement runs nothing else may be put in its register, by the
   allocator or by the last look, which gives a value a register that is used already. Our own writing: a potter's glazes, kilns and shelves.
   nobj-with: --regs body --peep all
   nobj-mutant: peep-asm-names */
typedef unsigned long word;
extern word dip(word pot, word glaze);
#ifdef __x86_64__
#define FLECK(g) __asm__ volatile("notb %h0" : "+b"(g));
#define STAMP(kind, mark) { unsigned a_ = 0, c_ = 0, d_; __asm__ volatile("cpuid" : "+a"(a_), "=b"(mark), "+c"(c_), "=d"(d_)); kind = a_ != 0; }
#define SWAP(shelf, lo, hi, nlo, nhi, ok) __asm__ volatile("lock; cmpxchg16b %1\n\tsete %b0" : "=q"(ok), "+m"(*(shelf)), "+a"(lo), "+d"(hi) : "b"(nlo), "c"(nhi) : "cc", "memory");
#define GRIT __asm__ volatile(".byte 0x31, 0xdb" ::: "rbx", "cc"); /* xorl %ebx, %ebx */
#define TINT(g) { register word by_name __asm__("r13") = (g); __asm__ volatile(".byte 0x49, 0x83, 0xc5, 0x05" : "+r"(by_name) :: "cc"); (g) = by_name; } /* addq $5, %r13 */
#else
#define FLECK(g) { register word by_name __asm__("x22") = (g); __asm__ volatile(".inst 0x910016d6" : "+r"(by_name)); (g) = by_name; } /* add x22, x22, #5 */
#define STAMP(kind, mark) { register word by_name __asm__("x23"); __asm__ volatile(".inst 0xd2800377" : "=r"(by_name)); (mark) = by_name; kind = 1; } /* mov x23, #27 */
#define SWAP(shelf, lo, hi, nlo, nhi, ok) { word a_ = (shelf)->near, b_ = (shelf)->far; (ok) = a_ == (lo) && b_ == (hi); (lo) = a_; (hi) = b_; if (ok) { \
  register word one __asm__("x22") = (nlo), two __asm__("x23") = (nhi); register struct shelf *at __asm__("x0") = (shelf); \
  __asm__ volatile(".inst 0xa9005c16" : "=m"(*at) : "r"(one), "r"(two), "r"(at)); } } /* stp x22, x23, [x0] */
#define GRIT __asm__ volatile(".inst 0x92800016" ::: "x22"); /* mov x22, #-1 */
#define TINT(g) { register word by_name __asm__("x24") = (g); __asm__ volatile(".inst 0x91001718" : "+r"(by_name)); (g) = by_name; } /* add x24, x24, #5 */
#endif
struct shelf { word near, far; } __attribute__((aligned(16)));

/* the second byte of one that a letter asks for */
word flecked(word clay, word ash, unsigned salt, word iron) { word base = clay, over = clay ^ ash, thin = salt, deep = iron; FLECK(over) base ^= dip(thin ^ deep, thin); return base + ash * 3 + deep * 5 + over * 7 + thin * 9; }
/* a result whose register the text doesn't name */
word stamped(word clay, word ash, unsigned salt, word iron) { word base = clay * 3, thin = salt, deep = iron ^ ash; unsigned kind; unsigned mark; STAMP(kind, mark) base ^= dip(thin ^ deep, mark & 15); return base + ash * 3 + deep * 5 + mark * 7 + thin * 9 + kind; }
/* one that an instruction takes, and neither the text nor any name says so */
word swapped(struct shelf *shelf, word clay, unsigned salt, word iron) { word base = clay, thin = salt, deep = iron, lo = 3, hi = 4, fresh = clay ^ iron; unsigned char done; SWAP(shelf, lo, hi, fresh, thin + 1, done) base ^= dip(thin ^ deep, thin + done); return base + deep * 5 + fresh * 7 + thin * 9 + lo * 11 + hi; }
/* and in a loop, with a result that nobody reads */
word shelved(struct shelf *shelf, word n, word iron) { word sum = iron, last = 7, held = iron * 3; for (word i = 0; i < n; i++) { word over = sum ^ last; unsigned kind, mark; FLECK(over) STAMP(kind, mark) sum = sum * 5 + dip(over & 63, held); last ^= over + i; } return sum + last * 3 + held + shelf->near; }
/* one that the statement only says it changes: no text, no value of its own */
word gritted(word n, word clay) {
  word sum = clay;
  for (word i = 0; i < n; i++) {
    word pot = sum ^ i, tray = pot * 3 + 1;
    sum += dip(pot & 7, tray) ^ pot; sum = sum * 3 + (pot ^ tray); sum += dip(tray & 15, pot) + pot * tray; sum ^= (pot >> 2) + (tray >> 3) + (pot & tray);
    word base = sum * 5 + 2;
    GRIT
    sum += dip(sum & 31, 9) ^ base; sum ^= base >> 3;
  }
  return sum;
}
/* the same with no loop: one value from the start, one from the statement on */
word scraped(word clay, word ash, unsigned salt, word iron) {
  word first = clay ^ ash; first = first * 3 + dip(first & 7, ash); first ^= dip(first & 3, first) + (first >> 4);
  word base = first + ash, thin = salt;
  GRIT
  word over = dip(base & 15, thin) + 1;
  base ^= dip(over ^ base, thin); over = over * 5 + dip(base & 7, over); base += over ^ (over >> 3);
  return base * 7 + over + thin * 9 + iron;
}
/* a register that nothing but the statement takes is no place for a value: the second value's next life overlaps the first's and crosses a statement of its own */
word turned(word clay, word ash) {
  word ring = clay * 3 + ash, batch = dip(ring & 7, ash);
  dip(batch & 3, ring);
  ring = batch * 5 + 1;
  dip(batch ^ (batch >> 5) ^ (batch << 2), ring); dip((batch & 15) + (batch >> 9), batch * batch);
  word tint = batch + 1; FLECK(tint)
  word last = dip(ring & 31, tint) ^ ring; TINT(last)
  return last;
}
/* one life across the statement, in every round after that of the two values used most, whose registers are free by then */
word racked(word n, word clay) {
  word sum = clay;
  for (word i = 0; i < n; i++) {
    word pot = sum ^ i, tray = pot * 3 + 1;
    sum += dip(pot & 7, tray) ^ pot; sum = sum * 3 + (pot ^ tray); sum += dip(tray & 15, pot) + pot * tray; sum ^= (pot >> 2) + (tray >> 3) + (pot & tray);
    word base = sum * 5 + 2, over = sum + 9; unsigned kind, mark;
    FLECK(over) STAMP(kind, mark)
    sum += dip(over & 31, mark + kind) ^ base;
  }
  return sum;
}
