/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-once.o */
/* c2r-says: ok, whole */
/* c2r-mutant: key-any-twin */
/* c2r-mutant: key-twin-once */
/* A candle maker. Wax is poured into a mould and has to set; where there is no wax the mould is only wiped. The asm statement tests the
   wax and leaves a record in the section candle_book: the mould's number, 23, then the distance to the cbz.
   pour_the_tall_one asks whether the wax is a constant. It is read from memory, so gcc answers no and drops the first arm, and with it
   the first mention of mould 23. The other arm mentions the same mould in a block that runs once, so the section has one record, not two.
   c2r answers no as well, and must see that the `do` always comes to the same call: nothing is missing, the unit is whole, and there is
   nothing to tell. */
struct candle { unsigned long wax; unsigned int wicks; };

unsigned long wax_poured, moulds_wiped;

static inline __attribute__ ((always_inline)) unsigned long pour (unsigned long wax, const int mould)
{
  asm goto (".pushsection candle_book, \"a\"\n"
            "\t.word %c[mould]\n"
            "\t.word 4f - .\n"
            "\t.popsection\n"
            "4:\tcbz %x[wax], %l[empty]"
            : : [wax] "r" (wax), [mould] "i" (mould) : : empty);
  wax_poured += wax;
  return wax * 3 + 1;
empty:
  moulds_wiped += 1;
  return 60;
}

unsigned long pour_the_tall_one (const struct candle *c)
{
  unsigned long wax = c->wax, minutes;
  if (__builtin_constant_p (wax))
    minutes = pour (wax, 23) + 5;
  else
    do {
      minutes = pour (wax, 23);
    } while (0);
  return minutes + c->wicks;
}
