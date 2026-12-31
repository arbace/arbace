/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-once-maybe.o */
/* c2r-left: weigh_at_dusk a question of its own whether something is a constant, answered 0 here: gcc's object can't tell whether it has one, by no row of the statement in write_down */
/* c2r-left: feed_until_full a question of its own whether something is a constant, answered 0 here: gcc's object can't tell whether it has one, by no row of the statement in write_down */
/* c2r-mutant-ends: key-twin-way ok, whole */
/* c2r-mutant: key-twin-loop */
/* A hospital for hedgehogs. The asm statement looks at the lowest bit of a hedgehog's weight, for an odd gram is written in another
   column, and leaves a record in the section hedgehog_cards: the distance to the tbnz, then the card's number.
   Both functions ask whether the weight is a constant. It is read from memory, so gcc drops the arm that would always come to the
   statement. In the arm that stays it may never be reached: weigh_at_dusk weighs only a hedgehog that is awake, and feed_until_full goes
   round once for each spoonful, which may be no time at all. The section has one record of each function, cards 5 and 9, but a record
   doesn't say that its statement ran.
   So c2r must not take the statement in the other arm for the same one, and leaves both functions in C. */
struct hedgehog { unsigned long grams; unsigned int spoonfuls; unsigned char awake; };

unsigned long even_column, odd_column;

static inline __attribute__ ((always_inline)) unsigned long write_down (unsigned long grams, const int card)
{
  asm goto (".pushsection hedgehog_cards, \"a\"\n"
            "\t.xword 6f - .\n"
            "\t.xword %c[card]\n"
            "\t.popsection\n"
            "6:\ttbnz %x[grams], #0, %l[odd]"
            : : [grams] "r" (grams), [card] "i" (card) : : odd);
  even_column += grams;
  return grams >> 1;
odd:
  odd_column += grams + 1;
  return grams + 11;
}

unsigned long weigh_at_dusk (const struct hedgehog *h)
{
  unsigned long grams = h->grams, worms = 0;
  if (__builtin_constant_p (grams))
    worms = write_down (grams, 5);
  else
    do {
      if (h->awake)
        worms = write_down (grams, 5);
    } while (0);
  return worms;
}

unsigned long feed_until_full (const struct hedgehog *h)
{
  unsigned long grams = h->grams, worms = 0;
  unsigned int spoon = 0, spoonfuls = h->spoonfuls;
  if (__builtin_constant_p (grams))
    worms = write_down (grams, 9);
  else
    while (spoon < spoonfuls) {
      worms += write_down (grams, 9);
      spoon++;
    }
  return worms;
}
