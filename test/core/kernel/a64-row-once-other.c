/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-once-other.o */
/* c2r-left: clear_the_pass a question of its own whether something is a constant, answered 0 here: gcc's object can't tell whether it has one, by no row of the statement in strew_sand */
/* c2r-mutant-ends: key-twin-callee ok, whole */
/* A road over a pass in winter. Either sand is strewn or the plough goes out, each in a function of its own with an asm statement of its
   own that tests the snow. Both leave their records in the section winter_book, and a record begins with its length in bytes: sand's has
   8, the length, the road and the distance to the cbz; the plough's has 16, with the blade's width and the crew besides.
   clear_the_pass asks whether the snow's depth is a constant. It is read from memory, so gcc drops the arm with the sand and keeps the
   plough: the section has 16 bytes, one record, whose first number is 16.
   Both arms hand over the same depth and the same road, but to two functions. For c2r the plough's statement isn't the sand's, and the
   function stays in C. */
struct pass { unsigned long snow; unsigned long cars; };

unsigned long sand_heap, snow_moved, quiet_days;

static inline __attribute__ ((always_inline)) unsigned long strew_sand (unsigned long snow, const int road)
{
  asm goto (".pushsection winter_book, \"a\"\n"
            "\t.hword 8, %c[road]\n"
            "\t.word 5f - .\n"
            "\t.popsection\n"
            "5:\tcbz %x[snow], %l[clear]"
            : : [snow] "r" (snow), [road] "i" (road) : : clear);
  sand_heap -= snow;
  return snow + 20;
clear:
  quiet_days += 1;
  return 2;
}

static inline __attribute__ ((always_inline)) unsigned long send_plough (unsigned long snow, const int road)
{
  asm goto (".pushsection winter_book, \"a\"\n"
            "\t.hword 16, %c[road]\n"
            "\t.word 5f - .\n"
            "\t.word 320, 3\n"
            "\t.popsection\n"
            "5:\tcbz %x[snow], %l[clear]"
            : : [snow] "r" (snow), [road] "i" (road) : : clear);
  snow_moved += snow * 320;
  return snow * 4;
clear:
  quiet_days += 1;
  return 3;
}

unsigned long clear_the_pass (const struct pass *p)
{
  unsigned long snow = p->snow, minutes;
  if (__builtin_constant_p (snow))
    minutes = strew_sand (snow, 77);
  else
    do {
      minutes = send_plough (snow, 77);
    } while (0);
  return minutes + p->cars;
}
