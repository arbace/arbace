/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-once-wide.o */
/* c2r-left: night_shift a question of its own whether something is a constant, answered 0 here: gcc's object can't tell whether it has one, by no row of the statement in tip */
/* c2r-mutant: key-twin-narrow */
/* c2r-mutant-ends: key-twin-number ok, whole */
/* A salt mine. A wagon is emptied at the tip; one that comes up empty is sent to be greased. The asm statement tests the load and leaves a
   record in the section wagon_log: the wagon's painted number, 16 bits wide, two bytes of nothing, and the distance to the cbnz.
   Both shifts ask whether the load is a constant. It is read from memory, so gcc drops the first arm of each. The day shift has wagon
   41250 in both arms, and the night shift 9731 in the arm that goes and 612 in the one that stays: the section has 41250 and 612, and
   9731 isn't there.
   c2r must see that 41250 is the same number after it was made an unsigned short, though the bell is rung before it: the day shift is
   whole. The night shift's numbers differ, so it stays in C. */
struct track { unsigned long load; unsigned long tipped; };

struct track upper_track, lower_track;
unsigned int bell, greased;

static inline __attribute__ ((always_inline)) unsigned long tip (struct track *t, const unsigned short wagon)
{
  unsigned long load = t->load;
  asm goto (".pushsection wagon_log, \"a\"\n"
            "\t.hword %c[wagon]\n"
            "\t.hword 0\n"
            "\t.word 2f - .\n"
            "\t.popsection\n"
            "2:\tcbnz %x[load], %l[full]"
            : : [load] "r" (load), [wagon] "i" (wagon) : : full);
  greased += 1;
  return 15;
full:
  t->tipped += load;
  return load / 8;
}

unsigned long day_shift (void)
{
  unsigned long load = upper_track.load, sacks;
  if (__builtin_constant_p (load))
    sacks = tip (&upper_track, 41250);
  else
    do {
      bell += 1;
      sacks = tip (&upper_track, 41250);
    } while (0);
  return sacks;
}

unsigned long night_shift (void)
{
  unsigned long load = lower_track.load, sacks;
  if (__builtin_constant_p (load))
    sacks = tip (&lower_track, 9731);
  else
    do {
      bell += 2;
      sacks = tip (&lower_track, 612);
    } while (0);
  return sacks;
}
