/* The bytes a store of a bit-field writes (doc/core/KERNEL-NATIVE-SURVEY.md §12, small-c2-1231): a `:0` ends the run of bit-fields, and the bit-field behind it is a
   memory location of its own (C11 3.14), which another thread may be storing. One function a row, `at K, N` its first byte and their number, gcc 15.2's (-O2, x86-64).
   Read from the program's nodes by test/c/judge_test.ae, bits-behind-zero; the fault behind-zero (CI_WORDS_MUTANT). Arbace's own. */
struct z0 { volatile unsigned a : 4; unsigned char : 0; unsigned char b : 8; }; void store_0 (struct z0 *p) { p->a = 3; } /* at 0, 1 */
struct z1 { unsigned a : 4; unsigned char : 0; unsigned char b : 8; }; void store_1 (struct z1 *p) { p->a = 3; } /* at 0, 1 */
struct z2 { unsigned a : 4; unsigned char : 0; unsigned char b : 8; }; void store_2 (volatile struct z2 *p) { p->a = 3; } /* at 0, 1 */
struct z3 { unsigned a : 4; unsigned short : 0; unsigned short b : 9; }; void store_3 (struct z3 *p) { p->a = 3; } /* at 0, 1 */
struct z4 { unsigned long a : 4; unsigned char : 0; unsigned char b : 8; unsigned char c; }; void store_4 (volatile struct z4 *p) { p->a = 3; } /* at 0, 1 */
struct z5 { unsigned a : 4; unsigned char : 0; unsigned char b : 8; }; void store_5 (struct z5 *p) { p->b = 3; } /* at 1, 1 */
struct z6 { unsigned a : 4, x : 7; unsigned char : 0; unsigned b : 8; }; void store_6 (volatile struct z6 *p) { p->x = 3; } /* at 0, 2 */
struct z7 { char m; unsigned a : 4; unsigned char : 0; unsigned char b : 8; }; void store_7 (struct z7 *p) { p->a = 3; } /* at 1, 1 */
struct z8 { unsigned a : 4; unsigned : 3; unsigned char : 0; unsigned char b : 3; }; void store_8 (struct z8 *p) { p->a = 3; } /* at 0, 1 */
struct z9 { unsigned a : 4; unsigned char : 0; unsigned char b : 8; unsigned char : 0; unsigned char c : 5; }; void store_9 (volatile struct z9 *p) { p->b = 3; } /* at 1, 1 */
struct z10 { unsigned a : 4; unsigned char : 0; unsigned char b; }; void store_10 (struct z10 *p) { p->a = 3; } /* at 0, 1 */
struct z11 { unsigned a : 20, x : 12; unsigned : 0; unsigned b : 3; }; void store_11 (volatile struct z11 *p) { p->a = 3; } /* at 0, 4 */
int main (void)
{
  static union { long l[4]; } u;
  store_0 ((void *) &u);  store_1 ((void *) &u);  store_2 ((void *) &u);  store_3 ((void *) &u);
  store_4 ((void *) &u);  store_5 ((void *) &u);  store_6 ((void *) &u);  store_7 ((void *) &u);
  store_8 ((void *) &u);  store_9 ((void *) &u);  store_10 ((void *) &u);  store_11 ((void *) &u);
  return 0;
}
