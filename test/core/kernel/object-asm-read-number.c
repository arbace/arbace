/* An output without `&` beside an input that gcc may have as a number (doc/core/SPEC.md §15.32; c2r-constraints-1230). The inline functions are handed constants:
   gcc writes the number into the text, and an output written before the input is read harms nothing. Ours has the input in a register, so the output is `out`
   there; `lateout` where the input is read first, or can be no number (behind: a program's fault, which nothing here runs). Judged against gcc's object of
   this file, linked with object-asm-read-number.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: asm!("movq $1, {o0:r}", "addq {o1:r}, {o0:r}", o0 = out(reg) */
/* c2r-text: asm!("movq $2, {o0:r}", "addq {o1:r}, {o0:r}", o0 = out(reg) */
/* c2r-text: asm!("movq $3, {o0:r}", "addq {o1:r}, {o0:r}", o0 = out(reg) */
/* c2r-text: asm!("movq $4, {o0:r}", "addq {o1:r}, {o0:r}", o0 = out(reg) */
/* c2r-text: asm!("movq {o1:r}, {o0:r}", "incq {o0:r}", o0 = lateout(reg) */
/* c2r-text: asm!("movq $6, {o0:r}", "addq {o1:r}, {o0:r}", o0 = lateout(reg) */
/* c2r-no-text: c2r_asm_ */
/* c2r-mutant: asm-read-number */
#define helper static inline __attribute__((always_inline)) long
helper any(long i) { long o; __asm__("movq $1, %0\n\taddq %1, %0" : "=r"(o) : "ri"(i)); return o; }
helper wide(long i) { long o; __asm__("movq $2, %0\n\taddq %1, %0" : "=r"(o) : "er"(i)); return o; }
helper general(long i) { long o; __asm__("movq $3, %0\n\taddq %1, %0" : "=r"(o) : "g"(i)); return o; }
helper other(long i) { long o; __asm__("movq $4, %0\n\taddq %1, %0" : "=r,r"(o) : "r,i"(i)); return o; }
helper first(long i) { long o; __asm__("movq %1, %0\n\tincq %0" : "=r"(o) : "ri"(i)); return o; }
long any_41(void) { return any(41); }
long wide_7(void) { return wide(7); }
long general_9(void) { return general(9); }
long other_11(void) { return other(11); }
long first_13(void) { return first(13); }
long first_of(long a) { return first(a * 3); }
long behind(long a) { long o; __asm__("movq $6, %0\n\taddq %1, %0" : "=r"(o) : "r"(a)); return o; }
