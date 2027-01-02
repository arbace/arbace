/* A size that the running program reckons and that comes out as 2^64 - 1, the number that stands for an unknown one: gcc 15.2 has no constant there and takes the other arm, where c2r's text, which has the number alone, took the constant's
   (doc/core/SPEC.md §15.56). The size is asked where the block is, and where it was handed on as a parameter. A size that c2r lost takes the constant's arm all the same: the row `arm` says so. A bell tower: a peal of an unmeasured rope
   is rung by ear, one of a measured rope by count. Written from that idea alone; judged with object-size-reckoned.main.c, against gcc 15.2's object. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-lost: borrowed */
/* c2r-rows: arm borrowed */
/* c2r-mutant: cp-size-reckoned */
/* c2r-mutant: cp-size-lost */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
#define UNMEASURED (~(size)0)
#define YARDS(rope) __builtin_dynamic_object_size(rope, 0)
void by_ear(void *rope), by_ear_told(void *rope), by_count(void *rope, int bell);
void *hang(size yards) __attribute__((__alloc_size__(1)));
/* so many bells of so many yards, or more than there is rope */
ALWAYS size spliced(size bells, size yards) { size all; return __builtin_mul_overflow(bells, yards, &all) ? UNMEASURED : all; }
ALWAYS void ring(void *const rope, int bell) {
  const size yards = YARDS(rope);
  if (__builtin_constant_p(yards) && yards == UNMEASURED) by_ear(rope); else by_count(rope, bell);
}
ALWAYS void ring_told(void *const rope, const size yards, int bell) {
  if (__builtin_constant_p(yards) && yards == UNMEASURED) by_ear_told(rope); else by_count(rope, bell);
}
void stranger(void *rope) { ring(rope, 1); }
void stranger_told(void *rope) { ring_told(rope, YARDS(rope), 2); }
void *peal(size bells, size yards) { void *rope = hang(spliced(bells, yards)); if (rope) ring(rope, 3); return rope; }
void *peal_told(size bells, size yards) { void *rope = hang(spliced(bells, yards)); if (rope) ring_told(rope, YARDS(rope), 4); return rope; }
/* (a step back from what a call gives, which c2r says nothing of) */
void borrowed(size yards, int back) { ring((char *)hang(yards) - back, 5); }
