/* Item 226's landing, the review of c8b6d83ef (its MEDIUM; the review's rv-sets.c, many): five undecided
   __builtin_constant_p give a sum of 32 members, past the cap of 16, so it is any. The assertion is refused by name ("its sets grow past the cap of 16 members", the review's LOW 4), though
   gcc's members (all 0) keep it false.
   The mutant assert-undecided, which prints it, is no control here: rustc's optimizer removes the call as gcc's does and the two
   objects are equal (the landing's judge, 2026-12-22); the refusal is the careful side. Arbace's own, EPL-1.0. */
/* c2r-refused: past the cap of 16 */
/* c2r-no-undef: bad */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int many(int a, int b, int c, int d, int e) { ASSERT_NOT(__builtin_constant_p(a) + 2 * __builtin_constant_p(b) + 4 * __builtin_constant_p(c) + 8 * __builtin_constant_p(d) + 16 * __builtin_constant_p(e) > 100); return a; }
