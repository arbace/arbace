/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-once-number.o */
/* c2r-left: tie_the_tail a question of its own whether something is a constant, answered 0 here: gcc's object can't tell whether it has one, by no row of the statement in knot_tail */
/* c2r-mutant-ends: key-twin-number ok, whole */
/* A kite maker. A kite under forty spans gets a paper tail, any other a tail of cloth. The asm statement compares the span with forty and
   leaves a record in the section kite_tails: the number of the knot, one byte, three bytes of nothing, and the distance to the branch,
   which is the statement's second instruction.
   tie_the_tail asks whether the span is a constant. It is read from memory, so gcc drops the arm with knot 12 and keeps the one with
   knot 31: the section has one record, and it says 31.
   The two arms hand different numbers to the same statement, so for c2r the one isn't the other, and the function stays in C. */
struct kite { unsigned long span; unsigned long bows; };

unsigned long cloth_left, paper_left;

static inline __attribute__ ((always_inline)) unsigned long knot_tail (unsigned long span, const int knot)
{
  asm goto ("cmp %x[span], #40\n"
            "8:\tb.lo %l[paper]\n"
            "\t.pushsection kite_tails, \"a\"\n"
            "\t.byte %c[knot], 0, 0, 0\n"
            "\t.word 8b - .\n"
            "\t.popsection"
            : : [span] "r" (span), [knot] "i" (knot) : "cc" : paper);
  cloth_left -= span * 2;
  return span * 2;
paper:
  paper_left -= 40;
  return 40 - span;
}

unsigned long tie_the_tail (const struct kite *k)
{
  unsigned long span = k->span, length;
  if (__builtin_constant_p (span))
    length = knot_tail (span, 12);
  else
    do {
      length = knot_tail (span, 31);
    } while (0);
  return length + k->bows;
}
