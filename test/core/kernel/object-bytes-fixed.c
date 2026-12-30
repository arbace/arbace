/* The bytes of a member reached through a cast written at an object of a fixed address, a global or a static one (doc/core/SPEC.md §15.56). gcc 15.2 takes
   such a place for the object's own part moved on by the member's offset, so what is left of the part is its answer, not the member's bytes;
   on the stack, or through a pointer local, it is the member's. c2r said the member's everywhere, a check too late. Judged with
   object-bytes-fixed.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-fixed */
#define ALWAYS static inline __attribute__((__always_inline__))
#define PART(p) __builtin_object_size(p, 1)
#define LEAST(p) __builtin_object_size(p, 3)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
void use(void *);
struct seal { char mark[3]; char digits[5]; int sum[2]; };
struct note { char text[8]; int day; struct seal seal; };
struct note board, boards[3];

ALWAYS void clear(void *p, size n, size have) { if (have < n) stop(have, n); __builtin_memset(p, 0, n); }
#define CLEAR(p, n) clear(p, n, PART(p))
int past_text(size n) { board.day = 9; CLEAR(((struct seal *)board.text)->sum, n); return board.day; }
int in_text(size n) { board.text[2] = 1; CLEAR(((struct seal *)board.text)->digits, n); return board.text[2]; }
int own_type(size n) { board.seal.sum[0] = 4; CLEAR(((struct seal *)&board.seal)->digits, n); return board.seal.sum[0]; }
int by_local(size n) { struct seal *s = (struct seal *)board.text; board.day = 9; CLEAR(s->digits, n); return board.day; }
int second(size n) { boards[2].day = 3; CLEAR((boards + 1)->text, n); return boards[2].day; }
void answers(size *a)
{
	static struct note kept;
	struct note v;
	use(&kept); use(&v);
	a[0] = PART(&((struct seal *)board.text)->mark); a[1] = PART(&((struct seal *)kept.text)->sum[1]); a[2] = PART((*(struct seal *)board.text).digits);
	a[3] = LEAST(((struct seal *)board.text)->digits); a[4] = LEAST(((struct seal *)board.text)->mark); a[5] = PART(((struct seal *)&v.day)->digits);
	a[6] = PART(((struct seal *)(board.text + 1))->digits); a[7] = PART((boards + 1)->seal.digits); a[8] = PART((&board)->text);
	a[9] = PART(((struct note *)&board.seal)->text); a[10] = LEAST(&board.seal.sum[1]); a[11] = LEAST(boards[1].text);
}
